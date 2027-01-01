// Copyright (c) 2026 Mikhail Grushinskiy

#include "uwd/numeric_display.hpp"
#include "uwd/circular_gauge.hpp"

#include <algorithm>
#include <cmath>
#include <utility>

namespace uwd {

NumericDisplay::NumericDisplay(Label title, std::string unit, int decimals)
    : title_(std::move(title)), unit_(std::move(unit)), decimals_(std::clamp(decimals, 0, 6)) {}

void NumericDisplay::set_title(Label title) {
  title_ = std::move(title);
  invalidate();
}

void NumericDisplay::set_unit(std::string unit) {
  unit_ = std::move(unit);
  invalidate();
}

void NumericDisplay::set_decimals(int decimals) {
  decimals_ = std::clamp(decimals, 0, 6);
  invalidate();
}

Text NumericDisplay::format_value(double value) const { return number(value, decimals_); }

Text BearingDisplay::format_value(double value) const {
  return Text().add_padded(static_cast<int>(std::lround(*normalize_bearing(value))) % 360, 3);
}

void NumericDisplay::draw(Frame& frame) {
  const auto b = bounds();
  auto& p = frame.paint;
  const auto& t = frame.theme;
  Painter::Clip clip(p, b);
  if (card_) draw_card(frame, b);
  const auto status = frame.quality(reading_);
  const auto color = status == DataQuality::valid ? accent_.in(t) : quality_color(t, status);
  const auto title = title_.in(frame.language());
  const auto value = reading_.value ? format_value(*reading_.value) : Text(frame.quality_text(status));
  const auto flag = frame.status_suffix(status);

  const float pad = std::min(b.width * .085f, b.height * .15f);
  const float left = b.x + pad, width = b.width - 2 * pad;
  const float scale = std::max(1.f, t.font_scale);
  const float small = std::min(b.height * .165f, width * .115f) / scale;
  const float top = b.y + b.height * .235f;
  const float flag_width = std::min(width * .43f, p.measure(flag, small, true));
  p.text(title, {left, top}, small, t.muted, Align::left, true, width - flag_width);
  p.text(flag, {left + width, top}, small, color, Align::right, true, flag_width);

  const float unit_width = std::min(width * .34f, p.measure(unit_, small));
  const float room = unit_.empty() ? width : width - unit_width - pad * .55f;
  const float size = std::min(b.height * .46f, width * .36f) / scale;
  const float y = b.y + b.height * .64f;
  p.text(value, {left, y}, size, color, Align::left, true, room);
  p.text(unit_, {left + width, y + b.height * .065f}, small, t.muted, Align::right, false, unit_width);

  auto summary = title;
  if (!summary.empty()) summary.add(" ");
  summary.add(value);
  if (reading_.value && !unit_.empty()) summary.add(" ").add(unit_);
  frame.readout(summary.add(flag));
}

} // namespace uwd
