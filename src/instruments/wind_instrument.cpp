// Copyright (c) 2026 Mikhail Grushinskiy

#include "uwd/wind_instrument.hpp"

namespace uwd {

WindAngleGauge::WindAngleGauge() {
  set_title(Message::apparent_wind);
  set_unit("AWA");
  set_range(-180, 180);
  Style dial;
  dial.start_bearing = -180;
  dial.end_bearing = 180;
  dial.major_ticks = 13;
  dial.minor_ticks = 2;
  dial.value_offset = 0.38f;
  dial.value_width = 0.66f; // Between the labels of 120 degrees.
  set_style(dial);
  // The close-hauled sectors, with caution at the bow and stern.
  set_zones({{-60, -20, &Theme::port}, {-20, 20, &Theme::amber}, {20, 60, &Theme::starboard},
             {160, 180, &Theme::amber}, {-180, -160, &Theme::amber}});
}

void WindAngleGauge::set_angle_reading(Reading<double> degrees) {
  degrees = finite_reading(degrees);
  if (degrees.value) degrees.value = normalize_relative(*degrees.value);
  set_reading(degrees);
}

void WindAngleGauge::set_speed_reading(Reading<double> knots) { replace_reading(speed_, nonnegative_reading(knots)); }

Text WindAngleGauge::format_major_label(int index, double value) const {
  if (index == 0) return {}; // The stern is labelled once, as 180.
  return number(value);
}

Text WindAngleGauge::readout_text(const Frame&, DataQuality) const {
  return speed_.value ? number(*speed_.value, 1).add(" kn") : Text();
}

WindSpeedGauge::WindSpeedGauge() {
  set_title(Message::wind_speed);
  set_unit("kn");
  set_range(0, 40);
  Style dial;
  dial.decimals = 1;
  set_style(dial);
}

WindInstrumentPanel::WindInstrumentPanel() : angle_(add<WindAngleGauge>()), speed_(add<WindSpeedGauge>()) {
  angle_.set_card_visible(false);
  speed_.set_card_visible(false);
}

void WindInstrumentPanel::set_wind(double angle_deg, double speed_kn) {
  set_wind_readings(Reading<double>::measured(angle_deg), Reading<double>::measured(speed_kn));
}

void WindInstrumentPanel::set_wind_readings(Reading<double> angle, Reading<double> speed) {
  angle_.set_angle_reading(angle);
  angle_.set_speed_reading(speed);
  speed_.set_reading(speed);
}

void WindInstrumentPanel::set_stale_timeout(Duration timeout) {
  Widget::set_stale_timeout(timeout);
  angle_.set_stale_timeout(timeout);
  speed_.set_stale_timeout(timeout);
}

void WindInstrumentPanel::set_refresh_interval(Duration interval) {
  Widget::set_refresh_interval(interval);
  angle_.set_refresh_interval(interval);
  speed_.set_refresh_interval(interval);
}

void WindInstrumentPanel::arrange() {
  // This also runs while the constructor adds the dials, before angle_ and speed_ are set.
  if (children().size() < 2) return;
  auto &angle = *children()[0], &speed = *children()[1];
  const auto area = bounds().inset(8);
  const float strip = std::min(28.0f, area.height * 0.1f);
  const float height = area.height - strip;
  if (area.width >= height) {
    const float half = (area.width - 8) / 2;
    place(angle, {area.x, area.y, half, height});
    place(speed, {area.x + half + 8, area.y, half, height});
  } else {
    const float half = (height - 8) / 2;
    place(angle, {area.x, area.y, area.width, half});
    place(speed, {area.x, area.y + half + 8, area.width, half});
  }
}

void WindInstrumentPanel::draw(Frame& frame) {
  draw_card(frame, bounds());
  Container::draw(frame);
  const auto& angle = angle_.reading();
  const auto& speed = speed_.reading();
  const auto text = Text("AWA ").add(frame.reading_text(angle, frame.quality(angle), 0, "°"))
      .add("   |   AWS ").add(frame.reading_text(speed, frame.quality(speed), 1, " kn"));
  const auto area = bounds().inset(8);
  const float strip = std::min(28.0f, area.height * 0.1f);
  frame.paint.text(text, {area.x + area.width / 2, area.bottom() - strip / 2}, strip * 0.55f, frame.theme.text,
                   Align::center, false, area.width - 8);
  frame.readout(text);
}

} // namespace uwd
