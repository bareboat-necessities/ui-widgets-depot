// Copyright (c) 2026 Mikhail Grushinskiy

#include "uwd/environment_gauges.hpp"

#include <algorithm>
#include <array>
#include <cmath>

namespace uwd {
namespace {

using Metric = EnvironmentalMetric;
using Unit = EnvironmentalUnit;

struct MetricStyle {
  Message title;
  const char* unit;
  double minimum_half_range;
  int decimals;
  Ink accent = &Theme::blue;
};

MetricStyle metric_style(Metric metric) {
  switch (metric) {
    case Metric::air_temperature: return {Message::air_temperature, " °C", 0.5, 1, &Theme::amber};
    case Metric::pressure: return {Message::air_pressure, " hPa", 0.5, 1};
    case Metric::humidity: return {Message::relative_humidity, "%", 2, 1, &Theme::green};
    case Metric::wind_speed: return {Message::wind_speed, " kn", 1, 1};
    case Metric::illuminance: return {Message::illuminance, " lx", 50, 0, &Theme::amber};
    case Metric::solar_radiation: return {Message::solar_radiation, " W/m²", 10, 0, &Theme::amber};
    case Metric::depth: return {Message::depth, " m", 0.5, 1};
    case Metric::sea_temperature: return {Message::sea_temperature, " °C", 0.5, 1};
    case Metric::tide_elevation: return {Message::tide_elevation, " m", 0.1, 2, &Theme::green};
    case Metric::current_speed: return {Message::current_speed, " kn", 0.1, 2};
    case Metric::current_direction: break;
  }
  return {Message::current_set, "°", 5, 0, &Theme::amber};
}

bool possible(Metric metric, double value) {
  if (!std::isfinite(value)) return false;
  switch (metric) {
    case Metric::air_temperature:
    case Metric::sea_temperature: return value >= -273.15;
    case Metric::tide_elevation:
    case Metric::current_direction: return true;
    case Metric::pressure: return value > 0;
    case Metric::humidity: return value >= 0 && value <= 100;
    default: return value >= 0;
  }
}

struct Conversion {
  double factor, offset;
  const char* label;
};

std::optional<Conversion> conversion(Metric metric, Unit unit) {
  if (unit == Unit::native) return Conversion{1, 0, metric_style(metric).unit};
  switch (metric) {
    case Metric::air_temperature:
    case Metric::sea_temperature:
      if (unit == Unit::fahrenheit) return Conversion{1.8, 32, " °F"};
      break;
    case Metric::wind_speed:
    case Metric::current_speed:
      if (unit == Unit::meters_per_second) return Conversion{1852.0 / 3600, 0, " m/s"};
      if (unit == Unit::kilometers_per_hour) return Conversion{1.852, 0, " km/h"};
      break;
    case Metric::depth:
    case Metric::tide_elevation:
      if (unit == Unit::feet) return Conversion{1 / 0.3048, 0, " ft"};
      break;
    case Metric::pressure:
      if (unit == Unit::kilopascals) return Conversion{0.1, 0, " kPa"};
      if (unit == Unit::inches_of_mercury) return Conversion{1 / 33.8638866667, 0, " inHg"};
      break;
    default: break;
  }
  return std::nullopt;
}

// Smaller units of the same quantity need more digits for the same precision.
int display_decimals(Metric metric, Unit unit) {
  const int extra = unit == Unit::kilopascals || unit == Unit::inches_of_mercury ? 1 : 0;
  return metric_style(metric).decimals + extra;
}

Message depth_reference_text(DepthReference reference) {
  switch (reference) {
    case DepthReference::transducer: return Message::below_transducer;
    case DepthReference::keel: return Message::below_keel;
    case DepthReference::waterline: return Message::below_waterline;
    case DepthReference::unspecified: break;
  }
  return Message::reference_unspecified;
}

TimeSeriesChart::Options chart_options(Metric metric) {
  const auto style = metric_style(metric);
  using Scale = TimeSeriesChart::Scale;
  const auto scale = metric == Metric::tide_elevation ? Scale::symmetric_zero
      : metric == Metric::current_direction ? Scale::bearing_degrees : Scale::automatic;
  return {{Message::history_of, style.title}, style.unit, style.minimum_half_range, style.decimals, scale, style.accent,
          metric == Metric::depth, {Message::forecast_of, style.title}};
}

} // namespace

std::optional<double> convert_environmental_value(Metric metric, Unit unit, double native_value) {
  const auto change = conversion(metric, unit);
  if (!change || !possible(metric, native_value)) return std::nullopt;
  if (metric == Metric::current_direction) return normalize_bearing(native_value);
  const double value = native_value * change->factor + change->offset;
  return std::isfinite(value) ? std::optional(value) : std::nullopt;
}

void EnvironmentalGauge::set_measurement(Reading<double> reading) {
  replace_reading(reading_, validate_reading(reading, [this](double value) { return possible(metric_, value); }));
}

bool EnvironmentalGauge::set_display_unit(Unit unit) {
  if (!conversion(metric_, unit)) return false;
  unit_ = unit;
  invalidate();
  return true;
}

void EnvironmentalGauge::set_depth_reference(DepthReference reference) {
  if (metric_ != Metric::depth) return;
  reference_ = depth_reference_text(reference);
  invalidate();
}

void EnvironmentalGauge::set_tide_datum(std::string_view datum) {
  if (metric_ != Metric::tide_elevation) return;
  reference_ = datum.empty() ? Label() : Label(Message::tide_datum, datum);
  invalidate();
}

void EnvironmentalGauge::draw_content(Frame& frame) {
  auto& p = frame.paint;
  const auto& s = frame.theme;
  const auto style = metric_style(metric_);
  auto shown = reading_;
  if (shown.value) shown.value = convert_environmental_value(metric_, unit_, *shown.value);
  const auto status = reading_.value && !shown.value ? DataQuality::invalid : frame.quality(shown);
  const auto readout = frame.reading_text(shown, status, display_decimals(metric_, unit_), conversion(metric_, unit_)->label);
  const auto size = canvas();
  p.text(frame.tr(style.title), {16, 25}, 14, s.text, Align::left, true, size.x - 32);
  p.text(readout, {size.x / 2, size.y / 2 + 8}, 34, status == DataQuality::valid ? style.accent.in(s) : quality_color(s, status),
         Align::center, true, size.x - 32);
  p.text(reference_.in(frame.language()), {size.x / 2, size.y / 2 + 53}, 11, s.muted, Align::center, false, size.x - 32);
  frame.readout(readout);
}

EnvironmentalChart::EnvironmentalChart(Metric metric) : TimeSeriesChart(chart_options(metric)), metric_(metric) {
  using namespace std::chrono_literals;
  const bool coastal = metric == Metric::tide_elevation || metric == Metric::current_speed || metric == Metric::current_direction;
  set_window(coastal ? 2h : 1h);
  if (coastal) set_future_window(22h);
}

bool EnvironmentalChart::set_display_unit(Unit unit) {
  const auto change = conversion(metric_, unit);
  if (!change) return false;
  if (unit == unit_) return true;
  unit_ = unit;
  set_display_units(change->label);
  clear_vertical_range();
  return true;
}

void EnvironmentalChart::set_depth_reference(DepthReference reference) {
  if (metric_ == Metric::depth) set_axis_reference(depth_reference_text(reference));
}

void EnvironmentalChart::set_tide_datum(std::string_view datum) {
  if (metric_ == Metric::tide_elevation) set_axis_reference(datum.empty() ? Label() : Label(Message::tide_datum, datum));
}

void EnvironmentalChart::set_direction_reference(HeadingReference reference) {
  if (metric_ == Metric::current_direction)
    set_axis_reference(reference == HeadingReference::true_north ? Message::set_true : Message::set_magnetic);
}

std::optional<double> EnvironmentalChart::prepare_value(double value) const {
  return possible(metric_, value) ? std::optional(value) : std::nullopt;
}

double EnvironmentalChart::display_value(double value) const {
  if (unit_ == Unit::native) return value;
  const auto change = *conversion(metric_, unit_);
  return value * change.factor + change.offset;
}

void MoonPhaseGauge::set_phase_reading(Reading<double> phase) {
  replace_reading(phase_, validate_reading(phase, [](double value) { return value >= 0 && value < 1; }));
}

void MoonPhaseGauge::draw_content(Frame& frame) {
  auto& p = frame.paint;
  const auto& s = frame.theme;
  constexpr Point center{160, 104};
  constexpr float radius = 52;
  p.text(frame.tr(Message::moon_phase), {16, 24}, 14, s.text, Align::left, true, 288);
  p.disc(center, radius + 1, s.face, s.border, 1);
  const auto status = frame.quality(phase_);
  if (!has_indicator(status)) {
    p.text(frame.quality_text(status), center, 24, quality_color(s, status), Align::center, true, 96);
    frame.readout(frame.quality_text(status));
    return;
  }
  const double phase = *phase_.value;
  if (phase > 0) p.moon(center, radius, static_cast<float>(phase), s.text, s.face);
  static constexpr std::array names{Message::new_moon, Message::waxing_crescent, Message::first_quarter, Message::waxing_gibbous,
                                    Message::full_moon, Message::waning_gibbous, Message::last_quarter, Message::waning_crescent};
  const auto name = Text(frame.tr(names[static_cast<std::size_t>(std::lround(phase * 8)) % 8])).add(frame.status_suffix(status));
  p.text(name, {160, 177}, 16, quality_color(s, status), Align::center, true, 290);
  p.text(frame.tr(Message::illuminated, {number(50 * (1 - std::cos(2 * std::numbers::pi * phase)))}), {160, 200}, 12, s.muted,
         Align::center, false, 290);
  frame.readout(name);
}

void SolarEventsGauge::set_event_readings(Reading<LocalTime> sunrise, Reading<LocalTime> sunset, std::string_view date,
                                          Daylight daylight) {
  const auto valid = [](LocalTime time) { return time >= LocalTime::zero() && time < std::chrono::hours{24}; };
  replace_reading(sunrise_, validate_reading(sunrise, valid));
  replace_reading(sunset_, validate_reading(sunset, valid));
  if (date_.view() == date && daylight_ == daylight) return;
  date_ = date;
  daylight_ = daylight;
  data_changed();
}

void SolarEventsGauge::draw_content(Frame& frame) {
  auto& p = frame.paint;
  const auto& s = frame.theme;
  p.text(frame.tr(Message::sunrise_and_sunset), {16, 24}, 14, s.text, Align::left, true, 165);
  p.text(date_, {304, 24}, 11, s.muted, Align::right, false, 115);
  if (daylight_ != Daylight::events) {
    const bool day = daylight_ == Daylight::polar_day;
    p.disc({160, 99}, 28, day ? s.amber : s.face, s.border, 1);
    const auto text = frame.tr(day ? Message::polar_day : Message::polar_night);
    p.text(text, {160, 155}, 18, s.text, Align::center, true, 288);
    frame.readout(text);
    return;
  }
  const auto rise_status = frame.quality(sunrise_), set_status = frame.quality(sunset_);
  const auto present = [&](const Reading<LocalTime>& time, DataQuality status) {
    if (!time.value) return Text(frame.quality_text(status));
    const std::chrono::hh_mm_ss clock{*time.value};
    return Text().add_padded(static_cast<int>(clock.hours().count()), 2).add(":")
        .add_padded(static_cast<int>(clock.minutes().count()), 2).add(frame.status_suffix(status));
  };
  const auto rise = present(sunrise_, rise_status), set = present(sunset_, set_status);
  p.text(frame.tr(Message::sunrise), {76, 67}, 12, s.muted, Align::center, true, 132);
  p.text(frame.tr(Message::sunset), {244, 67}, 12, s.muted, Align::center, true, 132);
  p.text(rise, {76, 103}, 29, rise_status == DataQuality::valid ? s.amber : quality_color(s, rise_status), Align::center, true, 132);
  p.text(set, {244, 103}, 29, set_status == DataQuality::valid ? s.amber : quality_color(s, set_status), Align::center, true, 132);
  frame.readout(frame.tr(Message::sun_readout, {rise, set}));

  constexpr float left = 24, right = 296, y = 162;
  const auto x = [](LocalTime time) { return left + (right - left) * static_cast<float>(time.count()) / 86400; };
  p.line({left, y}, {right, y}, 6, s.border);
  const bool rises = has_indicator(rise_status), sets = has_indicator(set_status);
  if (rises && sets) {
    if (*sunrise_.value <= *sunset_.value) {
      p.line({x(*sunrise_.value), y}, {x(*sunset_.value), y}, 6, s.amber);
    } else { // Daylight spans midnight.
      p.line({left, y}, {x(*sunset_.value), y}, 6, s.amber);
      p.line({x(*sunrise_.value), y}, {right, y}, 6, s.amber);
    }
  }
  if (rises) p.disc({x(*sunrise_.value), y}, 5, s.amber, s.panel, 1.5f);
  if (sets) p.disc({x(*sunset_.value), y}, 5, s.amber, s.panel, 1.5f);
  p.text("00:00", {left, 190}, 11, s.muted, Align::left);
  p.text(frame.tr(Message::local_time), {160, 190}, 11, s.muted, Align::center, false, 190);
  p.text("24:00", {right, 190}, 11, s.muted, Align::right);
}

void CurrentGauge::set_current_readings(Reading<double> speed_kn, Reading<double> set_deg, HeadingReference reference) {
  if (reference > HeadingReference::magnetic_north) set_deg.quality = DataQuality::invalid;
  else if (std::exchange(reference_, reference) != reference) data_changed();
  replace_reading(speed_, nonnegative_reading(speed_kn));
  replace_reading(set_, bearing_reading(set_deg));
}

bool CurrentGauge::set_speed_unit(Unit unit) {
  if (!conversion(Metric::current_speed, unit)) return false;
  unit_ = unit;
  invalidate();
  return true;
}

void CurrentGauge::draw_content(Frame& frame) {
  auto& p = frame.paint;
  const auto& s = frame.theme;
  constexpr Point center{106, 124};
  p.text(frame.tr(Message::current), {16, 24}, 14, s.text, Align::left, true, 288);
  p.disc(center, 66, s.face, s.border, 1);
  for (int mark = 0; mark < 360; mark += 15)
    p.radial_tick(center, static_cast<float>(mark), 61, mark % 90 == 0 ? 53.0f : 57.0f, 1.3f, s.tick);
  p.text(frame.tr(Message::north), {106, 49}, 11, s.muted);
  p.text(frame.tr(Message::east), {182, 124}, 11, s.muted);
  p.text(frame.tr(Message::south), {106, 199}, 11, s.muted);
  p.text(frame.tr(Message::west), {29, 124}, 11, s.muted);

  const auto status = frame.quality(set_);
  if (has_indicator(status)) p.arrow(center, static_cast<float>(*set_.value), 46, s.blue);
  p.disc(center, 3.6f, has_indicator(status) ? s.text : s.tick);
  auto speed = speed_;
  if (speed.value) speed.value = convert_environmental_value(Metric::current_speed, unit_, *speed.value);
  const auto speed_status = speed_.value && !speed.value ? DataQuality::invalid : frame.quality(speed);
  const auto readout = frame.reading_text(speed, speed_status, 2, conversion(Metric::current_speed, unit_)->label);
  p.text(readout, {247, 94}, 23, speed_status == DataQuality::valid ? s.blue : quality_color(s, speed_status),
         Align::center, true, 118);
  Text bearing(frame.quality_text(status));
  if (set_.value) {
    bearing.clear();
    bearing.add_padded(static_cast<int>(std::lround(*set_.value) % 360), 3).add("°").add(frame.status_suffix(status));
  }
  p.text(bearing, {247, 132}, 19, quality_color(s, status), Align::center, true, 118);
  p.text(frame.tr(reference_ == HeadingReference::true_north ? Message::set_true : Message::set_magnetic), {247, 157}, 11,
         s.muted, Align::center, false, 118);
  frame.readout(frame.tr(Message::current_readout, {readout, bearing}));
}

} // namespace uwd
