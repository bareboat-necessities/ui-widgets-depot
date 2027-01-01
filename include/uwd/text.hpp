// Copyright (c) 2026 Mikhail Grushinskiy

#pragma once

#include <cstddef>
#include <cstdint>
#include <string_view>

namespace uwd {

// UTF-8 text in a fixed buffer. Formatting a readout never allocates.
class Text {
public:
  static constexpr std::size_t capacity = 255;

  Text() = default;
  Text(std::string_view text) { add(text); }
  Text(const char* text) { add(std::string_view(text)); }

  // Text beyond the capacity is dropped at a character boundary.
  Text& add(std::string_view text);
  // Fixed notation, or scientific from a million. "—" for a non-finite value.
  Text& add_number(double value, int decimals = 0);
  // Zero-padded, for headings and clocks.
  Text& add_padded(int value, int digits);

  std::string_view view() const { return {data_, size_}; }
  operator std::string_view() const { return view(); }
  bool empty() const { return size_ == 0; }
  void clear() { size_ = 0; }

private:
  char data_[capacity];
  std::uint8_t size_ = 0;
};

inline Text number(double value, int decimals = 0) { return Text().add_number(value, decimals); }

} // namespace uwd
