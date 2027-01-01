// Copyright (c) 2026 Mikhail Grushinskiy

#include "uwd/ins_gauges.hpp"

#include <algorithm>
#include <array>
#include <cmath>

namespace uwd {
namespace {

constexpr Point horizon_center{135, 134};
constexpr float horizon_radius = 82;

TimeSeriesChart::Options motion_options(MotionChart::Motion motion) {
  using Scale = TimeSeriesChart::Scale;
  switch (motion) {
    case MotionChart::Motion::heave: break;
    case MotionChart::Motion::yaw: return {Message::yaw_continuous, "°", 5, 1, Scale::continuous_degrees, &Theme::amber};
    case MotionChart::Motion::sway: return {Message::sway, " m", 0.1, 2, Scale::symmetric_zero, &Theme::green};
    case MotionChart::Motion::surge: return {Message::surge, " m", 0.1, 2, Scale::symmetric_zero};
  }
  return {Message::heave, " m", 0.1, 2, Scale::symmetric_zero};
}

} // namespace

void ArtificialHorizonGauge::set_attitude(const AttitudeReading& reading) {
  const auto measured = Reading<double>::measured;
  set_attitude_readings({measured(reading.roll_deg), measured(reading.pitch_deg), measured(reading.heave_m)});
}

void ArtificialHorizonGauge::set_attitude_readings(AttitudeMeasurements reading) {
  reading.roll_deg = finite_reading(reading.roll_deg);
  if (reading.roll_deg.value) reading.roll_deg.value = normalize_relative(*reading.roll_deg.value);
  replace_reading(reading_.roll_deg, reading.roll_deg);
  replace_reading(reading_.pitch_deg,
                  validate_reading(reading.pitch_deg, [](double pitch) { return std::abs(pitch) <= 90; }));
  replace_reading(reading_.heave_m, finite_reading(reading.heave_m));
}

bool ArtificialHorizonGauge::set_scale(const HorizonScale& scale) {
  if (!(scale.roll_limit_deg >= 1 && scale.roll_limit_deg <= 180 && scale.roll_tick_deg >= 1 &&
        scale.roll_tick_deg <= scale.roll_limit_deg && scale.pitch_spacing_deg >= 1 &&
        scale.pitch_spacing_deg <= 90 && scale.pitch_units_per_degree >= 0.05 &&
        scale.pitch_units_per_degree <= 20 && std::isfinite(scale.heave_limit_m) && scale.heave_limit_m > 0))
    return false;
  scale_ = scale;
  invalidate();
  return true;
}

// Starboard down turns the world counterclockwise, and bow up lowers its horizon.
void ArtificialHorizonGauge::draw_world(Frame& frame) const {
  auto& p = frame.paint;
  const auto& s = frame.theme;
  const auto roll = static_cast<float>(*reading_.roll_deg.value);
  const auto per_degree = static_cast<float>(scale_.pitch_units_per_degree);
  const float horizon = static_cast<float>(*reading_.pitch_deg.value) * per_degree;
  p.horizon(horizon_center, horizon_radius, horizon, 180 - roll, s.blue.with_opacity(0.5f), s.panel.with_opacity(0.67f));

  const auto place = [&](float x, float y) {
    const float angle = -roll * radians_per_degree;
    return Point{horizon_center.x + x * std::cos(angle) - y * std::sin(angle),
                 horizon_center.y + x * std::sin(angle) + y * std::cos(angle)};
  };
  // Marks end inside the round face.
  const auto chord = [](float y) {
    const float inside = horizon_radius - 1.5f;
    return std::sqrt(std::max(0.0f, inside * inside - y * y));
  };
  if (const float half = chord(horizon); half > 0) p.line(place(-half, horizon), place(half, horizon), 2, s.text);
  const int steps = static_cast<int>(90 / scale_.pitch_spacing_deg);
  for (int i = -steps; i <= steps; ++i) {
    const double mark = i * scale_.pitch_spacing_deg;
    const float y = horizon - per_degree * static_cast<float>(mark);
    const bool major = i % 2 == 0;
    const float half = std::min(chord(y), major ? 24.0f : 10.0f);
    if (i == 0 || half < 3) continue;
    p.line(place(-half, y), place(half, y), major ? 1.2f : 0.8f, s.text.with_opacity(0.85f));
    if (major && chord(y) > 48)
      for (const float side : {-1.0f, 1.0f}) p.text(number(mark), place(side * 36, y), 9, s.text);
  }
}

void ArtificialHorizonGauge::draw_content(Frame& frame) {
  auto& p = frame.paint;
  const auto& s = frame.theme;
  constexpr auto center = horizon_center;
  p.text(frame.tr(Message::artificial_horizon), {16, 24}, 14, s.text, Align::left, true, 288);
  p.disc(center, horizon_radius + 1, s.face, s.border, 1);
  const auto roll_status = frame.quality(reading_.roll_deg);
  const auto pitch_status = frame.quality(reading_.pitch_deg);
  const auto heave_status = frame.quality(reading_.heave_m);
  const auto roll = reading_.roll_deg.value, pitch = reading_.pitch_deg.value, heave = reading_.heave_m.value;
  const bool roll_limit = roll && std::abs(*roll) > scale_.roll_limit_deg;
  const bool pitch_limit = pitch && std::abs(*pitch) * scale_.pitch_units_per_degree > horizon_radius;
  const bool heave_limit = heave && std::abs(*heave) > scale_.heave_limit_m;
  const bool valid = has_indicator(roll_status) && has_indicator(pitch_status);
  if (valid) draw_world(frame);

  const int roll_steps = static_cast<int>(std::ceil(scale_.roll_limit_deg / scale_.roll_tick_deg));
  for (int i = -roll_steps; i <= roll_steps; ++i) {
    const double mark = std::clamp(i * scale_.roll_tick_deg, -scale_.roll_limit_deg, scale_.roll_limit_deg);
    const bool major = i % 3 == 0 || std::abs(i) == roll_steps;
    const auto angle = static_cast<float>(mark);
    p.radial_tick(center, angle, 94, major ? 87.0f : 90.0f, major ? 1.8f : 1.0f, s.tick);
    if (major && i != 0) p.text(number(mark), polar(center, 105, angle), 9, s.muted);
  }
  if (has_indicator(roll_status)) {
    const auto mark = static_cast<float>(std::clamp(*roll, -scale_.roll_limit_deg, scale_.roll_limit_deg));
    p.radial_tick(center, mark, 97, 84, 3, roll_limit ? s.red : s.amber);
  }
  p.line({100, 134}, {123, 134}, 2.8f, s.amber);
  p.line({147, 134}, {170, 134}, 2.8f, s.amber);
  p.disc(center, 3.2f, s.amber);
  if (!valid) p.text(Text(frame.tr(Message::attitude)).add(" —"), {135, 156}, 11, s.muted, Align::center, false, 130);

  const auto describe = [&](const Reading<double>& reading, DataQuality status, int decimals, const char* unit, bool limit) {
    auto text = frame.reading_text(reading, status, decimals, unit);
    if (limit) text.add(" ").add(frame.tr(Message::limit));
    return text;
  };
  const auto heave_name = frame.tr(Message::heave);
  const bool wide = p.measure(heave_name, 11, true) > 58; // Clears the roll scale from above.
  p.text(heave_name, {264, wide ? 63.0f : 76.0f}, 11, s.muted, Align::center, true, wide ? 86.0f : 0.0f);
  const auto heave_text = describe(reading_.heave_m, heave_status, 2, " m", heave_limit);
  p.text(heave_text, {264, 103}, 18, heave_limit ? s.amber : quality_color(s, heave_status), Align::center, true, 90);
  p.line({264, 131}, {264, 192}, 4, s.border);
  p.line({257, 161.5f}, {271, 161.5f}, 1.6f, s.tick);
  if (has_indicator(heave_status)) {
    const auto share = static_cast<float>(std::clamp(*heave / scale_.heave_limit_m, -1.0, 1.0));
    p.disc({264, 161.5f - share * 30.5f}, 5, heave_limit ? s.amber : s.green);
  }
  p.text(Text("±").add_number(scale_.heave_limit_m, scale_.heave_limit_m < 0.1 ? 3 : 2).add(" m"), {264, 206}, 10, s.muted);

  const auto roll_name = frame.tr(Message::roll), pitch_name = frame.tr(Message::pitch);
  const auto roll_text = describe(reading_.roll_deg, roll_status, 1, "°", roll_limit);
  const auto pitch_text = describe(reading_.pitch_deg, pitch_status, 1, "°", pitch_limit);
  // Beside the values, or above them in languages with longer names.
  const bool above = p.measure(roll_name, 11, true) > 34 || p.measure(pitch_name, 11, true) > 42;
  const float name_y = above ? 238.0f : 249.0f, value_y = above ? 255.0f : 249.0f, value_width = above ? 114.0f : 76.0f;
  p.text(roll_name, {22, name_y}, 11, s.muted, Align::left, true, 114);
  p.text(roll_text, {136, value_y}, 18, roll_limit ? s.amber : quality_color(s, roll_status), Align::right, true, value_width);
  p.text(pitch_name, {176, name_y}, 11, s.muted, Align::left, true, 122);
  p.text(pitch_text, {298, value_y}, 18, pitch_limit ? s.amber : quality_color(s, pitch_status), Align::right, true, value_width);
  frame.readout(frame.tr(Message::attitude_readout, {roll_text, pitch_text, heave_text}));
}

void WaveDirectionGauge::set_direction_readings(Reading<double> from_deg, Reading<double> confidence) {
  replace_reading(from_, bearing_reading(from_deg));
  replace_reading(confidence_, percent_reading(confidence));
}

void WaveDirectionGauge::draw_content(Frame& frame) {
  auto& p = frame.paint;
  const auto& s = frame.theme;
  constexpr Point center{160, 134};
  p.text(frame.tr(Message::wave_direction), {16, 24}, 14, s.text, Align::left, true, 170);
  p.disc(center, 80, s.face, s.border, 1);
  for (const float radius : {26.0f, 52.0f}) p.ring(center, radius, 1.1f, s.border);
  p.line({88, 134}, {232, 134}, 1, s.border);
  p.line({160, 62}, {160, 206}, 1, s.border);
  for (int bearing = 0; bearing < 360; bearing += 10) {
    const bool cardinal = bearing % 90 == 0;
    p.radial_tick(center, static_cast<float>(bearing), 75, cardinal ? 67.0f : 71.0f, cardinal ? 1.7f : 1.0f, s.tick);
  }
  p.text(frame.tr(Message::bow), {160, 45}, 10, s.muted, Align::center, false, 100);
  p.text(frame.tr(Message::port), {71, 134}, 10, s.muted, Align::right, false, 58);
  p.text(frame.tr(Message::starboard), {249, 134}, 10, s.muted, Align::left, false, 58);
  p.text(frame.tr(Message::stern), {160, 223}, 10, s.muted, Align::center, false, 100);

  const auto status = frame.quality(from_);
  const auto confidence_status = frame.quality(confidence_);
  const auto confidence = frame.tr(Message::confidence, {frame.reading_text(confidence_, confidence_status, 0, "%")});
  p.text(confidence, {304, 24}, 11,
         confidence_status == DataQuality::valid ? s.muted : quality_color(s, confidence_status), Align::right, false, 122);
  if (has_indicator(status)) p.arrow(center, static_cast<float>(*from_.value), 64, s.blue);
  // The boat, bow up.
  p.triangle({160, 121}, {166.5f, 137}, {153.5f, 137}, s.text);
  p.box({153.5f, 134.5f, 13, 11}, 2, s.text);

  static constexpr std::array sectors{
      Message::from_bow, Message::from_starboard_bow, Message::from_starboard_beam, Message::from_starboard_quarter,
      Message::from_stern, Message::from_port_quarter, Message::from_port_beam, Message::from_port_bow};
  Text readout(frame.quality_text(status));
  if (from_.value)
    readout = frame.tr(Message::relative_bearing, {number(static_cast<double>(std::lround(*from_.value) % 360))}).add(frame.status_suffix(status));
  p.text(readout, {16, 248}, 17, quality_color(s, status), Align::left, true, 142);
  if (has_indicator(status))
    p.text(frame.tr(sectors[static_cast<std::size_t>((*from_.value + 22.5) / 45) % 8]), {304, 248}, 12, s.blue, Align::right, true, 136);
  frame.readout(readout.add(" ").add(confidence));
}

void RateOfTurnGauge::set_limit_deg_per_min(double limit) {
  if (!std::isfinite(limit) || limit <= 0) return;
  limit_ = limit;
  invalidate();
}

void RateOfTurnGauge::draw_content(Frame& frame) {
  auto& p = frame.paint;
  const auto& s = frame.theme;
  constexpr Point hub{160, 170};
  p.text(frame.tr(Message::rate_of_turn), {16, 24}, 14, s.text, Align::left, true, 288);
  p.text(frame.tr(Message::port), {16, 56}, 12, s.port, Align::left, true, 90);
  p.text(frame.tr(Message::starboard), {304, 56}, 12, s.starboard, Align::right, true, 90);

  const auto status = frame.quality(rate_);
  const bool limited = rate_.value && std::abs(*rate_.value) > limit_;
  p.arc(hub, 108, 9, -90, 90, s.border, true);
  const auto angle = static_cast<float>(90 * std::clamp(rate_.value.value_or(0) / limit_, -1.0, 1.0));
  if (has_indicator(status))
    p.arc(hub, 108, 9, std::min(0.0f, angle) - 0.1f, std::max(0.0f, angle) + 0.1f,
          limited ? s.amber : angle < 0 ? s.port : s.starboard, true);
  for (int tick = -15; tick <= 15; ++tick) {
    const bool major = tick % 5 == 0;
    const float bearing = static_cast<float>(tick) * 6;
    const Color accent = tick < 0 ? s.port : tick > 0 ? s.starboard : s.text;
    p.radial_tick(hub, bearing, 100, major ? 89.0f : 95.0f, major ? 2.2f : 1.1f, major ? accent : s.tick);
    if (!major) continue;
    const double magnitude = limit_ * std::abs(tick) / 15.0;
    p.text(number(magnitude, magnitude < 10 && magnitude > 0 ? 1 : 0), polar(hub, 74, bearing), 11, s.muted,
           Align::center, false, 40);
  }
  if (has_indicator(status)) p.line(hub, polar(hub, 62, angle), 4, limited ? s.amber : s.blue);
  p.disc(hub, 7.5f, has_indicator(status) ? s.text : s.tick);
  auto readout = frame.reading_text(rate_, status, 1, " °/min");
  if (limited) readout.add(" ").add(frame.tr(Message::limit));
  p.text(readout, {160, 212}, 25, limited ? s.amber : quality_color(s, status), Align::center, true, 270);
  frame.readout(readout);
  if (has_indicator(status))
    p.text(frame.tr(*rate_.value < -0.05 ? Message::turning_port : *rate_.value > 0.05 ? Message::turning_starboard : Message::steady),
           {160, 244}, 11, s.muted, Align::center, true, 288);
}

MotionChart::MotionChart(Motion motion) : TimeSeriesChart(motion_options(motion)) {}

} // namespace uwd
