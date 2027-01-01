// Copyright (c) 2026 Mikhail Grushinskiy

#pragma once

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <numbers>

namespace uwd {

struct Point {
  float x = 0, y = 0;
  bool operator==(const Point&) const = default;
};

struct Rect {
  float x = 0, y = 0, width = 0, height = 0;
  bool operator==(const Rect&) const = default;
  constexpr float right() const { return x + width; }
  constexpr float bottom() const { return y + height; }
  constexpr bool empty() const { return !(width > 0 && height > 0); }
  constexpr bool contains(Point p) const { return p.x >= x && p.y >= y && p.x < right() && p.y < bottom(); }
  constexpr Rect inset(float by) const { return {x + by, y + by, width - 2 * by, height - 2 * by}; }
};

// Straight-alpha display (sRGB-encoded) color.
struct Color {
  std::uint8_t r = 0, g = 0, b = 0, a = 0;
  bool operator==(const Color&) const = default;
  constexpr Color with_opacity(float opacity) const {
    const float scaled = opacity >= 1 ? a : opacity > 0 ? a * opacity + 0.5f : 0.0f;
    return {r, g, b, static_cast<std::uint8_t>(scaled)};
  }
};

constexpr Color rgb(std::uint32_t hex) {
  return {static_cast<std::uint8_t>(hex >> 16), static_cast<std::uint8_t>(hex >> 8),
          static_cast<std::uint8_t>(hex), 255};
}

inline constexpr float radians_per_degree = std::numbers::pi_v<float> / 180.0f;

// Bearings run clockwise from the top of the screen, in degrees.
inline Point polar(Point center, float radius, float bearing) {
  const float angle = bearing * radians_per_degree;
  return {center.x + radius * std::sin(angle), center.y - radius * std::cos(angle)};
}

// The largest centred placement of a design box inside an area.
struct Fit {
  Point origin;
  float scale = 0;
  Point to_design(Point p) const {
    return scale > 0 ? Point{(p.x - origin.x) / scale, (p.y - origin.y) / scale} : Point{};
  }
};

inline Fit fit_box(Rect area, float width, float height) {
  if (area.empty() || !(width > 0 && height > 0)) return {};
  const float scale = std::min(area.width / width, area.height / height);
  return {{area.x + (area.width - width * scale) / 2, area.y + (area.height - height * scale) / 2}, scale};
}

} // namespace uwd
