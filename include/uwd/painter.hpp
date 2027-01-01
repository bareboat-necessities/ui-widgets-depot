// Copyright (c) 2026 Mikhail Grushinskiy

#pragma once

#include "uwd/draw_list.hpp"
#include "uwd/font.hpp"
#include "uwd/geometry.hpp"
#include "uwd/icon.hpp"

#include <string_view>

namespace uwd {

enum class Align { left, center, right };

// Records shapes into a DrawList. Coordinates pass through a uniform scale and
// a translation, so instruments draw in a fixed design space.
class Painter {
public:
  struct Transform {
    Point origin;
    float scale = 1;
  };

  Painter(DrawList& list, const FontAtlas& font, float font_scale = 1);

  const Transform& transform() const { return transform_; }
  // Applies a further transform and returns the previous one for set_transform().
  Transform push(Point origin, float scale);
  void set_transform(const Transform& transform) { transform_ = transform; }
  void set_font(const FontAtlas& font, float font_scale);
  // Decides the direction of lines and the shapes of Chinese characters.
  void set_language(Language language) { language_ = language; }
  Language language() const { return language_; }

  void box(Rect area, float radius, Color fill, Color border = {}, float border_width = 0);
  // The lower part of a box, up to a level between 0 and 1, for tanks and bars.
  void box_level(Rect area, float radius, Color fill, float level);
  void disc(Point center, float radius, Color fill, Color border = {}, float border_width = 0);
  void ring(Point center, float radius, float width, Color color);
  void line(Point from, Point to, float width, Color color);
  // Clockwise from one bearing to a larger one. The radius is the centre line.
  void arc(Point center, float radius, float width, float from, float to, Color color, bool round_caps);
  // Center a square OpenBridge symbol in area. Requires the built-in atlas.
  void icon(Icon symbol, Rect area, Color color);
  void triangle(Point a, Point b, Point c, Color color);
  // The horizon crosses the disc `offset` along `normal_bearing` from the centre.
  void horizon(Point center, float radius, float offset, float normal_bearing, Color sky, Color ground);
  void moon(Point center, float radius, float phase, Color lit, Color dark);

  void radial_tick(Point center, float bearing, float outside, float inside, float width, Color color);
  void arrow(Point origin, float bearing, float length, Color color);

  // `at` is the vertical middle of the capitals. Text wider than `max_width` shrinks to fit.
  void text(std::string_view text, Point at, float size, Color color, Align align = Align::center,
            bool bold = false, float max_width = 0);
  // Width at the given size, including the theme's font scale.
  float measure(std::string_view text, float size, bool bold = false) const;

  // Restricts drawing to a rectangle until the scope ends. Scopes nest.
  class Clip {
  public:
    Clip(Painter& painter, Rect area);
    ~Clip();
    Clip(const Clip&) = delete;
    Clip& operator=(const Clip&) = delete;
  private:
    Painter& painter_;
    DrawCommand previous_;
  };

private:
  Point map(Point p) const {
    return {transform_.origin.x + p.x * transform_.scale, transform_.origin.y + p.y * transform_.scale};
  }
  void add(Primitive primitive);

  DrawList& list_;
  const FontAtlas* font_;
  float font_scale_;
  Language language_ = Language::en;
  Transform transform_;
  DrawCommand clip_{};
};

} // namespace uwd
