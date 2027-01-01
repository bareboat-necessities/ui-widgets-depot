// Copyright (c) 2026 Mikhail Grushinskiy

// The parts of the Unicode bidirectional algorithm (UAX #9) and of Arabic
// joining that a line on an instrument needs. It has no embeddings or isolates.

#include "text/shaping.hpp"

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <iterator>

namespace uwd::detail {
namespace {

// Presentation forms follow each other: isolated, final, initial, medial.
struct Letter {
  char16_t code, isolated;
  std::uint8_t forms; // 4 when it also joins the next letter, 2 when only the previous one, else 1.
};
constexpr Letter letters[]{
    {0x621, 0xfe80, 1}, {0x622, 0xfe81, 2}, {0x623, 0xfe83, 2}, {0x624, 0xfe85, 2}, {0x625, 0xfe87, 2}, {0x626, 0xfe89, 4},
    {0x627, 0xfe8d, 2}, {0x628, 0xfe8f, 4}, {0x629, 0xfe93, 2}, {0x62a, 0xfe95, 4}, {0x62b, 0xfe99, 4}, {0x62c, 0xfe9d, 4},
    {0x62d, 0xfea1, 4}, {0x62e, 0xfea5, 4}, {0x62f, 0xfea9, 2}, {0x630, 0xfeab, 2}, {0x631, 0xfead, 2}, {0x632, 0xfeaf, 2},
    {0x633, 0xfeb1, 4}, {0x634, 0xfeb5, 4}, {0x635, 0xfeb9, 4}, {0x636, 0xfebd, 4}, {0x637, 0xfec1, 4}, {0x638, 0xfec5, 4},
    {0x639, 0xfec9, 4}, {0x63a, 0xfecd, 4}, {0x641, 0xfed1, 4}, {0x642, 0xfed5, 4}, {0x643, 0xfed9, 4}, {0x644, 0xfedd, 4},
    {0x645, 0xfee1, 4}, {0x646, 0xfee5, 4}, {0x647, 0xfee9, 4}, {0x648, 0xfeed, 2}, {0x649, 0xfeef, 2}, {0x64a, 0xfef1, 4},
    {0x67e, 0xfb56, 4}, {0x686, 0xfb7a, 4}, {0x698, 0xfb8a, 2}, {0x6a9, 0xfb8e, 4}, {0x6af, 0xfb92, 4}, {0x6cc, 0xfbfc, 4}};
static_assert(std::ranges::is_sorted(letters, {}, &Letter::code));

constexpr char32_t tatweel = 0x640, joiner = 0x200d;

const Letter* find_letter(char32_t code) {
  const auto at = std::ranges::lower_bound(letters, code, {}, [](const Letter& letter) { return char32_t{letter.code}; });
  return at != std::end(letters) && at->code == code ? at : nullptr;
}

// Vowel marks are left out. Instruments and most other signs do without them.
bool mark(char32_t code) { return (code >= 0x610 && code <= 0x61a) || (code >= 0x64b && code <= 0x65f) || code == 0x670; }

bool control(char32_t code) {
  return (code >= 0x200b && code <= 0x200f) || (code >= 0x202a && code <= 0x202e) || (code >= 0x2060 && code <= 0x2069) ||
         code == 0x61c || code == 0xfeff;
}

bool digit(char32_t code) {
  return (code >= U'0' && code <= U'9') || (code >= 0x660 && code <= 0x669) || (code >= 0x6f0 && code <= 0x6f9);
}

bool right_to_left_script(char32_t code) {
  return ((code >= 0x590 && code <= 0x8ff) || (code >= 0xfb1d && code <= 0xfdff) || (code >= 0xfe70 && code <= 0xfefe)) &&
         !digit(code);
}

enum class Class : std::uint8_t { left, right, number, sign, separator, terminator, field, neutral };

Class classify(char32_t code) {
  if (digit(code) || code == U'¹' || code == U'²' || code == U'³') return Class::number;
  switch (code) {
    case U'+': case U'-': case U'−': case U'±': return Class::sign;
    case U'.': case U',': case U':': case U'/': case U'\u00a0': case U'،': case U'\u066b': case U'\u066c': return Class::separator;
    case U'%': case U'°': case U'#': case U'$': case U'€': case U'£': case U'٪': return Class::terminator;
    case U'·': case U'|': return Class::field; // Between the readings of one line.
    case U'ª': case U'º': case U'µ': return Class::left;
    default: break;
  }
  if (right_to_left_script(code) || code == 0x200f) return Class::right;
  if (code == 0x200e) return Class::left;
  const bool letter = (code >= U'A' && code <= U'Z') || (code >= U'a' && code <= U'z') || code >= 0xc0;
  const bool symbol = code == U'×' || code == U'÷' || (code >= 0x2000 && code < 0x2c00) || (code >= 0x3000 && code < 0x3021) ||
                      (code >= 0xff01 && code < 0xff21);
  return letter && !symbol ? Class::left : Class::neutral;
}

char32_t mirrored(char32_t code) {
  static constexpr std::u32string_view pairs = U"()[]{}<>«»≤≥‹›";
  const auto at = pairs.find(code);
  return at == std::u32string_view::npos ? code : pairs[at ^ 1];
}

std::size_t join(std::span<char32_t> line, std::span<Origin> origins) {
  const auto joins_next = [](char32_t code) {
    const auto* letter = find_letter(code);
    return code == tatweel || code == joiner || (letter && letter->forms == 4);
  };
  const auto joins_previous = [](char32_t code) {
    const auto* letter = find_letter(code);
    return code == tatweel || code == joiner || (letter && letter->forms > 1);
  };
  char32_t previous = 0; // As it was before joining.
  std::size_t count = 0;
  for (std::size_t i = 0; i < line.size(); ++i) {
    if (!origins.empty()) origins[count] = origins[i];
    const char32_t code = line[i];
    char32_t shown = code;
    if (const auto* letter = find_letter(code)) {
      const bool before = letter->forms > 1 && joins_next(previous);
      const char32_t next = i + 1 < line.size() ? line[i + 1] : 0;
      const char32_t ligature = code != 0x644 ? U'\0' : next == 0x622 ? U'\ufef5' : next == 0x623 ? U'\ufef7'
                              : next == 0x625 ? U'\ufef9' : next == 0x627 ? U'\ufefb' : U'\0';
      if (ligature != 0) { // Lam and alef always merge.
        line[count++] = ligature + (before ? 1u : 0u);
        previous = next;
        ++i;
        continue;
      }
      const bool after = letter->forms == 4 && joins_previous(next);
      shown = letter->isolated + (after ? 2u : 0u) + (before ? 1u : 0u);
    }
    previous = code;
    line[count++] = shown;
  }
  return count;
}

} // namespace

bool needs_shaping(std::string_view text) {
  while (!text.empty()) {
    const auto code = next_character(text);
    if (code >= 0x590 && (right_to_left_script(code) || control(code))) return true;
  }
  return false;
}

std::size_t shape(std::string_view text, bool right_to_left, std::span<char32_t> line, std::span<Origin> origins) {
  std::size_t count = 0;
  const auto size = text.size();
  while (!text.empty() && count < line.size()) {
    const auto offset = static_cast<std::uint32_t>(size - text.size());
    const auto code = next_character(text);
    if (mark(code)) continue;
    if (!origins.empty()) origins[count].offset = offset;
    line[count++] = code;
  }
  count = join(line.first(count), origins);

  LineBuffer<Class> class_buffer(count);
  const auto classes = class_buffer.span();
  std::ranges::transform(line.first(count), classes.begin(), classify);
  const auto assign = [&](std::size_t begin, std::size_t end, Class kind) {
    std::fill(classes.begin() + static_cast<std::ptrdiff_t>(begin), classes.begin() + static_cast<std::ptrdiff_t>(end), kind);
  };
  const auto runs = [&](Class kind, auto visit) {
    for (std::size_t i = 0; i < count;) {
      if (classes[i] != kind) {
        ++i;
        continue;
      }
      const auto begin = i;
      while (i < count && classes[i] == kind) ++i;
      visit(begin, i);
    }
  };
  const auto at = [&](std::size_t i) { return i < count ? classes[i] : Class::neutral; };
  const auto before = [&](std::size_t i) { return i > 0 ? classes[i - 1] : Class::neutral; };
  // A sign belongs to the number after it, unlike in UAX #9, which would put the minus on the wrong side.
  for (std::size_t i = 0; i < count; ++i) {
    const bool single = classes[i] == Class::separator && before(i) == Class::number;
    if ((classes[i] == Class::sign || single) && at(i + 1) == Class::number) classes[i] = Class::number;
  }
  runs(Class::terminator, [&](std::size_t begin, std::size_t end) {
    if (before(begin) == Class::number || at(end) == Class::number) assign(begin, end, Class::number);
  });
  const Class base = right_to_left ? Class::right : Class::left;
  // A number reads like the letters before it, or like a unit after it, so that "21.4 °C" stays together.
  for (std::size_t i = 0; i < count; ++i) {
    if (classes[i] == Class::sign || classes[i] == Class::separator || classes[i] == Class::terminator) classes[i] = Class::neutral;
  }
  Class strong = base;
  for (std::size_t i = 0; i < count; ++i) {
    if (classes[i] == Class::field) strong = base;
    if (classes[i] == Class::left || classes[i] == Class::right) strong = classes[i];
    if (classes[i] == Class::number && strong == Class::left) classes[i] = Class::left;
  }
  strong = base;
  for (std::size_t i = count; i-- > 0;) {
    if (classes[i] == Class::field) strong = base;
    if (classes[i] == Class::left || classes[i] == Class::right) strong = classes[i];
    if (classes[i] == Class::number && strong == Class::left) classes[i] = Class::left;
  }
  // Neutral characters follow equal neighbours, or else the line.
  runs(Class::neutral, [&](std::size_t begin, std::size_t end) {
    const auto side = [&](Class kind) { return kind == Class::number ? Class::right : kind; };
    const auto left = begin > 0 ? side(classes[begin - 1]) : base, right = end < count ? side(classes[end]) : base;
    assign(begin, end, left == right && left != Class::field ? left : base);
  });
  std::ranges::replace(classes, Class::field, base);

  // Levels, with even ones from left to right. Each pass reverses the runs of a level or above.
  LineBuffer<std::uint8_t> level_buffer(count);
  const auto levels = level_buffer.span();
  for (std::size_t i = 0; i < count; ++i) {
    const int level = classes[i] == Class::right ? 1 : classes[i] == Class::number || right_to_left ? 2 : 0;
    levels[i] = static_cast<std::uint8_t>(level);
    if (levels[i] % 2 != 0) line[i] = mirrored(line[i]);
    if (!origins.empty()) origins[i].right_to_left = levels[i] % 2 != 0;
  }
  for (std::uint8_t level = 2; level > 0; --level)
    for (std::size_t i = 0; i < count;) {
      const auto begin = i;
      while (i < count && levels[i] >= level) ++i;
      std::reverse(line.begin() + static_cast<std::ptrdiff_t>(begin), line.begin() + static_cast<std::ptrdiff_t>(i));
      if (!origins.empty()) std::reverse(origins.begin() + static_cast<std::ptrdiff_t>(begin), origins.begin() + static_cast<std::ptrdiff_t>(i));
      if (i == begin) ++i;
    }
  std::size_t shown = 0;
  for (std::size_t i = 0; i < count; ++i) {
    if (control(line[i])) continue;
    if (!origins.empty()) origins[shown] = origins[i];
    line[shown++] = line[i];
  }
  return shown;
}

} // namespace uwd::detail
