// Copyright (c) 2026 Mikhail Grushinskiy

#include "uwd/controls/text_input.hpp"

#include "controls/style.hpp"
#include "text/shaping.hpp"
#include "uwd/ui.hpp"

#include <algorithm>
#include <charconv>
#include <chrono>
#include <cmath>

namespace uwd {
namespace {

constexpr auto blink_interval = std::chrono::milliseconds(530);
constexpr std::string_view minus = "−";
constexpr float button_width = 48, unit_width = 36;
constexpr float dot_width = 14; // For each character of a password.

bool continues(char byte) { return (static_cast<unsigned char>(byte) & 0xc0) == 0x80; }

std::size_t count_characters(std::string_view text) {
  return static_cast<std::size_t>(std::ranges::count_if(text, [](char byte) { return !continues(byte); }));
}

} // namespace

// Editing

std::optional<TextRequest> LineInput::text_request() const {
  if (!enabled()) return std::nullopt;
  const auto [begin, end] = selection();
  const auto selected = kind_ == InputKind::password ? std::string_view{} : std::string_view(text_).substr(begin, end - begin);
  return TextRequest{kind_, selected};
}

std::pair<std::size_t, std::size_t> LineInput::selection() const { return {std::min(caret_, anchor_), std::max(caret_, anchor_)}; }

Rect LineInput::text_area() const {
  return {bounds().x + detail::side_padding, bounds().y, std::max(0.0f, bounds().width - 2 * detail::side_padding), bounds().height};
}

void LineInput::set_content(std::string_view text) {
  if (text == text_) return;
  text_ = text;
  caret_ = anchor_ = text_.size();
  scroll_ = 0;
  invalidate();
}

void LineInput::select_all() {
  anchor_ = 0;
  caret_ = text_.size();
  invalidate();
}

std::size_t LineInput::before(std::size_t offset) const {
  if (offset > 0) --offset;
  while (offset > 0 && continues(text_[offset])) --offset;
  return offset;
}

std::size_t LineInput::after(std::size_t offset) const {
  if (offset < text_.size()) ++offset;
  while (offset < text_.size() && continues(text_[offset])) ++offset;
  return offset;
}

void LineInput::move_caret(std::size_t offset, bool extend) {
  caret_ = offset;
  if (!extend) anchor_ = offset;
  blink_from_ = {};
  invalidate();
}

bool LineInput::replace_selection(std::string_view text) {
  std::string added;
  for (auto rest = text; !rest.empty();) { // Leaves out line breaks and other controls, and broken UTF-8.
    const auto whole = rest;
    const auto code = next_character(rest);
    if (code >= 0x20 && code != 0x7f && code != U'\ufffd') added += whole.substr(0, whole.size() - rest.size());
  }
  const auto [begin, end] = selection();
  if (added.empty() && (begin == end || !text.empty())) return false; // Only a deletion passes no text.
  auto next = text_;
  next.replace(begin, end - begin, added);
  if (!added.empty() && !allows(next)) return false;
  text_ = std::move(next);
  move_caret(begin + added.size(), false);
  return true;
}

bool LineInput::key(const Gesture& gesture) {
  const bool selecting = caret_ != anchor_;
  const auto [begin, end] = selection();
  switch (gesture.key) {
    case Key::left:
    case Key::right: {
      // The arrows follow the screen, where Arabic text runs to the left. The text may have changed since the last frame.
      std::vector<Cell> line;
      find_cells(line, ui() ? ui()->language() : Language::en, [](char32_t) { return 1.0f; });
      if (selecting && !gesture.shift)
        return move_caret((gesture.key == Key::left) != (caret_x(line, begin) > caret_x(line, end)) ? begin : end, false), true;
      // The character at the caret. One that is joined to another has no cell of its own.
      const Cell* cell = nullptr;
      for (const auto& other : line)
        if (other.offset <= std::min(caret_, before(text_.size())) && (!cell || other.offset > cell->offset)) cell = &other;
      const bool reversed = cell && cell->right_to_left;
      move_caret((gesture.key == Key::left) != reversed ? before(caret_) : after(caret_), gesture.shift);
      return true;
    }
    case Key::home: return move_caret(0, gesture.shift), true;
    case Key::end: return move_caret(text_.size(), gesture.shift), true;
    case Key::select_all: return select_all(), true;
    case Key::backspace:
    case Key::erase:
      if (!selecting) anchor_ = gesture.key == Key::backspace ? before(caret_) : after(caret_);
      if (replace_selection({})) edited();
      return true;
    case Key::enter: return submitted(true);
    case Key::space:
    case Key::plus:
    case Key::minus: return true; // They also arrive as text.
    default: return false;
  }
}

bool LineInput::on_gesture(const Gesture& gesture) {
  using Kind = Gesture::Kind;
  if (!enabled()) return Control::on_gesture(gesture);
  switch (gesture.kind) {
    case Kind::text:
      if (replace_selection(gesture.text)) edited();
      return true;
    case Kind::key: return key(gesture);
    case Kind::release:
      if (pressed() && accepts(gesture.position) && text_area().contains(gesture.position))
        move_caret(offset_at(gesture.position.x), false);
      break;
    case Kind::long_press:
      if (on_long_press) break;
      select_all();
      if (auto* root = ui()) root->focus(this);
      return true;
    case Kind::drag_begin:
      // Otherwise the drag scrolls or turns the page.
      if (!has_focus() || !text_area().contains(gesture.start) || std::abs(gesture.delta.x) <= std::abs(gesture.delta.y)) return false;
      Control::on_gesture({.kind = Kind::cancel});
      move_caret(offset_at(gesture.start.x), false);
      [[fallthrough]];
    case Kind::drag: return move_caret(offset_at(gesture.position.x), true), true;
    case Kind::drag_end: return true;
    case Kind::blur:
      anchor_ = caret_;
      Control::on_gesture(gesture);
      submitted(false);
      return true;
    default: break;
  }
  return Control::on_gesture(gesture);
}

// Drawing

template<class Advance>
void LineInput::find_cells(std::vector<Cell>& cells, Language language, Advance advance_of) const {
  cells.clear();
  const std::string_view text = text_;
  float x = 0;
  const auto add = [&](detail::Origin origin, float advance) {
    cells.push_back({origin.offset, origin.right_to_left, x, x + advance});
    x += advance;
  };
  if (kind_ != InputKind::password && detail::needs_shaping(text)) {
    detail::LineBuffer<char32_t> line(text.size());
    detail::LineBuffer<detail::Origin> origins(text.size());
    const auto count = detail::shape(text, right_to_left(language), line.span(), origins.span());
    for (std::size_t i = 0; i < count; ++i) add(origins.span()[i], advance_of(line.span()[i]));
  } else {
    for (auto rest = text; !rest.empty();) {
      const auto offset = static_cast<std::uint32_t>(text.size() - rest.size());
      const auto code = next_character(rest);
      add({offset, false}, advance_of(code));
    }
  }
}

void LineInput::lay_out(const Frame& frame) {
  const auto& face = frame.theme.font->regular;
  const bool secret = kind_ == InputKind::password;
  find_cells(cells_, frame.language(), [&](char32_t code) { return secret ? dot_width : face.find(code, frame.language()).advance; });
  const float width = cells_.empty() ? 0 : cells_.back().right;
  if (secret || !(width > 0)) return;
  const float scale = frame.paint.measure(text_, detail::text_size) / width; // From atlas texels, with the theme's font scale.
  for (auto& cell : cells_) cell.left *= scale, cell.right *= scale;
}

// Before the character at this offset, or else after the one that precedes it.
float LineInput::caret_x(const std::vector<Cell>& cells, std::size_t offset) {
  const Cell* previous = nullptr;
  for (const auto& cell : cells) {
    if (cell.offset == offset) return cell.right_to_left ? cell.right : cell.left;
    if (cell.offset < offset && (!previous || cell.offset > previous->offset)) previous = &cell;
  }
  return !previous ? 0 : previous->right_to_left ? previous->left : previous->right;
}

std::size_t LineInput::offset_at(float x) const {
  x -= origin_;
  std::size_t offset = text_.size();
  float nearest = -1;
  const auto consider = [&](std::size_t candidate) {
    const float distance = std::abs(caret_x(cells_, candidate) - x);
    if (nearest >= 0 && distance >= nearest) return;
    nearest = distance;
    offset = candidate;
  };
  for (std::size_t candidate = 0; candidate < text_.size(); candidate = after(candidate)) consider(candidate);
  consider(text_.size());
  return offset;
}

void LineInput::draw_text(Frame& frame, Align align, const Text& placeholder) {
  auto& paint = frame.paint;
  const auto& theme = frame.theme;
  const auto area = text_area();
  const float middle = area.y + area.height / 2, opacity = enabled() ? 1 : detail::disabled_opacity;
  if (area.width < 4) return;
  lay_out(frame);
  const float width = cells_.empty() ? 0 : cells_.back().right;
  const float at = caret_x(cells_, caret_);
  if (width <= area.width) {
    scroll_ = 0;
    origin_ = align == Align::center ? area.x + (area.width - width) / 2 : align == Align::right ? area.right() - width : area.x;
  } else {
    // Only as far as the caret needs, without a gap at the end.
    scroll_ = std::clamp(has_focus() ? std::clamp(scroll_, at - area.width + 2, at) : 0.0f, 0.0f, width - area.width + 2);
    origin_ = area.x - scroll_;
  }
  const Painter::Clip clip(paint, {area.x - 2, area.y + 2, area.width + 4, area.height - 4});
  if (caret_ != anchor_ && has_focus()) {
    const auto [begin, end] = selection();
    for (const auto& cell : cells_)
      if (cell.offset >= begin && cell.offset < end)
        paint.box({origin_ + cell.left, middle - 13, cell.right - cell.left, 26}, 0, theme.blue.with_opacity(0.4f));
  }
  if (kind_ == InputKind::password)
    for (const auto& cell : cells_) paint.disc({origin_ + (cell.left + cell.right) / 2, middle}, 4, theme.text.with_opacity(opacity));
  else paint.text(text_, {origin_, middle}, detail::text_size, theme.text.with_opacity(opacity), Align::left);
  if (text_.empty() && !placeholder.empty())
    paint.text(placeholder, {align == Align::center ? area.x + area.width / 2 : align == Align::right ? area.right() : area.x, middle},
               detail::text_size, theme.muted.with_opacity(opacity * 0.8f), align, false, std::max(1.0f, area.width));
  if (!has_focus()) return;
  if (blink_from_ == TimePoint{} || frame.now < blink_from_) blink_from_ = frame.now;
  const auto phase = (frame.now - blink_from_) / blink_interval;
  if (phase % 2 == 0) paint.box({origin_ + at - 1, middle - 12, 2, 24}, 0, theme.blue);
  frame.wake_at(blink_from_ + (phase + 1) * blink_interval);
}

void LineInput::draw(Frame& frame) {
  const auto& theme = frame.theme;
  frame.paint.box(bounds(), detail::corner, detail::touched(theme, theme.face, false, hovered()),
                  has_focus() ? theme.blue : theme.border, has_focus() ? 2.0f : 1.0f);
}

// Text

void TextInput::set_placeholder(Label text) {
  placeholder_ = std::move(text);
  invalidate();
}

void TextInput::set_max_length(std::size_t characters) { max_length_ = characters; }

bool TextInput::allows(std::string_view text) const {
  return count_characters(text) <= max_length_;
}

void TextInput::edited() {
  if (const auto callback = on_change) callback(std::string(text()));
}

bool TextInput::submitted(bool by_enter) {
  const auto callback = by_enter ? on_submit : nullptr;
  if (!callback) return false;
  callback();
  return true;
}

void TextInput::draw(Frame& frame) {
  LineInput::draw(frame);
  const auto placeholder = placeholder_.in(frame.language());
  const bool secret = kind() == InputKind::password;
  frame.readout(secret ? std::string_view{} : text().empty() ? placeholder.view() : text());
  draw_text(frame, right_to_left(frame.language()) ? Align::right : Align::left, placeholder);
}

// Number

namespace {

// Digits with an optional sign and point, or null. An unfinished number such as "−" counts as zero.
std::optional<double> parse(std::string_view text, int decimals) {
  bool negative = false;
  if (text.starts_with(minus)) negative = true, text.remove_prefix(minus.size());
  else if (text.starts_with('-')) negative = true, text.remove_prefix(1);
  double digits = 0, unit = 1; // Whole numbers below 2^53 and powers of ten stay exact.
  bool fraction = false;
  int places = 0;
  for (const char c : text) {
    if ((c == '.' || c == ',') && !fraction && decimals > 0) {
      fraction = true;
    } else if (c >= '0' && c <= '9' && digits < 1e14) {
      if (fraction && ++places > decimals) return std::nullopt;
      digits = digits * 10 + (c - '0');
      if (fraction) unit *= 10;
    } else {
      return std::nullopt;
    }
  }
  return (negative ? -digits : digits) / unit;
}

} // namespace

NumberInput::NumberInput(Options options) : LineInput(InputKind::number), options_(std::move(options)) {
  options_.decimals = std::clamp(options_.decimals, 0, 6);
  if (!(std::isfinite(options_.step) && options_.step > 0)) options_.step = 1;
  set_range(options_.low, options_.high);
}

double NumberInput::clamped(double value) const {
  const double unit = std::pow(10.0, options_.decimals);
  return std::clamp(std::round(value * unit) / unit, options_.low, options_.high);
}

void NumberInput::set_range(double low, double high) {
  constexpr double limit = 1e9; // Every number up to here has an exact text.
  low = std::isfinite(low) ? std::clamp(low, -limit, limit) : -limit;
  high = std::isfinite(high) ? std::clamp(high, -limit, limit) : limit;
  options_.low = std::min(low, high);
  options_.high = std::max(low, high);
  set_value(std::isfinite(options_.value) ? options_.value : options_.low);
}

void NumberInput::set_value(double value) {
  if (!std::isfinite(value)) return;
  options_.value = clamped(value);
  set_content(value_text());
}

Text NumberInput::value_text() const {
  char digits[32];
  const auto end = std::to_chars(digits, digits + sizeof(digits), std::abs(options_.value), std::chars_format::fixed, options_.decimals);
  const std::string_view magnitude(digits, static_cast<std::size_t>(end.ptr - digits));
  const bool negative = options_.value < 0 && magnitude.find_first_not_of("0.") != std::string_view::npos;
  return Text(negative ? minus : "").add(magnitude);
}

double NumberInput::typed_value() const {
  // A value may have more decimals than its text, when a limit of the range does.
  if (content() == value_text().view() || content().find_first_of("0123456789") == std::string::npos) return options_.value;
  return parse(content(), options_.decimals).value_or(options_.value);
}

void NumberInput::change(double value) {
  const double before = options_.value;
  if (value == before) return set_content(value_text());
  set_value(value);
  if (options_.value == before) return;
  if (const auto callback = on_change) callback(options_.value);
}

bool NumberInput::allows(std::string_view text) const {
  return parse(text, options_.decimals) && (options_.low < 0 || !(text.starts_with(minus) || text.starts_with('-')));
}

bool NumberInput::submitted(bool) {
  change(typed_value());
  return false; // A Form goes to its next field.
}

void NumberInput::step(int steps) {
  change(typed_value() + steps * options_.step); // From the typed number, when there is one.
}

NumberInput::Part NumberInput::part_at(Point position) const {
  return position.x < bounds().x + button_width ? Part::less : position.x >= bounds().right() - button_width ? Part::more : Part::field;
}

Rect NumberInput::text_area() const {
  const float unit = options_.unit.empty() ? 0.0f : unit_width;
  return {bounds().x + button_width + 6, bounds().y, std::max(0.0f, bounds().width - 2 * button_width - 12 - unit), bounds().height};
}

std::optional<TextRequest> NumberInput::text_request() const {
  return part_ == Part::field ? LineInput::text_request() : std::nullopt;
}

void NumberInput::activate() {
  if (part_ != Part::field) step(part_ == Part::more ? 1 : -1);
}

bool NumberInput::on_gesture(const Gesture& gesture) {
  using Kind = Gesture::Kind;
  if (!enabled()) return LineInput::on_gesture(gesture);
  const auto repeat = [&] {
    step(part_ == Part::more ? 1 : -1);
    return true;
  };
  switch (gesture.kind) {
    case Kind::press:
      fresh_ = !has_focus() || part_ != Part::field;
      part_ = part_at(gesture.position);
      break;
    case Kind::focus:
      if (!pressed()) { // By the Tab key or the application.
        part_ = Part::field;
        select_all();
      }
      break;
    case Kind::long_press:
      if (part_ != Part::field) return repeat();
      break;
    case Kind::hold: return part_ != Part::field && repeat();
    case Kind::release: {
      // The first tap selects the number, so that typing replaces it.
      if (part_ != Part::field) break;
      const bool first = pressed() && fresh_;
      LineInput::on_gesture(gesture);
      if (first) select_all();
      return true;
    }
    case Kind::key:
      if (gesture.key == Key::up || gesture.key == Key::down) return step(gesture.key == Key::up ? 1 : -1), true;
      break;
    default: break;
  }
  return LineInput::on_gesture(gesture);
}

void NumberInput::draw(Frame& frame) {
  LineInput::draw(frame);
  auto& paint = frame.paint;
  const auto& theme = frame.theme;
  const float middle = bounds().y + bounds().height / 2;
  for (const auto part : {Part::less, Part::more}) {
    const bool less = part == Part::less;
    const Rect area{less ? bounds().x + 3 : bounds().right() - button_width, bounds().y + 3, button_width - 3, bounds().height - 6};
    const bool end = options_.value == (less ? options_.low : options_.high);
    paint.box(area, detail::corner - 2, detail::touched(theme, detail::mix(theme.face, theme.text, 0.14f), pressed() && part_ == part, false));
    const auto ink = theme.text.with_opacity(enabled() && !end ? 1 : detail::disabled_opacity);
    const float x = area.x + area.width / 2;
    paint.line({x - 7, middle}, {x + 7, middle}, 2.5f, ink);
    if (!less) paint.line({x, middle - 7}, {x, middle + 7}, 2.5f, ink);
  }
  paint.text(options_.unit, {bounds().right() - button_width - 6 - unit_width / 2, middle}, detail::small_text_size, theme.muted,
             Align::center, false, unit_width);
  frame.readout(Text(content()).add(options_.unit.empty() ? "" : " ").add(options_.unit));
  draw_text(frame, Align::center, {});
}

} // namespace uwd
