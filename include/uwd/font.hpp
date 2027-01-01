// Copyright (c) 2026 Mikhail Grushinskiy

#pragma once

#include "uwd/language.hpp"

#include <cstdint>
#include <span>
#include <string_view>

namespace uwd {

// Position and size are in atlas texels, with offsets from the pen on the baseline.
struct Glyph {
  char32_t code;
  std::uint16_t u, v;
  std::uint8_t width, height;
  float left, top, advance;
};

struct FontFace {
  std::span<const Glyph> glyphs; // Sorted by code.
  float cap_height;              // In ems.
  // Shapes for Japanese text that differ from the Chinese ones above. Sorted by code.
  std::span<const Glyph> japanese = {};
  // The replacement for an unknown character is '?'.
  const Glyph& find(char32_t code, Language language = Language::en) const;
};

// One distance field for every size. 0.5 is the outline and the full range
// covers 2 * spread texels.
struct FontAtlas {
  const std::uint8_t* pixels;
  int width, height;
  float em, spread;
  FontFace regular, bold;
};

// Montserrat Medium and Bold, with Noto Sans for the scripts it lacks, stored
// in read-only program memory. It covers the alphabets of every Language. Of
// the Chinese, Japanese and Korean characters it has only those of the
// instruments' own texts, and kana. tools/bake_font.py can add more.
const FontAtlas& default_font();

// Decodes one character and advances. Malformed input yields U+FFFD.
char32_t next_character(std::string_view& text);

float text_width(const FontAtlas& font, const FontFace& face, std::string_view text, float size,
                 Language language = Language::en);

} // namespace uwd
