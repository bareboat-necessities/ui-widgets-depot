// Copyright (c) 2026 Mikhail Grushinskiy

#include "uwd/controls/keyboard.hpp"

#include "controls/style.hpp"
#include "uwd/ui.hpp"

#include <algorithm>
#include <initializer_list>

namespace uwd {
namespace {

constexpr float key_height = 54, padding = 4, gap = 5;

bool keypad(InputKind kind) {
  return kind == InputKind::number || kind == InputKind::ipv4 || kind == InputKind::digits;
}

} // namespace

Keyboard::Keyboard() : Keyboard({{"qwertyuiop", "asdfghjkl", "zxcvbnm"}, {"QWERTYUIOP", "ASDFGHJKL", "ZXCVBNM"}}) {}

Keyboard::Keyboard(Letters letters) : letters_(std::move(letters)) {}

void Keyboard::set_letters(Letters letters) {
  letters_ = std::move(letters);
  layer_ = keypad(kind_) ? Layer::number : Layer::lower;
  lay_out();
  invalidate();
  relayout();
}

void Keyboard::set_automatic(bool automatic) {
  automatic_ = automatic;
  invalidate();
  relayout();
}

std::optional<InputKind> Keyboard::wanted() const {
  const auto* root = automatic_ && visible() ? ui() : nullptr;
  const auto request = root && root->focused() ? root->focused()->text_request() : std::nullopt;
  return request ? std::optional(request->kind) : std::nullopt;
}

float Keyboard::docked_height(Rect area) const {
  const auto kind = wanted();
  if (!kind) return 0;
  const auto rows = static_cast<float>(keypad(*kind) ? 4 : letters_.lower.size() + 1);
  return std::min(rows * key_height, area.height * 0.55f) + 2 * padding;
}

Widget* Keyboard::hit(Point position) { return wanted() ? Widget::hit(position) : nullptr; }

void Keyboard::set_layer(Layer layer) {
  layer_ = layer;
  lay_out();
  invalidate();
}

void Keyboard::lay_out() {
  struct Key {
    Action action;
    std::string text;
    float width = 1;
  };
  const auto characters = [](std::string_view row) {
    std::vector<Key> keys;
    while (!row.empty()) {
      const auto whole = row;
      next_character(row);
      keys.push_back({Action::type, std::string(whole.substr(0, whole.size() - row.size()))});
    }
    return keys;
  };
  std::vector<std::vector<Key>> rows;
  if (layer_ == Layer::number) {
    for (const auto* digits : {"789", "456", "123"}) rows.push_back(characters(digits));
    rows[0].push_back({Action::backspace, {}});
    if (kind_ == InputKind::number) {
      rows[1].push_back({Action::type, "-"});
      rows[2].push_back({Action::type, "."});
      rows.push_back({{Action::type, "0", 2}, {Action::hide, {}}, {Action::enter, {}}});
    } else {
      rows[1].push_back({Action::hide, {}});
      rows[2].push_back({Action::enter, {}});
      rows.push_back({{Action::type, "0", 3}});
      if (kind_ == InputKind::ipv4) rows.back().push_back({Action::type, "."});
      else rows.back().front().width = 4;
    }
  } else {
    const bool symbols = layer_ == Layer::symbols;
    static const std::vector<std::string> signs{"1234567890", "@#%&*-+=()", "/:;\"'!?_"};
    static const std::vector<std::string> address{"1234567890", "abcdef", "[]:"};
    const bool host = kind_ == InputKind::host;
    const auto& symbols_layout = host ? address : signs;
    for (const auto& row : symbols ? symbols_layout : layer_ == Layer::upper ? letters_.upper : letters_.lower)
      rows.push_back(characters(row));
    if (rows.empty()) rows.emplace_back();
    if (!symbols) rows.back().insert(rows.back().begin(), Key{Action::shift, {}, 1.4f});
    rows.back().push_back({Action::backspace, {}, 1.4f});
    const auto toggle = symbols ? Key{Action::letters, "ABC", 1.6f} : Key{Action::symbols, "?123", 1.6f};
    if (host)
      rows.push_back({toggle, {Action::type, "-", 1.6f}, {Action::type, "_", 1.6f}, {Action::type, ".", 2.4f},
                      {Action::hide, {}, 1.2f}, {Action::enter, {}, 1.6f}});
    else
      rows.push_back({toggle, {Action::type, ","}, {Action::type, " ", 4}, {Action::type, "."}, {Action::hide, {}, 1.2f}, {Action::enter, {}, 1.6f}});
  }
  caps_.clear();
  const auto area = bounds().inset(padding);
  if (area.empty()) return;
  float widest = 0;
  const auto width_of = [](const std::vector<Key>& row) {
    float width = 0;
    for (const auto& key : row) width += key.width;
    return width;
  };
  for (const auto& row : rows) widest = std::max(widest, width_of(row));
  const float unit = std::min(area.width / widest, layer_ == Layer::number ? 110.0f : 96.0f);
  const float height = area.height / static_cast<float>(rows.size());
  float y = area.y;
  for (auto& row : rows) {
    float x = area.x + (area.width - width_of(row) * unit) / 2;
    for (auto& key : row) {
      caps_.push_back({key.action, std::move(key.text), {x, y, key.width * unit, height}});
      x += key.width * unit;
    }
    y += height;
  }
}

void Keyboard::press(std::size_t cap) {
  const auto action = caps_[cap].action;
  const auto text = caps_[cap].text;
  auto* root = ui();
  switch (action) {
    case Action::type:
      if (layer_ == Layer::upper) set_layer(Layer::lower); // Shift is for one letter.
      root->text(text);
      return;
    case Action::shift: return set_layer(layer_ == Layer::upper ? Layer::lower : Layer::upper);
    case Action::symbols: return set_layer(Layer::symbols);
    case Action::letters: return set_layer(Layer::lower);
    case Action::backspace: root->key(Key::backspace); return;
    case Action::enter: root->key(Key::enter); return;
    case Action::hide: root->focus(nullptr); return;
  }
}

bool Keyboard::on_gesture(const Gesture& gesture) {
  using Kind = Gesture::Kind;
  const bool repeats = pressed_ && *pressed_ < caps_.size() && caps_[*pressed_].action == Action::backspace;
  switch (gesture.kind) {
    case Kind::press: {
      // Keys act when the finger lands, so that fast typing loses nothing.
      const auto at = std::ranges::find_if(caps_, [&](const Cap& cap) { return cap.area.contains(gesture.position); });
      pressed_.reset();
      invalidate();
      if (at == caps_.end()) return true;
      pressed_ = static_cast<std::size_t>(at - caps_.begin());
      press(*pressed_);
      return true;
    }
    case Kind::hold:
      if (repeats) press(*pressed_);
      return true;
    case Kind::release:
    case Kind::cancel:
      pressed_.reset();
      invalidate();
      return true;
    case Kind::key: return false; // From a real keyboard, for others.
    default: return true; // Nothing behind the keys reacts.
  }
}

void Keyboard::draw(Frame& frame) {
  const auto kind = wanted();
  if (!kind) return;
  if (*kind != kind_ || caps_.empty()) {
    kind_ = *kind;
    layer_ = keypad(kind_) ? Layer::number : Layer::lower;
    lay_out();
  }
  auto& paint = frame.paint;
  const auto& theme = frame.theme;
  auto surface = theme.background;
  surface.a = 255;
  paint.box(bounds(), 0, surface);
  for (std::size_t i = 0; i < caps_.size(); ++i) {
    const auto& cap = caps_[i];
    const auto area = cap.area.inset(gap / 2);
    const bool enter = cap.action == Action::enter, letter = cap.action == Action::type;
    const auto base = enter ? theme.blue : letter ? theme.face : theme.panel;
    auto fill = detail::touched(theme, base, pressed_ == i, false);
    fill.a = 255;
    const auto ink = enter ? detail::on_color(theme) : theme.text;
    paint.box(area, detail::corner - 1, fill, letter || enter ? Color{} : theme.border, 1);
    const Point middle{area.x + area.width / 2, area.y + area.height / 2};
    switch (cap.action) {
      case Action::type:
        if (cap.text == " ") paint.box({middle.x - 24, middle.y + 5, 48, 2}, 1, theme.muted);
        else paint.text(cap.text == "-" && kind_ == InputKind::number ? "−" : std::string_view(cap.text), middle, 21, ink);
        break;
      case Action::symbols:
      case Action::letters: paint.text(cap.text, middle, 15, ink, Align::center, false, area.width - 4); break;
      case Action::shift:
        paint.triangle({middle.x - 9, middle.y}, {middle.x, middle.y - 10}, {middle.x + 9, middle.y}, layer_ == Layer::upper ? theme.blue : ink);
        paint.box({middle.x - 4, middle.y - 1, 8, 9}, 1, layer_ == Layer::upper ? theme.blue : ink);
        break;
      case Action::backspace:
        paint.line({middle.x - 8, middle.y}, {middle.x + 10, middle.y}, 2, ink);
        detail::chevron(paint, {middle.x - 7, middle.y}, 11, 270, ink);
        break;
      case Action::enter:
        paint.line({middle.x + 9, middle.y - 7}, {middle.x + 9, middle.y + 3}, 2, ink);
        paint.line({middle.x - 8, middle.y + 3}, {middle.x + 9, middle.y + 3}, 2, ink);
        detail::chevron(paint, {middle.x - 7, middle.y + 3}, 11, 270, ink);
        break;
      case Action::hide: detail::chevron(paint, middle, 14, 180, ink); break;
    }
  }
}

} // namespace uwd
