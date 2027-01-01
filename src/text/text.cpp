// Copyright (c) 2026 Mikhail Grushinskiy

#include "uwd/text.hpp"

#include "text/shaping.hpp"
#include "uwd/font.hpp"
#include "uwd/painter.hpp"

#include <algorithm>
#include <bit>
#include <charconv>
#include <cmath>
#include <cstdlib>
#include <cstring>
#include <system_error>

namespace uwd {
namespace {

static_assert(std::endian::native == std::endian::little, "The atlas is stored in little-endian words");
#include "font_data.inc"

constexpr int cell = 64;
constexpr int columns = atlas_width / cell;
constexpr int rows = (static_cast<int>(Icon::count) - 1 + columns - 1) / columns;
constexpr int full_height = atlas_height + rows * cell;
static_assert(atlas_width == 1024 && atlas_spread == 3);
static_assert(sizeof(atlas_words) == atlas_width * full_height);

} // namespace

const FontAtlas& default_font() {
  static const FontAtlas font{reinterpret_cast<const std::uint8_t*>(atlas_words), atlas_width, full_height,
                              atlas_em, atlas_spread,
                              {regular_glyphs, regular_cap_height, regular_japanese},
                              {bold_glyphs, bold_cap_height, bold_japanese}};
  return font;
}

void Painter::icon(Icon symbol, Rect area, Color color) {
  if (symbol <= Icon::none || symbol >= Icon::count || area.empty() || font_->pixels != default_font().pixels) return;
  const int index = static_cast<int>(symbol) - 1;
  const float u = static_cast<float>((index % columns) * cell);
  const float v = static_cast<float>(atlas_height + (index / columns) * cell);
  // The 56-texel SVG viewport has four texels of filtering space on each side.
  const auto fit = fit_box(area, 56, 56);
  const auto start = map({fit.origin.x - 4 * fit.scale, fit.origin.y - 4 * fit.scale});
  const float side = cell * fit.scale * transform_.scale;
  if (!(side > 0)) return;
  add({{start.x, start.y, start.x + side, start.y + side}, {u, v, u + cell, v + cell},
       color, {}, Primitive::glyph});
}

const Glyph& FontFace::find(char32_t code, Language language) const {
  const auto search = [code](std::span<const Glyph> glyphs) {
    const auto at = std::ranges::lower_bound(glyphs, code, {}, &Glyph::code);
    return at != glyphs.end() && at->code == code ? &*at : nullptr;
  };
  // Most text is ASCII, and an atlas usually starts with all of it.
  if (code >= U' ' && code - U' ' < glyphs.size() && glyphs[code - U' '].code == code) return glyphs[code - U' '];
  if (language == Language::ja && code >= 0x2e80)
    if (const auto* glyph = search(japanese)) return *glyph;
  if (const auto* glyph = search(glyphs)) return *glyph;
  if (code == U'\u00a0') return find(U' ');
  static constexpr Glyph missing{};
  return code == U'?' ? missing : find(U'?');
}

char32_t next_character(std::string_view& text) {
  const auto lead = static_cast<unsigned char>(text.front());
  text.remove_prefix(1);
  if (lead < 0x80) return lead;
  const int more = lead >= 0xf0 && lead < 0xf5 ? 3 : lead >= 0xe0 && lead < 0xf0 ? 2 : lead >= 0xc2 && lead < 0xe0 ? 1 : 0;
  if (more == 0) return U'\ufffd';
  char32_t code = lead & (0x3f >> more);
  for (int i = 0; i < more; ++i) {
    if (text.empty() || (static_cast<unsigned char>(text.front()) & 0xc0) != 0x80) return U'\ufffd';
    code = code << 6 | (static_cast<unsigned char>(text.front()) & 0x3f);
    text.remove_prefix(1);
  }
  const bool overlong = (more == 2 && code < 0x800) || (more == 3 && code < 0x10000);
  return overlong || code > 0x10ffff || (code >= 0xd800 && code < 0xe000) ? U'\ufffd' : code;
}

float text_width(const FontAtlas& font, const FontFace& face, std::string_view text, float size,
                 Language language) {
  float width = 0;
  detail::for_each_character(text, right_to_left(language), [&](char32_t code) { width += face.find(code, language).advance; });
  return width * size / font.em;
}

Text& Text::add(std::string_view text) {
  auto count = std::min(text.size(), capacity - size_);
  if (count < text.size())
    while (count > 0 && (static_cast<unsigned char>(text[count]) & 0xc0) == 0x80) --count;
  if (count == 0) return *this; // An empty view may hold a null pointer.
  std::memcpy(data_ + size_, text.data(), count);
  size_ = static_cast<std::uint8_t>(size_ + count);
  return *this;
}

Text& Text::add_number(double value, int decimals) {
  if (!std::isfinite(value)) return add("—");
  decimals = std::clamp(decimals, 0, 6);
  const bool negative = value < 0;
  value = std::abs(value);
  const bool scientific = value >= 1e6;
  char digits[32];
  const auto end = std::to_chars(digits, digits + sizeof(digits), value,
                                 scientific ? std::chars_format::scientific : std::chars_format::fixed,
                                 scientific ? 2 : decimals);
  const std::string_view magnitude(digits, static_cast<std::size_t>(end.ptr - digits));
  if (negative && magnitude.find_first_not_of("0.") != std::string_view::npos) add("−"); // Never for a rounded zero.
  return add(magnitude);
}

Text& Text::add_padded(int value, int digits) {
  char text[12];
  const auto end = std::to_chars(text, text + sizeof(text), value < 0 ? 0u - static_cast<unsigned>(value) : static_cast<unsigned>(value));
  const auto length = static_cast<int>(end.ptr - text);
  if (value < 0) add("−");
  for (int i = length; i < digits; ++i) add("0");
  return add({text, static_cast<std::size_t>(length)});
}

} // namespace uwd
