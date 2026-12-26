#include "uwd/controls/menu.hpp"

#include "controls/style.hpp"
#include "uwd/ui.hpp"

#include <algorithm>
#include <cmath>
#include <memory>

namespace uwd {
namespace {

constexpr float inset = 6;       // Between the panel's edge and its rows.
constexpr float mark_width = 30; // For the check marks.

Widget* find(const Container& container, const Widget* wanted) {
  for (const auto& child : container.children()) {
    if (child.get() == wanted) return child.get();
    const auto* inner = dynamic_cast<const Container*>(child.get());
    if (auto* found = inner ? find(*inner, wanted) : nullptr) return found;
  }
  return nullptr;
}

} // namespace

Menu::Menu(std::vector<MenuItem> items) : items_(std::move(items)) { set_visible(false); }

void Menu::set_items(std::vector<MenuItem> items) {
  items_ = std::move(items);
  enter({});
}

const MenuItem* Menu::parent_item() const {
  const MenuItem* item = nullptr;
  for (const auto index : path_) item = &(item ? item->submenu : items_)[index];
  return item;
}

const std::vector<MenuItem>& Menu::shown() const {
  const auto* item = parent_item();
  return item ? item->submenu : items_;
}

void Menu::enter(std::vector<std::size_t> path) {
  path_ = std::move(path);
  current_.reset();
  scroll_ = 0;
  invalidate();
}

void Menu::open(const Widget& anchor) { open_at(anchor.bounds()); }
void Menu::open(Point position) { open_at({position.x, position.y, 0, 0}); }

void Menu::open_at(Rect anchor) {
  auto* root = ui();
  if (!root) return;
  anchor_ = anchor;
  enter({});
  const auto checked = std::ranges::find(items_, true, &MenuItem::checked);
  if (checked != items_.end()) current_ = static_cast<std::size_t>(checked - items_.begin());
  reveal_ = true;
  if (parent()) parent()->raise(*this);
  if (!visible()) opener_ = root->focused();
  set_visible(true);
  root->focus(this);
}

void Menu::close() {
  if (!visible()) return;
  set_visible(false);
  const auto callback = on_close;
  auto* root = ui();
  auto* opener = has_focus() && opener_ ? find(*root, opener_) : nullptr;
  // After a touch the keyboard of a text field stays closed.
  if (opener && opener->text_request() && !root->focus_visible()) opener = nullptr;
  const bool focused = has_focus();
  // A menu that belongs to a Dropdown ends with this function, and callbacks may destroy any other.
  const auto removed = transient_ && parent() ? parent()->remove(*this) : nullptr;
  if (focused) root->focus(opener);
  if (callback) callback();
}

// Next to the anchor on the side with more room, and inside the bounds.
void Menu::place_panel(const Frame& frame) {
  const auto measure = [&](const Label& text) { return frame.paint.measure(text.in(frame.language()), detail::text_size); };
  float width = std::max(180.0f, anchor_.width - 2 * inset);
  for (const auto& item : shown()) width = std::max(width, measure(item.text) + 2 * mark_width + detail::side_padding);
  if (const auto* item = parent_item()) width = std::max(width, measure(item->text) + 2 * mark_width);
  const auto area = bounds().inset(4);
  width = std::min(width + 2 * inset, area.width);
  const float height = static_cast<float>(row_count()) * row_height + 2 * inset;
  const float below = area.bottom() - anchor_.bottom() - 4, above = anchor_.y - area.y - 4;
  const bool down = below >= std::min(height, area.height * 0.4f) || below >= above;
  panel_.width = width;
  panel_.height = std::min(height, std::max(down ? below : above, std::min(area.height, 3 * row_height)));
  panel_.x = std::clamp(anchor_.x, area.x, std::max(area.x, area.right() - width));
  panel_.y = std::clamp(down ? anchor_.bottom() + 4 : anchor_.y - 4 - panel_.height, area.y,
                        std::max(area.y, area.bottom() - panel_.height));
  scroll_ = std::clamp(scroll_, 0.0f, range());
}

float Menu::range() const {
  return std::max(0.0f, static_cast<float>(row_count()) * row_height - (panel_.height - 2 * inset));
}

std::optional<std::size_t> Menu::row_at(Point position) const {
  const auto rows = panel_.inset(inset);
  if (rows.empty() || !rows.contains(position)) return std::nullopt;
  const auto row = static_cast<std::size_t>((position.y - rows.y + scroll_) / row_height);
  return row < row_count() ? std::optional(row) : std::nullopt;
}

void Menu::scroll_to_row(std::size_t row) {
  const float top = static_cast<float>(row) * row_height;
  scroll_ = std::min(std::max(scroll_, top + row_height - (panel_.height - 2 * inset)), top);
}

void Menu::activate() {
  if (!current_) return close(); // Beside the panel.
  auto row = *current_;
  if (!path_.empty() && row-- == 0) {
    auto path = path_;
    path.pop_back();
    return enter(std::move(path));
  }
  if (row >= shown().size() || !shown()[row].enabled) return;
  const auto& item = shown()[row];
  if (!item.submenu.empty()) {
    auto path = path_;
    path.push_back(row);
    return enter(std::move(path));
  }
  const auto action = item.action; // The menu may be gone once it has closed.
  close();
  if (action) action();
}

bool Menu::on_gesture(const Gesture& gesture) {
  using Kind = Gesture::Kind;
  if (!visible()) return false;
  switch (gesture.kind) {
    case Kind::press: current_ = row_at(gesture.position); break;
    case Kind::release:
      // The panel's border and a disabled row keep the menu open.
      if (!current_ && panel_.contains(gesture.start)) return Control::on_gesture({.kind = Kind::cancel});
      break;
    case Kind::hover:
      if (const auto row = row_at(gesture.position); row != current_) {
        current_ = row;
        invalidate();
      }
      return true;
    case Kind::drag_begin:
    case Kind::drag:
    case Kind::wheel: {
      if (gesture.kind == Kind::drag_begin) current_.reset();
      const float before = scroll_;
      scroll_ = std::clamp(scroll_ - gesture.delta.y * (gesture.kind == Kind::wheel ? row_height : 1), 0.0f, range());
      if (scroll_ != before) invalidate();
      Control::on_gesture({.kind = Kind::cancel}); // A press that became a drag gets no other notice.
      return true;
    }
    case Kind::key: {
      if (!enabled() && gesture.key != Key::escape) return true;
      const auto rows = row_count();
      switch (gesture.key) {
        case Key::up:
        case Key::down:
          if (rows == 0) return true;
          current_ = !current_ ? (gesture.key == Key::up ? rows - 1 : 0) : (*current_ + (gesture.key == Key::up ? rows - 1 : 1)) % rows;
          reveal_ = true;
          invalidate();
          return true;
        case Key::right:
          if (const auto back = path_.empty() ? 0u : 1u; current_ && *current_ >= back && *current_ < rows &&
              !shown()[*current_ - back].submenu.empty()) activate();
          return true;
        case Key::left:
          if (!path_.empty()) current_ = 0, activate();
          return true;
        case Key::enter:
        case Key::space:
          if (current_) activate();
          return true;
        case Key::escape: close(); return true;
        default: return true; // Nothing behind the menu reacts.
      }
    }
    case Kind::text:
    case Kind::drag_end:
    case Kind::pinch: return true;
    case Kind::long_press: return false; // A slow tap still chooses.
    default: break;
  }
  Control::on_gesture(gesture); // It may be gone now.
  return true;
}

void Menu::draw(Frame& frame) {
  const auto& theme = frame.theme;
  auto& paint = frame.paint;
  place_panel(frame);
  if (std::exchange(reveal_, false) && current_) scroll_to_row(*current_);
  if (const auto* root = ui()) paint.box(root->bounds(), 0, Color{0, 0, 0, 90});
  auto surface = theme.panel;
  surface.a = 255;
  paint.box(panel_, detail::corner, surface, theme.border, 1);
  const auto rows = panel_.inset(inset);
  const Painter::Clip clip(paint, rows);
  const std::size_t back = path_.empty() ? 0 : 1;
  for (std::size_t row = 0; row < row_count(); ++row) {
    const Rect area{rows.x, rows.y - scroll_ + static_cast<float>(row) * row_height, rows.width, row_height};
    if (area.bottom() <= rows.y || area.y >= rows.bottom()) continue;
    const float middle = area.y + row_height / 2;
    const auto* item = row < back ? parent_item() : &shown()[row - back];
    const bool enabled = row < back || item->enabled;
    if (current_ == row && enabled) paint.box(area, detail::corner - 2, detail::touched(theme, theme.face, pressed(), false));
    const auto text = item->text.in(frame.language());
    if (current_ == row) frame.readout(text);
    if (row < back) detail::chevron(paint, {area.x + 14, middle}, 11, 270, theme.tick);
    else if (item->checked) detail::check_mark(paint, {area.x + 14, middle}, 16, theme.blue);
    paint.text(text, {area.x + mark_width, middle}, detail::text_size,
               row < back ? theme.muted : theme.text.with_opacity(enabled ? 1 : detail::disabled_opacity), Align::left, row < back,
               std::max(1.0f, area.width - 2 * mark_width));
    if (row >= back && !item->submenu.empty()) detail::chevron(paint, {area.right() - 16, middle}, 11, 90, theme.tick);
  }
  if (const float hidden = range(); hidden > 0) {
    const float thumb = std::max(24.0f, rows.height * rows.height / (rows.height + hidden));
    paint.box({rows.right() - 3, rows.y + (rows.height - thumb) * scroll_ / hidden, 3, thumb}, 1.5f, theme.tick.with_opacity(0.6f));
  }
}

} // namespace uwd
