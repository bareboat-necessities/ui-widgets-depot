// Copyright (c) 2026 Mikhail Grushinskiy

#include "uwd/marine_gauges.hpp"

#include <algorithm>
#include <array>
#include <cmath>

namespace uwd {
namespace {

constexpr Point dial_center{160, 145};

void power_node(Frame& frame, Point at, Message title, std::string_view reading, Color accent,
                std::string_view detail = {}) {
  auto& p = frame.paint;
  p.box({at.x - 42, at.y - 31, 84, 62}, 6, accent.with_opacity(0.14f), accent.with_opacity(0.75f), 1.1f);
  p.text(frame.tr(title), {at.x, at.y - 16}, 11.5f, accent, Align::center, true, 76);
  p.text(reading, {at.x, at.y + (detail.empty() ? 6.0f : 0.0f)}, 15, frame.theme.text, Align::center, true, 73);
  p.text(detail, {at.x, at.y + 17}, 11, frame.theme.muted, Align::center, false, 73);
}

void feed_link(Frame& frame, Point from, Point to, const Reading<double>& reading, Color accent) {
  auto& p = frame.paint;
  const bool flowing = has_indicator(frame.quality(reading)) && *reading.value != 0;
  p.line(from, to, 2.8f, flowing ? accent : frame.theme.border);
  if (!flowing) return;
  const float direction = *reading.value > 0 ? 1.0f : -1.0f;
  const float length = std::hypot(to.x - from.x, to.y - from.y);
  const Point unit{direction * (to.x - from.x) / length, direction * (to.y - from.y) / length};
  const Point tip{(from.x + to.x) / 2 + 4 * unit.x, (from.y + to.y) / 2 + 4 * unit.y};
  const Point tail{tip.x - 5 * unit.x, tip.y - 5 * unit.y};
  p.line({tail.x - 3 * unit.y, tail.y + 3 * unit.x}, tip, 2.2f, accent);
  p.line({tail.x + 3 * unit.y, tail.y - 3 * unit.x}, tip, 2.2f, accent);
}

} // namespace

void MarineGauge::set_design_height(float height) {
  size_.y = height;
  invalidate();
}

Fit MarineGauge::fit() const {
  auto fit = fit_box(bounds(), size_.x, size_.y);
  if (fills_) fit.origin = {bounds().x, bounds().y};
  return fit;
}

Point MarineGauge::canvas() const {
  const float scale = fit().scale;
  return fills_ && scale > 0 ? Point{bounds().width / scale, bounds().height / scale} : size_;
}

void MarineGauge::draw(Frame& frame) {
  draw_card(frame, bounds());
  const auto placement = fit();
  const auto outside = frame.paint.push(placement.origin, placement.scale);
  draw_content(frame);
  frame.paint.set_transform(outside);
}

void CompassGauge::set_heading_reading(Reading<double> heading, HeadingReference reference) {
  if (reference > HeadingReference::magnetic_north) heading.quality = DataQuality::invalid;
  else if (std::exchange(reference_, reference) != reference) data_changed();
  replace_reading(heading_, bearing_reading(heading));
}

void CompassGauge::draw_content(Frame& frame) {
  auto& p = frame.paint;
  const auto& s = frame.theme;
  p.text(frame.tr(Message::compass), {16, 24}, 14, s.text, Align::left, true, 150);
  p.text(frame.tr(reference_ == HeadingReference::true_north ? Message::true_north : Message::magnetic_north), {304, 24}, 13,
         s.muted, Align::right, false, 130);
  p.disc(dial_center, 94, s.face, s.border, 1.5f);

  const auto status = frame.quality(heading_);
  const auto heading = static_cast<float>(heading_.value.value_or(0));
  if (has_indicator(status)) {
    for (int bearing = 0; bearing < 360; bearing += 5) {
      const bool major = bearing % 30 == 0;
      p.radial_tick(dial_center, static_cast<float>(bearing) - heading, 88, major ? 76.0f : 82.0f,
                    major ? 2.0f : 1.0f, s.tick);
    }
    const std::array<std::pair<Message, Color>, 4> cardinals{
        {{Message::north, s.red}, {Message::east, s.text}, {Message::south, s.blue}, {Message::west, s.text}}};
    for (std::size_t i = 0; i < cardinals.size(); ++i) {
      const auto at = polar(dial_center, 58, 90 * static_cast<float>(i) - heading);
      p.box({at.x - 14, at.y - 14, 28, 28}, 6, cardinals[i].second.with_opacity(i % 2 == 0 ? 0.20f : 0.09f));
      p.text(frame.tr(cardinals[i].first), at, 16, cardinals[i].second, Align::center, true, 25);
    }
  }
  Text readout(frame.quality_text(status));
  if (heading_.value) {
    readout.clear();
    readout.add_padded(static_cast<int>(std::lround(*heading_.value) % 360), 3).add("°").add(frame.status_suffix(status));
  }
  p.text(readout, dial_center, 28, quality_color(s, status), Align::center, true, 84);
  frame.readout(readout);
  p.triangle({152, 43}, {168, 43}, {160, 54}, s.text);
}

void MarineAngleGauge::set_angle_reading(Reading<double> angle) {
  replace_reading(angle_, validate_reading(angle, [](double value) { return std::abs(value) <= 180; }));
}

void MarineAngleGauge::set_limit_deg(double limit) {
  if (!(limit > 0 && limit <= 180)) return;
  limit_ = limit;
  invalidate();
}

void MarineAngleGauge::draw_content(Frame& frame) {
  auto& p = frame.paint;
  const auto& s = frame.theme;
  const bool rudder = kind_ == Kind::rudder;
  const Color accent = rudder ? s.blue : s.amber;
  constexpr Point pivot{160, 86};
  constexpr float sweep = 53;

  const auto status = frame.quality(angle_);
  const bool limited = angle_.value && std::abs(*angle_.value) > limit_;
  auto readout = frame.reading_text(angle_, status, 1, "°");
  if (limited) readout.add(" ").add(frame.tr(Message::limit));
  p.text(frame.tr(rudder ? Message::rudder : Message::heel), {16, 24}, 14, s.text, Align::left, true, 110);
  p.text(readout, {304, 24}, 22, limited ? s.amber : quality_color(s, status), Align::right, true, 170);
  frame.readout(readout);

  p.arc(pivot, 124, 6, 180 - sweep, 180 + sweep, s.border, true);
  for (int tick = -9; tick <= 9; ++tick) {
    const bool major = tick % 3 == 0;
    const float angle = 180 - static_cast<float>(tick) * (sweep / 9);
    p.radial_tick(pivot, angle, 116, major ? 104.0f : 110.0f, major ? 2.2f : 1.4f, s.tick);
    if (!major || tick == 0) continue;
    const double value = limit_ * tick / 9.0;
    int decimals = std::abs(value - std::round(value)) > 0.01 ? 1 : 0;
    while (decimals < 3 && std::abs(value) * std::pow(10.0, decimals) < 1.0) ++decimals;
    p.text(Text(value > 0 ? "+" : "").add_number(value, decimals), polar(pivot, 144, angle), 12, s.muted,
           Align::center, false, 41);
  }
  if (has_indicator(status)) {
    const auto share = static_cast<float>(std::clamp(*angle_.value / limit_, -1.0, 1.0));
    const float angle = 180 - sweep * share;
    // Fill the track from amidships to the pointer.
    p.arc(pivot, 124, 6, std::min(180.0f, angle) - 0.1f, std::max(180.0f, angle) + 0.1f, accent, true);
    p.line(pivot, polar(pivot, 100, angle), 5, accent);
  }
  p.disc(pivot, 6.5f, has_indicator(status) ? accent : s.tick);
  p.text(frame.tr(Message::port), {16, 226}, 11, s.port, Align::left, true, 84);
  p.text(frame.tr(Message::starboard), {304, 226}, 11, s.starboard, Align::right, true, 84);
}

void TankLevelsGauge::set_tanks(const std::vector<TankLevel>& tanks) {
  std::vector<TankReading> readings;
  readings.reserve(tanks.size());
  for (const auto& tank : tanks) readings.push_back({tank.name, Reading<double>::measured(tank.percent), tank.color});
  set_tank_readings(std::move(readings));
}

void TankLevelsGauge::set_tank_readings(std::vector<TankReading> tanks) {
  for (auto& tank : tanks) tank.percent = percent_reading(tank.percent);
  tanks_ = std::move(tanks);
  set_design_height(std::clamp(48.0f + 100.0f * static_cast<float>((tanks_.size() + 3) / 4), 250.0f, 100000.0f));
}

void TankLevelsGauge::set_level(std::size_t tank, Reading<double> percent) {
  if (tank < tanks_.size()) replace_reading(tanks_[tank].percent, percent_reading(percent));
}

void TankLevelsGauge::draw_content(Frame& frame) {
  auto& p = frame.paint;
  const auto& s = frame.theme;
  p.text(frame.tr(Message::tank_levels), {16, 24}, 14, s.text, Align::left, true, 288);
  if (tanks_.empty()) {
    p.text(frame.tr(Message::no_tanks), {160, 130}, 16, s.muted, Align::center, false, 288);
    frame.readout(frame.tr(Message::no_tanks));
    return;
  }
  const auto columns = std::min<std::size_t>(tanks_.size(), 4);
  const auto rows = (tanks_.size() + columns - 1) / columns;
  const float cell = 288 / static_cast<float>(columns), bar = std::min(55.0f, cell - 12);
  const float row_height = (design_size().y - 48) / static_cast<float>(rows);
  const float bar_height = row_height - 38;
  Text summary;
  for (std::size_t i = 0; i < tanks_.size(); ++i) {
    const auto& tank = tanks_[i];
    const auto status = frame.quality(tank.percent);
    const float x = 16 + (static_cast<float>(i % columns) + 0.5f) * cell;
    const float y = 49 + static_cast<float>(i / columns) * row_height;
    const auto name = tank.name.in(frame.language());
    p.text(name, {x, y + 5}, 12.5f, s.text, Align::center, false, cell - 6);
    const Rect body{x - bar / 2, y + 15, bar, bar_height};
    p.box(body, 7, s.face);
    if (has_indicator(status)) p.box_level(body, 7, tank.color.in(s), static_cast<float>(*tank.percent.value) / 100);
    p.box(body, 7, {}, s.border, 1);
    const auto level = frame.reading_text(tank.percent, status, 1, "%");
    p.text(level, {x, body.bottom() + 11}, 13, status == DataQuality::valid ? s.muted : quality_color(s, status),
           Align::center, false, cell - 6);
    summary.add(i ? ", " : "").add(name).add(" ").add(level);
  }
  frame.readout(summary);
}

EngineGauge::EngineGauge(Instrument instrument) : instrument_(instrument) {
  Style dial;
  dial.start_bearing = -132;
  dial.end_bearing = 132;
  dial.major_ticks = instrument == Instrument::oil_pressure ? 5 : 7;
  dial.minor_ticks = 3;
  dial.ring_width = 0.015f;
  dial.value_arc_width = 0.075f;
  dial.zone_width = 0.025f;
  dial.major_tick_length = 0.08f;
  dial.minor_tick_length = 0.045f;
  dial.label_radius = 0.64f;
  dial.value_offset = 0.40f;
  dial.value_width = 0.74f; // Between the ends of the scale.
  dial.title_offset = 0.66f;
  dial.needle_length = 0.52f;
  dial.hub_radius = 0.06f;
  dial.show_unclamped_readout = true;
  dial.accent = instrument == Instrument::temperature ? &Theme::amber : &Theme::blue;
  set_style(dial);
  set_range(0, instrument == Instrument::rpm ? 6000 : 120);
  set_title(instrument == Instrument::rpm ? Message::engine_rpm
            : instrument == Instrument::oil_pressure ? Message::oil_pressure : Message::engine_temperature);
}

bool EngineGauge::accepts_value(double value) const {
  return std::isfinite(value) && value >= (instrument_ == Instrument::temperature ? -273.15 : 0.0);
}

Text EngineGauge::format_major_label(int index, double value) const {
  if (static_cast<std::size_t>(index) < major_labels().size()) return CircularGauge::format_major_label(index, value);
  if (instrument_ == Instrument::rpm && std::abs(value) >= 1000 && std::abs(std::remainder(value, 1000.0)) < 1e-6)
    return number(value / 1000).add("k");
  return number(value);
}

Text EngineGauge::readout_text(const Frame& frame, DataQuality) const {
  const auto value = displayed_value();
  if (!value) return {};
  switch (instrument_) {
    case Instrument::rpm: return number(*value).add(" ").add(frame.tr(Message::rpm));
    case Instrument::oil_pressure: return number(*value, 1).add(" psi");
    case Instrument::temperature: break;
  }
  return number(*value, 1).add(" °C");
}

void ClockGauge::set_time_reading(Reading<std::chrono::seconds> since_midnight, std::string_view date) {
  using namespace std::chrono;
  since_midnight = validate_reading(since_midnight, [](seconds time) { return time >= seconds::zero() && time < hours{24}; });
  replace_reading(time_, since_midnight);
  if (date_.view() == date) return;
  date_.clear();
  date_.add(date);
  data_changed();
}

void ClockGauge::draw_content(Frame& frame) {
  auto& p = frame.paint;
  const auto& s = frame.theme;
  p.text(date_.empty() ? frame.tr(Message::clock) : date_.view(), {16, 24}, 14, s.text, Align::left, true, 155);
  const auto status = frame.quality(time_);
  Text readout(status == DataQuality::unavailable ? "—:—:—" : frame.quality_text(status));
  if (time_.value) {
    const std::chrono::hh_mm_ss time{*time_.value};
    readout.clear();
    readout.add_padded(static_cast<int>(time.hours().count()), 2).add(":")
        .add_padded(static_cast<int>(time.minutes().count()), 2).add(":")
        .add_padded(static_cast<int>(time.seconds().count()), 2).add(frame.status_suffix(status));
  }
  p.text(readout, {304, 24}, 17, quality_color(s, status), Align::right, true, 144);
  frame.readout(readout);

  p.disc(dial_center, 94, s.face, s.border, 1.5f);
  for (int tick = 0; tick < 60; ++tick) {
    const float angle = static_cast<float>(tick) * 6;
    const bool hour = tick % 5 == 0;
    p.radial_tick(dial_center, angle, 87, hour ? 77.0f : 82.0f, hour ? 2.0f : 1.0f, s.tick);
    if (hour) p.text(number(tick == 0 ? 12 : tick / 5), polar(dial_center, 64, angle), 14, s.text);
  }
  if (!has_indicator(status)) return;
  const auto seconds = static_cast<float>(time_.value->count());
  p.line(dial_center, polar(dial_center, 44, seconds / 120), 6, s.red);
  p.line(dial_center, polar(dial_center, 66, std::fmod(seconds, 3600.0f) / 10), 4, s.green);
  p.line(dial_center, polar(dial_center, 79, std::fmod(seconds, 60.0f) * 6), 1.6f, s.tick);
  p.disc(dial_center, 5, s.text);
}

void PowerFeedsGauge::set_feeds(const PowerFeeds& feeds) {
  const auto measured = Reading<double>::measured;
  set_feed_readings({measured(feeds.shore_w), measured(feeds.solar_w), measured(feeds.ac_load_w),
                     measured(feeds.dc_load_w), measured(feeds.battery_percent), measured(feeds.battery_w),
                     measured(feeds.inverter_w)});
}

void PowerFeedsGauge::set_feed_readings(const PowerReadings& feeds) {
  replace_reading(feeds_.shore_w, finite_reading(feeds.shore_w));
  replace_reading(feeds_.solar_w, nonnegative_reading(feeds.solar_w));
  replace_reading(feeds_.ac_load_w, nonnegative_reading(feeds.ac_load_w));
  replace_reading(feeds_.dc_load_w, nonnegative_reading(feeds.dc_load_w));
  replace_reading(feeds_.battery_percent, percent_reading(feeds.battery_percent));
  replace_reading(feeds_.battery_w, finite_reading(feeds.battery_w));
  replace_reading(feeds_.inverter_w, finite_reading(feeds.inverter_w));
}

void PowerFeedsGauge::draw_content(Frame& frame) {
  auto& p = frame.paint;
  const auto& s = frame.theme;
  const auto& f = feeds_;
  p.text(frame.tr(Message::electrical), {16, 24}, 14, s.text, Align::left, true, 288);
  constexpr float left = 58, middle = 160, right = 262, ac = 80, bus = 147, dc = 204;
  const auto watts = [&](const Reading<double>& value) { return frame.reading_text(value, frame.quality(value), 0, " W"); };

  p.line({left, bus}, {right, bus}, 2.8f, s.tick.with_opacity(0.6f));
  feed_link(frame, {left + 42, ac}, {middle - 42, ac}, f.shore_w, s.blue);
  feed_link(frame, {middle + 42, ac}, {right - 42, ac}, f.ac_load_w, s.blue);
  feed_link(frame, {middle, bus}, {middle, ac + 31}, f.inverter_w, s.blue);
  feed_link(frame, {left, dc - 31}, {left, bus}, f.battery_w, s.blue);
  feed_link(frame, {right, dc - 31}, {right, bus}, f.solar_w, s.blue);
  feed_link(frame, {middle, bus}, {middle, dc - 31}, f.dc_load_w, s.blue);
  p.disc({middle, bus}, 3.2f, s.tick);

  const auto charge = frame.reading_text(f.battery_percent, frame.quality(f.battery_percent), 1, "%");
  power_node(frame, {left, ac}, Message::shore_power, watts(f.shore_w), s.red);
  power_node(frame, {middle, ac}, Message::inverter, watts(f.inverter_w), s.blue);
  power_node(frame, {right, ac}, Message::ac_load, watts(f.ac_load_w), s.green);
  power_node(frame, {left, dc}, Message::battery, charge, s.blue, watts(f.battery_w));
  power_node(frame, {middle, dc}, Message::dc_load, watts(f.dc_load_w), s.green);
  power_node(frame, {right, dc}, Message::solar_power, watts(f.solar_w), s.amber);
  frame.readout(frame.tr(Message::power_readout, {charge, watts(f.solar_w), watts(f.shore_w)}));
}

} // namespace uwd
