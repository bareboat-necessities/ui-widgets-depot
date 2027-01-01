// Copyright (c) 2026 Mikhail Grushinskiy

#pragma once

#include "uwd/draw_list.hpp"
#include "uwd/font.hpp"

#include <cstddef>
#include <cstdint>

namespace uwd {

// Premultiplied RGBA with 8 bits per channel, in that byte order.
struct PixelBuffer {
  std::uint8_t* pixels;
  int width, height;
  std::size_t stride; // Bytes per row.
};

// Draws over the existing pixels without a GPU. It matches the Vulkan
// renderer and serves tests, snapshots and plain framebuffers.
void render_software(const DrawList& list, const FontAtlas& font, const PixelBuffer& target);

} // namespace uwd
