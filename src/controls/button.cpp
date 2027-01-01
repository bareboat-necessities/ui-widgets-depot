// Copyright (c) 2026 Mikhail Grushinskiy

#include "uwd/controls/button.hpp"

#include "controls/style.hpp"

#include <algorithm>

namespace uwd {

void Button::set_text(Label text) {
  text_ = std::move(text);
  invalidate();
}

void Button::set_icon(Icon icon) {
  icon_ = icon;
  invalidate();
}

void Button::set_style(Style style) {
  style_ = style;
  invalidate();
}

void Button::draw(Frame& frame) {
  const auto& theme = frame.theme;
  const auto text = text_.in(frame.language());
  frame.readout(text);
  const bool filled = style_ == Style::primary || style_ == Style::danger;
  const auto surface = style_ == Style::primary ? theme.blue : style_ == Style::danger ? theme.red : theme.face;
  auto fill = detail::touched(theme, surface, pressed(), hovered());
  auto border = filled ? Color{} : theme.border;
  auto ink = filled ? detail::on_color(theme) : style_ == Style::flat ? theme.blue : theme.text;
  if (style_ == Style::flat) {
    border = {};
    if (!pressed() && !hovered()) fill = {};
  }
  if (!enabled()) {
    fill = fill.with_opacity(detail::disabled_opacity);
    ink = ink.with_opacity(detail::disabled_opacity);
  }
  frame.paint.box(bounds(), detail::corner, fill, border, 1);
  auto label = bounds();
  if (icon_ != Icon::none) {
    const auto inner = bounds().inset(6);
    if (text.empty()) {
      frame.paint.icon(icon_, inner, ink);
    } else if (!inner.empty()) {
      const float side = std::min({inner.height, inner.width / 3, 28.0f});
      const bool rtl = right_to_left(frame.language());
      frame.paint.icon(icon_, {rtl ? inner.right() - side : inner.x, inner.y, side, inner.height}, ink);
      label.width -= side + 6;
      if (!rtl) label.x += side + 6;
    }
  }
  if (!text.empty())
    frame.paint.text(text, {label.x + label.width / 2, label.y + label.height / 2}, detail::text_size, ink,
                     Align::center, filled, std::max(1.0f, label.width - detail::side_padding));
  draw_focus(frame, bounds(), detail::corner);
}

} // namespace uwd
