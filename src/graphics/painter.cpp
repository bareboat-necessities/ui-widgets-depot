// Copyright (c) 2026 Mikhail Grushinskiy

#include "uwd/painter.hpp"

#include "text/shaping.hpp"

#include <algorithm>
#include <atomic>
#include <cmath>

namespace uwd {

void DrawList::begin(int width, int height) {
  primitives_.clear();
  commands_.clear();
  width_ = std::max(0, width);
  height_ = std::max(0, height);
  // Unique across lists, so that a renderer never mistakes one for another.
  static std::atomic<std::uint64_t> revisions{0};
  revision_ = ++revisions;
}

Painter::Painter(DrawList& list, const FontAtlas& font, float font_scale) : list_(list) {
  set_font(font, font_scale);
  clip_.width = static_cast<std::uint32_t>(list.width());
  clip_.height = static_cast<std::uint32_t>(list.height());
}

void Painter::set_font(const FontAtlas& font, float font_scale) {
  font_ = &font;
  font_scale_ = std::isfinite(font_scale) ? std::clamp(font_scale, 0.5f, 2.0f) : 1.0f;
}

Painter::Transform Painter::push(Point origin, float scale) {
  const auto previous = transform_;
  transform_ = {map(origin), transform_.scale * scale};
  return previous;
}

void Painter::add(Primitive primitive) {
  if (clip_.width == 0 || clip_.height == 0 || (primitive.fill.a == 0 && primitive.stroke.a == 0)) return;
  for (int i = 0; i < 4; ++i)
    if (!std::isfinite(primitive.a[i]) || !std::isfinite(primitive.b[i])) return;
  auto& commands = list_.commands_;
  if (commands.empty() || commands.back().x != clip_.x || commands.back().y != clip_.y ||
      commands.back().width != clip_.width || commands.back().height != clip_.height) {
    commands.push_back(clip_);
    commands.back().first = static_cast<std::uint32_t>(list_.primitives_.size());
    commands.back().count = 0;
  }
  list_.primitives_.push_back(primitive);
  ++commands.back().count;
}

void Painter::box(Rect area, float radius, Color fill, Color border, float border_width) {
  if (area.empty()) return;
  const auto low = map({area.x, area.y}), high = map({area.right(), area.bottom()});
  const float limit = std::min(area.width, area.height) / 2;
  if (!(border_width > 0) || border.a == 0) border = {}, border_width = 0;
  add({{low.x, low.y, high.x, high.y},
       {std::clamp(radius, 0.0f, limit) * transform_.scale, border_width * transform_.scale},
       fill, border, Primitive::box});
}

void Painter::box_level(Rect area, float radius, Color fill, float level) {
  if (area.empty() || !(level > 0)) return;
  const auto low = map({area.x, area.y}), high = map({area.right(), area.bottom()});
  const float limit = std::min(area.width, area.height) / 2;
  add({{low.x, low.y, high.x, high.y},
       {std::clamp(radius, 0.0f, limit) * transform_.scale, 0, (high.y - low.y) * (1 - std::min(level, 1.0f))},
       fill, {}, Primitive::box});
}

void Painter::disc(Point center, float radius, Color fill, Color border, float border_width) {
  box({center.x - radius, center.y - radius, 2 * radius, 2 * radius}, radius, fill, border, border_width);
}

void Painter::ring(Point center, float radius, float width, Color color) {
  disc(center, radius + width / 2, {}, color, width);
}

void Painter::line(Point from, Point to, float width, Color color) {
  if (!(width > 0)) return;
  const auto a = map(from), b = map(to);
  add({{a.x, a.y, b.x, b.y}, {width / 2 * transform_.scale}, color, {}, Primitive::line});
}

void Painter::arc(Point center, float radius, float width, float from, float to, Color color, bool round_caps) {
  if (!(radius > 0 && width > 0 && to > from)) return;
  if (to - from >= 360) return ring(center, radius, width, color);
  const auto c = map(center);
  const float middle = (from + to) / 2 * radians_per_degree, half = (to - from) / 2 * radians_per_degree;
  add({{c.x, c.y, radius * transform_.scale, width / 2 * transform_.scale},
       {std::sin(middle), std::cos(middle), std::sin(half), std::cos(half)},
       color, {}, round_caps ? Primitive::arc_round : Primitive::arc_butt});
}

void Painter::triangle(Point a, Point b, Point c, Color color) {
  a = map(a), b = map(b), c = map(c);
  const float area = (b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x);
  if (area == 0) return;
  if (area < 0) std::swap(b, c);
  add({{a.x, a.y, b.x, b.y}, {c.x, c.y}, color, {}, Primitive::triangle});
}

void Painter::horizon(Point center, float radius, float offset, float normal_bearing, Color sky, Color ground) {
  const auto c = map(center);
  const auto normal = polar({}, 1, normal_bearing);
  const float limit = radius + 2;
  add({{c.x, c.y, radius * transform_.scale, std::clamp(offset, -limit, limit) * transform_.scale},
       {normal.x, normal.y}, sky, ground, Primitive::horizon});
}

void Painter::moon(Point center, float radius, float phase, Color lit, Color dark) {
  const auto c = map(center);
  add({{c.x, c.y, radius * transform_.scale, std::cos(2 * std::numbers::pi_v<float> * phase)},
       {phase <= 0.5f ? 1.0f : -1.0f}, lit, dark, Primitive::moon});
}

void Painter::radial_tick(Point center, float bearing, float outside, float inside, float width, Color color) {
  line(polar(center, outside, bearing), polar(center, inside, bearing), width, color);
}

void Painter::arrow(Point origin, float bearing, float length, Color color) {
  const auto tip = polar(origin, length, bearing);
  line(origin, tip, 3.5f, color);
  line(tip, polar(tip, 10, bearing + 150), 3, color);
  line(tip, polar(tip, 10, bearing - 150), 3, color);
}

float Painter::measure(std::string_view text, float size, bool bold) const {
  return text_width(*font_, bold ? font_->bold : font_->regular, text, size * font_scale_, language_);
}

void Painter::text(std::string_view text, Point at, float size, Color color, Align align, bool bold, float max_width) {
  const auto& face = bold ? font_->bold : font_->regular;
  size *= font_scale_;
  float width = text_width(*font_, face, text, size, language_);
  if (!(width > 0)) return;
  if (max_width > 0 && width > max_width) {
    size *= max_width / width;
    width = max_width;
  }
  if (align == Align::center) at.x -= width / 2;
  if (align == Align::right) at.x -= width;
  auto pen = map({at.x, at.y + face.cap_height * size / 2});
  pen.y = std::round(pen.y); // Keeps horizontal stems crisp.
  const float scale = size * transform_.scale / font_->em;
  detail::for_each_character(text, right_to_left(language_), [&](char32_t code) {
    const auto& glyph = face.find(code, language_);
    if (glyph.width > 0) {
      const float x = pen.x + glyph.left * scale, y = pen.y + glyph.top * scale;
      add({{x, y, x + static_cast<float>(glyph.width) * scale, y + static_cast<float>(glyph.height) * scale},
           {static_cast<float>(glyph.u), static_cast<float>(glyph.v),
            static_cast<float>(glyph.u + glyph.width), static_cast<float>(glyph.v + glyph.height)},
           color, {}, Primitive::glyph});
    }
    pen.x += glyph.advance * scale;
  });
}

Painter::Clip::Clip(Painter& painter, Rect area) : painter_(painter), previous_(painter.clip_) {
  const auto low = painter.map({area.x, area.y}), high = painter.map({area.right(), area.bottom()});
  const auto& outer = previous_;
  const auto bound = [](float edge, std::int32_t start, std::uint32_t size) {
    const auto end = static_cast<float>(start) + static_cast<float>(size);
    return static_cast<std::int32_t>(std::clamp(edge, static_cast<float>(start), end));
  };
  const auto x0 = bound(std::floor(low.x), outer.x, outer.width), x1 = bound(std::ceil(high.x), outer.x, outer.width);
  const auto y0 = bound(std::floor(low.y), outer.y, outer.height), y1 = bound(std::ceil(high.y), outer.y, outer.height);
  painter.clip_ = {x0, y0, static_cast<std::uint32_t>(std::max(0, x1 - x0)),
                   static_cast<std::uint32_t>(std::max(0, y1 - y0)), 0, 0};
}

Painter::Clip::~Clip() { painter_.clip_ = previous_; }

} // namespace uwd
