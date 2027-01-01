// Copyright (c) 2026 Mikhail Grushinskiy

#include "uwd/circular_gauge.hpp"

#include <algorithm>
#include <cmath>

namespace uwd {
namespace {

float bounded(float value, float low, float high, float fallback) {
  return std::isfinite(value) ? std::clamp(value, low, high) : fallback;
}

CircularGauge::Style checked(CircularGauge::Style style) {
  const CircularGauge::Style defaults;
  const float sweep = style.end_bearing - style.start_bearing;
  if (!(sweep > 0 && sweep <= 360) || !(std::abs(style.start_bearing) <= 720)) {
    style.start_bearing = defaults.start_bearing;
    style.end_bearing = defaults.end_bearing;
  }
  style.major_ticks = std::clamp(style.major_ticks, 2, 73);
  style.minor_ticks = std::clamp(style.minor_ticks, 0, 16);
  style.decimals = std::clamp(style.decimals, 0, 6);
  style.ring_width = bounded(style.ring_width, 0, 1, defaults.ring_width);
  style.zone_width = bounded(style.zone_width, 0, 1, defaults.zone_width);
  style.value_arc_width = bounded(style.value_arc_width, 0, 0.5f, 0);
  style.major_tick_length = bounded(style.major_tick_length, 0, 0.35f, defaults.major_tick_length);
  style.minor_tick_length = bounded(style.minor_tick_length, 0, 0.35f, defaults.minor_tick_length);
  style.label_radius = bounded(style.label_radius, 0, 1, defaults.label_radius);
  style.title_offset = bounded(style.title_offset, -0.85f, 0.85f, defaults.title_offset);
  style.unit_offset = bounded(style.unit_offset, -0.85f, 0.85f, defaults.unit_offset);
  style.value_offset = bounded(style.value_offset, -0.85f, 0.85f, defaults.value_offset);
  style.needle_length = bounded(style.needle_length, 0, 1, defaults.needle_length);
  style.hub_radius = bounded(style.hub_radius, 0, 0.5f, defaults.hub_radius);
  return style;
}

// The dial is drawn with a radius of 100 around the origin.
constexpr float radius = 100;

} // namespace

void draw_card(Frame& frame, Rect bounds) {
  frame.paint.box(bounds, frame.theme.panel_radius, frame.theme.panel, frame.theme.border, 1);
}

void CircularGauge::set_range(double low, double high) {
  if (!valid_range(low, high)) return;
  low_ = low;
  high_ = high;
  value_ = std::clamp(reading_.value.value_or(low), low, high);
  invalidate();
}

void CircularGauge::set_reading(Reading<double> reading) {
  reading = validate_reading(reading, [this](double value) { return accepts_value(value); });
  if (reading.value) value_ = std::clamp(*reading.value, low_, high_);
  replace_reading(reading_, reading);
}

bool CircularGauge::over_range() const {
  return reading_.value && (*reading_.value < low_ || *reading_.value > high_);
}

std::optional<double> CircularGauge::displayed_value() const {
  return reading_.value && !style_.show_unclamped_readout ? value_ : reading_.value;
}

void CircularGauge::set_title(Label title) {
  title_ = std::move(title);
  invalidate();
}

void CircularGauge::set_unit(std::string unit) {
  unit_ = std::move(unit);
  invalidate();
}

void CircularGauge::set_major_labels(std::vector<std::string> labels) {
  major_labels_ = std::move(labels);
  invalidate();
}

void CircularGauge::set_zones(std::vector<Zone> zones) {
  std::erase_if(zones, [](const Zone& zone) { return !valid_range(zone.from_value, zone.to_value); });
  zones_ = std::move(zones);
  invalidate();
}

void CircularGauge::set_style(const Style& style) {
  style_ = checked(style);
  invalidate();
}

void CircularGauge::set_card_visible(bool visible) {
  card_ = visible;
  invalidate();
}

float CircularGauge::bearing(double value) const {
  return std::lerp(style_.start_bearing, style_.end_bearing, static_cast<float>(scale_fraction(value, low_, high_)));
}

Text CircularGauge::format_major_label(int index, double value) const {
  if (static_cast<std::size_t>(index) < major_labels_.size()) return std::string_view(major_labels_[static_cast<std::size_t>(index)]);
  // No decimals when the whole scale does without them.
  const double step = (high_ - low_) / (style_.major_ticks - 1);
  return number(value, std::trunc(low_) == low_ && std::trunc(step) == step ? 0 : style_.decimals);
}

Text CircularGauge::format_value(double value) const { return number(value, style_.decimals); }

Text CircularGauge::readout_text(const Frame&, DataQuality) const {
  const auto value = displayed_value();
  return value ? format_value(*value) : Text();
}

void CircularGauge::draw_scale(Frame& frame) const {
  auto& p = frame.paint;
  const auto& theme = frame.theme;
  const float ring = radius * style_.ring_width, track = radius * style_.value_arc_width;
  p.disc({}, radius, theme.face, theme.border, std::max(ring, 1.0f));
  float outer = radius - std::max(ring, 1.0f);
  if (track > 0) {
    outer -= 2 + track;
    p.arc({}, outer + track / 2, track, style_.start_bearing, style_.end_bearing, theme.border, true);
    outer -= 2;
  }
  // Zones lie on a wide ring, or just inside the track of a value arc.
  const float width = radius * style_.zone_width;
  const bool on_ring = track == 0 && ring >= width;
  const float zone_radius = on_ring ? radius - ring / 2 : outer - width / 2;
  for (const auto& zone : zones_) {
    const double from = std::max(zone.from_value, low_), to = std::min(zone.to_value, high_);
    if (from < to) p.arc({}, zone_radius, width, bearing(from), bearing(to), zone.color.in(theme), false);
  }
  if (!on_ring && !zones_.empty()) outer -= width;
  outer -= 2;

  const bool closed = style_.end_bearing - style_.start_bearing == 360;
  const int steps = (style_.major_ticks - 1) * (style_.minor_ticks + 1);
  for (int step = 0; step <= steps; ++step) {
    const float share = static_cast<float>(step) / static_cast<float>(steps);
    const float angle = std::lerp(style_.start_bearing, style_.end_bearing, share);
    const bool major = step % (style_.minor_ticks + 1) == 0;
    if (step == steps && closed) break; // The first tick is already here.
    p.radial_tick({}, angle, outer, outer - radius * (major ? style_.major_tick_length : style_.minor_tick_length),
                  major ? 1.6f : 1.0f, theme.tick.with_opacity(major ? 1.0f : 0.8f));
  }
  for (int i = 0; i < style_.major_ticks; ++i) {
    const double share = static_cast<double>(i) / (style_.major_ticks - 1);
    const auto label = format_major_label(i, std::lerp(low_, high_, share));
    if (closed && i == style_.major_ticks - 1 && !format_major_label(0, low_).empty()) break; // So is the first label.
    p.text(label, polar({}, radius * style_.label_radius, std::lerp(style_.start_bearing, style_.end_bearing, static_cast<float>(share))),
           8.5f, theme.text, Align::center, true, 46);
  }
  p.text(title_.in(frame.language()), {0, radius * style_.title_offset}, 8.5f, theme.muted, Align::center, false, 110);
  p.text(unit_, {0, radius * style_.unit_offset}, 8.5f, theme.muted, Align::center, false, 110);
}

void CircularGauge::draw(Frame& frame) {
  auto& p = frame.paint;
  const auto& theme = frame.theme;
  if (card_) draw_card(frame, bounds());
  const auto fit = fit_box(bounds(), 2 * radius / 0.95f, 2 * radius / 0.95f);
  const auto outside = p.push({bounds().x + bounds().width / 2, bounds().y + bounds().height / 2}, fit.scale);
  draw_scale(frame);

  const auto status = frame.quality(reading_);
  const auto readout_status = readout_quality(frame);
  const bool limited = over_range();
  const Color accent = limited ? theme.amber : style_.accent.in(theme);
  if (has_indicator(status)) {
    const float angle = bearing(value_);
    if (style_.value_arc_width > 0) {
      const float track = radius * style_.value_arc_width;
      p.arc({}, radius - std::max(radius * style_.ring_width, 1.0f) - 2 - track / 2, track,
            style_.start_bearing, std::max(angle, style_.start_bearing + 0.1f), accent, true);
    }
    if (style_.needle_length > 0) p.line({}, polar({}, radius * style_.needle_length, angle), 2.6f, accent);
    p.disc({}, radius * style_.hub_radius, theme.text);
  }
  if (status != DataQuality::valid && status != readout_status) {
    p.text(frame.tr(Message::direction_status, {frame.quality_text(status)}), {0, -36}, 9, quality_color(theme, status),
           Align::center, false, 130);
  }

  auto readout = readout_text(frame, readout_status);
  if (readout.empty()) readout.add(frame.quality_text(readout_status));
  const Color ink = readout_status == DataQuality::valid && limited ? theme.amber : quality_color(theme, readout_status);
  p.text(readout, {0, radius * style_.value_offset}, 18, ink, Align::center, true, radius * style_.value_width);
  std::string_view flag;
  if (readout_status == DataQuality::estimated || readout_status == DataQuality::stale) flag = frame.quality_text(readout_status);
  else if (readout_status == DataQuality::valid && limited) flag = frame.tr(*reading_.value < low_ ? Message::low : Message::high);
  p.text(flag, {0, radius * 0.80f}, 8.5f, ink, Align::center, true, 60);
  p.set_transform(outside);

  if (!flag.empty()) readout.add(" ").add(flag);
  frame.readout(readout);
}

} // namespace uwd
