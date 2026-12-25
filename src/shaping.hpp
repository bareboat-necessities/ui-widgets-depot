#pragma once

#include "uwd/font.hpp"

#include <array>
#include <cstddef>
#include <span>
#include <string_view>

namespace uwd::detail {

// Whether the text holds right-to-left letters or invisible controls.
bool needs_shaping(std::string_view text);

// Joins Arabic letters and puts a line into the order it is drawn, from left
// to right. Returns the number of characters written. Text beyond the size of
// `line` is dropped.
std::size_t shape(std::string_view text, bool right_to_left, std::span<char32_t> line);

// Calls draw(char32_t) for each character from left to right.
template<class Draw>
void for_each_character(std::string_view text, bool right_to_left, Draw draw) {
  if (!needs_shaping(text)) {
    while (!text.empty()) draw(next_character(text));
    return;
  }
  std::array<char32_t, 256> line;
  const auto count = shape(text, right_to_left, line);
  for (std::size_t i = 0; i < count; ++i) draw(line[i]);
}

} // namespace uwd::detail
