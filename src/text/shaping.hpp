// Copyright (c) 2026 Mikhail Grushinskiy

#pragma once

#include "uwd/font.hpp"

#include <array>
#include <cstddef>
#include <cstdint>
#include <span>
#include <string_view>
#include <vector>

namespace uwd::detail {

// Whether the text holds right-to-left letters or invisible controls.
bool needs_shaping(std::string_view text);

// Room for one item per character. Only text longer than any readout allocates.
template<class T>
class LineBuffer {
public:
  explicit LineBuffer(std::size_t size) : size_(size) {
    if (size > fixed_.size()) large_.resize(size);
  }
  std::span<T> span() { return {large_.empty() ? fixed_.data() : large_.data(), size_}; }

private:
  std::array<T, 256> fixed_;
  std::vector<T> large_;
  std::size_t size_;
};

// Where a drawn character comes from.
struct Origin {
  std::uint32_t offset = 0; // In the text, in bytes.
  bool right_to_left = false;
};

// Joins Arabic letters and puts a line into the order it is drawn, from left
// to right. Returns the number of characters written, which is at most the size
// of the text in bytes. `line` needs room for that many, and so do the
// `origins`, which are optional.
std::size_t shape(std::string_view text, bool right_to_left, std::span<char32_t> line, std::span<Origin> origins = {});

// Calls draw(char32_t) for each character from left to right.
template<class Draw>
void for_each_character(std::string_view text, bool right_to_left, Draw draw) {
  if (!needs_shaping(text)) {
    while (!text.empty()) draw(next_character(text));
    return;
  }
  LineBuffer<char32_t> buffer(text.size());
  const auto line = buffer.span();
  const auto count = shape(text, right_to_left, line);
  for (std::size_t i = 0; i < count; ++i) draw(line[i]);
}

} // namespace uwd::detail
