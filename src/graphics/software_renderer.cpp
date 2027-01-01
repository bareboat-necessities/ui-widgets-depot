// Copyright (c) 2026 Mikhail Grushinskiy

#include "uwd/software_renderer.hpp"

#include <algorithm>
#include <cmath>

namespace uwd {
namespace {

struct Ink {
  float r, g, b, a;
};

Ink premultiply(Color color) {
  const float a = static_cast<float>(color.a) / 255.0f;
  return {static_cast<float>(color.r) / 255.0f * a, static_cast<float>(color.g) / 255.0f * a,
          static_cast<float>(color.b) / 255.0f * a, a};
}

Ink mix(Ink a, Ink b, float t) {
  return {std::lerp(a.r, b.r, t), std::lerp(a.g, b.g, t), std::lerp(a.b, b.b, t), std::lerp(a.a, b.a, t)};
}

float cover(float inside) { return std::clamp(inside + 0.5f, 0.0f, 1.0f); }

float edge(Point p, Point from, Point to) {
  const Point along{to.x - from.x, to.y - from.y}, offset{p.x - from.x, p.y - from.y};
  return (along.x * offset.y - along.y * offset.x) / std::hypot(along.x, along.y);
}

float sample(const FontAtlas& font, float u, float v) {
  u -= 0.5f;
  v -= 0.5f;
  const float column = std::floor(u), row = std::floor(v);
  const auto texel = [&](int x, int y) {
    x = std::clamp(x, 0, font.width - 1);
    y = std::clamp(y, 0, font.height - 1);
    return static_cast<float>(font.pixels[static_cast<std::size_t>(y * font.width + x)]) / 255.0f;
  };
  const int x = static_cast<int>(column), y = static_cast<int>(row);
  return std::lerp(std::lerp(texel(x, y), texel(x + 1, y), u - column),
                   std::lerp(texel(x, y + 1), texel(x + 1, y + 1), u - column), v - row);
}

Rect extent(const Primitive& s) {
  const auto around = [](float x0, float y0, float x1, float y1, float margin) {
    return Rect{std::min(x0, x1) - margin, std::min(y0, y1) - margin,
                std::abs(x1 - x0) + 2 * margin, std::abs(y1 - y0) + 2 * margin};
  };
  switch (s.kind) {
    case Primitive::box: return around(s.a[0], s.a[1], s.a[2], s.a[3], 1);
    case Primitive::line: return around(s.a[0], s.a[1], s.a[2], s.a[3], s.b[0] + 1);
    case Primitive::glyph: return around(s.a[0], s.a[1], s.a[2], s.a[3], 0);
    case Primitive::triangle: {
      const float x0 = std::min({s.a[0], s.a[2], s.b[0]}), x1 = std::max({s.a[0], s.a[2], s.b[0]});
      const float y0 = std::min({s.a[1], s.a[3], s.b[1]}), y1 = std::max({s.a[1], s.a[3], s.b[1]});
      return around(x0, y0, x1, y1, 1);
    }
    case Primitive::arc_round:
    case Primitive::arc_butt: return around(s.a[0], s.a[1], s.a[0], s.a[1], s.a[2] + s.a[3] + 1);
    default: return around(s.a[0], s.a[1], s.a[0], s.a[1], s.a[2] + 1);
  }
}

// The premultiplied color at one pixel centre, as in shaders/widget.frag.
Ink shade(const Primitive& s, const FontAtlas& font, Ink fill, Ink stroke, Point p) {
  float coverage = 0;
  Ink color = fill;
  switch (s.kind) {
    case Primitive::box: {
      const float half_x = (s.a[2] - s.a[0]) / 2, half_y = (s.a[3] - s.a[1]) / 2;
      const float x = std::abs(p.x - (s.a[0] + s.a[2]) / 2) - half_x + s.b[0];
      const float y = std::abs(p.y - (s.a[1] + s.a[3]) / 2) - half_y + s.b[0];
      const float inside = s.b[0] - std::min(std::max(x, y), 0.0f) - std::hypot(std::max(x, 0.0f), std::max(y, 0.0f));
      coverage = std::min(cover(inside), cover(p.y - s.a[1] - s.b[2]));
      if (s.b[1] > 0) color = mix(stroke, fill, cover(inside - s.b[1]));
      break;
    }
    case Primitive::line: {
      const Point along{s.a[2] - s.a[0], s.a[3] - s.a[1]};
      const float size = std::hypot(along.x, along.y);
      const Point unit = size > 0.0001f ? Point{along.x / size, along.y / size} : Point{1, 0};
      const Point offset{p.x - (s.a[0] + s.a[2]) / 2, p.y - (s.a[1] + s.a[3]) / 2};
      const float x = std::max(std::abs(offset.x * unit.x + offset.y * unit.y) - size / 2, 0.0f);
      coverage = std::min(cover(s.b[0] - std::hypot(x, offset.y * unit.x - offset.x * unit.y)), 2 * s.b[0]);
      break;
    }
    case Primitive::arc_round:
    case Primitive::arc_butt: {
      const float dx = p.x - s.a[0], dy = p.y - s.a[1];
      const float x = std::abs(dx * s.b[1] + dy * s.b[0]), y = dx * s.b[0] - dy * s.b[1];
      const float end_x = s.b[2], end_y = s.b[3];
      const float radial = std::abs(std::hypot(x, y) - s.a[2]);
      if (s.kind == Primitive::arc_round) {
        const bool beyond = end_y * x > end_x * y;
        coverage = cover(s.a[3] - (beyond ? std::hypot(x - end_x * s.a[2], y - end_y * s.a[2]) : radial));
      } else {
        const float cut = end_y < 0 && y > 0 ? 1.0f : end_x * y - end_y * x;
        coverage = cover(s.a[3] - radial) * cover(cut);
      }
      coverage = std::min(coverage, 2 * s.a[3]);
      break;
    }
    case Primitive::glyph: {
      if (p.x < s.a[0] || p.y < s.a[1] || p.x >= s.a[2] || p.y >= s.a[3]) return {};
      const float scale = (s.b[2] - s.b[0]) / (s.a[2] - s.a[0]);
      const float field = sample(font, s.b[0] + (p.x - s.a[0]) * scale, s.b[1] + (p.y - s.a[1]) * scale);
      coverage = cover((field - 0.5f) * 2 * font.spread / scale);
      break;
    }
    case Primitive::triangle: {
      const Point a{s.a[0], s.a[1]}, b{s.a[2], s.a[3]}, c{s.b[0], s.b[1]};
      coverage = cover(std::min({edge(p, a, b), edge(p, b, c), edge(p, c, a)}));
      break;
    }
    default: {
      const float x = p.x - s.a[0], y = p.y - s.a[1], radius = s.a[2];
      coverage = cover(radius - std::hypot(x, y));
      float side;
      if (s.kind == Primitive::horizon) {
        side = cover(x * s.b[0] + y * s.b[1] - s.a[3]);
      } else {
        const float chord = std::sqrt(std::max(radius * radius - y * y, 0.0001f));
        const float slope = s.a[3] * y / chord;
        side = 1 - cover((x * s.b[0] - s.a[3] * chord) / std::sqrt(1 + slope * slope));
      }
      color = mix(fill, stroke, side);
    }
  }
  return {color.r * coverage, color.g * coverage, color.b * coverage, color.a * coverage};
}

} // namespace

void render_software(const DrawList& list, const FontAtlas& font, const PixelBuffer& target) {
  const auto bound = [](float value, int low, int high) {
    return static_cast<int>(std::clamp(value, static_cast<float>(low), static_cast<float>(std::max(low, high))));
  };
  for (const auto& command : list.commands()) {
    const int left = std::max(0, command.x), top = std::max(0, command.y);
    const int right = std::min(target.width, command.x + static_cast<int>(command.width));
    const int bottom = std::min(target.height, command.y + static_cast<int>(command.height));
    for (auto i = command.first; i < command.first + command.count; ++i) {
      const auto& shape = list.primitives()[i];
      const auto area = extent(shape);
      const int x0 = bound(std::floor(area.x), left, right), x1 = bound(std::ceil(area.right()), left, right);
      const int y0 = bound(std::floor(area.y), top, bottom), y1 = bound(std::ceil(area.bottom()), top, bottom);
      const auto fill = premultiply(shape.fill), stroke = premultiply(shape.stroke);
      for (int y = y0; y < y1; ++y) {
        auto* pixel = target.pixels + static_cast<std::size_t>(y) * target.stride + static_cast<std::size_t>(x0) * 4;
        for (int x = x0; x < x1; ++x, pixel += 4) {
          const auto ink = shade(shape, font, fill, stroke,
                                 {static_cast<float>(x) + 0.5f, static_cast<float>(y) + 0.5f});
          if (ink.a <= 0) continue;
          const float source[]{ink.r, ink.g, ink.b, ink.a};
          for (int channel = 0; channel < 4; ++channel) {
            const float value = source[channel] * 255.0f + static_cast<float>(pixel[channel]) * (1 - ink.a);
            pixel[channel] = static_cast<std::uint8_t>(std::min(value + 0.5f, 255.0f));
          }
        }
      }
    }
  }
}

} // namespace uwd
