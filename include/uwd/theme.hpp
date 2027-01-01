// Copyright (c) 2026 Mikhail Grushinskiy

#pragma once

#include "uwd/font.hpp"
#include "uwd/geometry.hpp"
#include "uwd/measurement.hpp"

namespace uwd {

struct Theme {
  Color background = rgb(0x0b1015); // Behind the panels. Hosts with their own scene leave it out.
  Color panel = rgb(0x12171c);      // Lower its alpha to float instruments over a chart.
  Color face = rgb(0x232a32);
  Color border = rgb(0x343e49);
  Color tick = rgb(0x9ba9b5);
  Color text = rgb(0xf1f5f9);
  Color muted = rgb(0xa9b7c5);
  Color blue = rgb(0x38a9fa);
  Color green = rgb(0x60ca86);
  Color amber = rgb(0xffb347);
  Color red = rgb(0xff6464);
  Color needle = rgb(0xff4d4d);
  Color port = rgb(0xff6464);
  Color starboard = rgb(0x60ca86);
  Color missing = rgb(0xa9b7c5);
  Color stale = rgb(0xffb347);
  Color invalid = rgb(0xff6464);
  Color estimated = rgb(0x38a9fa);
  Color forecast = rgb(0x38a9fa);
  float forecast_opacity = 0.08f;
  float panel_radius = 10;
  float font_scale = 1; // 0.5 to 2.
  // The renderer must be created with the same atlas.
  const FontAtlas* font = &default_font();

  static Theme dusk() { return {}; }
  static Theme day();   // Dark ink on light panels, for direct sun.
  static Theme night(); // Dim red ink that preserves night vision.
};

// A fixed color, or a role such as &Theme::red that follows the current theme.
class Ink {
public:
  constexpr Ink(Color color) : color_(color) {}
  constexpr Ink(Color Theme::* role) : role_(role) {}
  constexpr Color in(const Theme& theme) const { return role_ ? theme.*role_ : color_; }
private:
  Color color_{};
  Color Theme::* role_ = nullptr;
};

Color quality_color(const Theme& theme, DataQuality quality);

} // namespace uwd
