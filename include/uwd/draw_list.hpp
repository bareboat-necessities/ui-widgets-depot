// Copyright (c) 2026 Mikhail Grushinskiy

#pragma once

#include "uwd/geometry.hpp"

#include <cstdint>
#include <vector>

namespace uwd {

// A shape drawn from its signed distance, as one GPU instance. Lengths are
// framebuffer pixels. Keep in step with shaders/widget.vert and widget.frag.
struct Primitive {
  enum Kind : std::uint32_t {
    box,       // a: x0 y0 x1 y1. b: corner radius, border width, length cut from the top. stroke: border.
    line,      // a: x0 y0 x1 y1. b: half width. Round caps.
    arc_round, // a: centre, radius, half width. b: middle bearing sin cos, half sweep sin cos.
    arc_butt,
    glyph,     // a: x0 y0 x1 y1. b: u0 v0 u1 v1 in atlas texels.
    triangle,  // a: x0 y0 x1 y1. b: x2 y2. Clockwise on screen.
    horizon,   // a: centre, radius, offset. b: unit normal. stroke: beyond offset along the normal.
    moon,      // a: centre, radius, cosine of the phase angle. b: +1 when lit from the right, else -1.
               // fill: lit side. stroke: dark side.
  };
  float a[4];
  float b[4];
  Color fill;
  Color stroke;
  std::uint32_t kind;
};
static_assert(sizeof(Primitive) == 44);

// Consecutive primitives with one scissor rectangle.
struct DrawCommand {
  std::int32_t x, y;
  std::uint32_t width, height;
  std::uint32_t first, count;
};

// One recorded frame. Its storage is reused by the next one.
class DrawList {
public:
  void begin(int width, int height);

  const std::vector<Primitive>& primitives() const { return primitives_; }
  const std::vector<DrawCommand>& commands() const { return commands_; }
  int width() const { return width_; }
  int height() const { return height_; }
  // Unique to each recorded frame. Renderers skip uploads they already have.
  std::uint64_t revision() const { return revision_; }

private:
  friend class Painter;
  std::vector<Primitive> primitives_;
  std::vector<DrawCommand> commands_;
  int width_ = 0, height_ = 0;
  std::uint64_t revision_ = 0;
};

} // namespace uwd
