// Copyright (c) 2026 Mikhail Grushinskiy

#pragma once

#include "uwd/painter.hpp"
#include "uwd/theme.hpp"

#include <cmath>

// What the controls have in common.
namespace uwd::detail {

inline constexpr float corner = 8, text_size = 17, small_text_size = 13, side_padding = 14;
inline constexpr float disabled_opacity = 0.4f;

inline Color mix(Color a, Color b, float share) {
  const auto channel = [share](std::uint8_t from, std::uint8_t to) {
    return static_cast<std::uint8_t>(std::lround(std::lerp(static_cast<float>(from), static_cast<float>(to), share)));
  };
  return {channel(a.r, b.r), channel(a.g, b.g), channel(a.b, b.b), channel(a.a, b.a)};
}

// Text and marks on a strongly colored area, such as a primary button.
inline Color on_color(const Theme& theme) {
  auto color = theme.panel;
  color.a = 255;
  return color;
}

// How a surface answers to a pointer.
inline Color touched(const Theme& theme, Color surface, bool pressed, bool hovered) {
  return pressed ? mix(surface, theme.text, 0.22f) : hovered ? mix(surface, theme.text, 0.08f) : surface;
}

inline void check_mark(Painter& paint, Point middle, float size, Color color) {
  const Point corner_point{middle.x - 0.1f * size, middle.y + 0.3f * size};
  paint.line({middle.x - 0.38f * size, middle.y + 0.02f * size}, corner_point, 0.14f * size, color);
  paint.line(corner_point, {middle.x + 0.4f * size, middle.y - 0.28f * size}, 0.14f * size, color);
}

// Points to a bearing: 90 is right and 180 down.
inline void chevron(Painter& paint, Point middle, float size, float bearing, Color color) {
  const auto tip = polar(middle, size / 4, bearing);
  paint.line(tip, polar(tip, size * 0.7f, bearing + 135), 2, color);
  paint.line(tip, polar(tip, size * 0.7f, bearing - 135), 2, color);
}

} // namespace uwd::detail
