// Copyright (c) 2026 Mikhail Grushinskiy

#include "uwd/ui.hpp"

#include <algorithm>
#include <cmath>

namespace uwd {
namespace {

using Kind = Gesture::Kind;

float distance(Point a, Point b) { return std::hypot(a.x - b.x, a.y - b.y); }
Point middle(Point a, Point b) { return {(a.x + b.x) / 2, (a.y + b.y) / 2}; }

} // namespace

void Ui::set_viewport(float width, float height, float pixel_ratio) {
  if (!std::isfinite(pixel_ratio) || pixel_ratio <= 0) pixel_ratio = 1;
  if (pixel_ratio != pixel_ratio_) invalidate();
  pixel_ratio_ = pixel_ratio;
  set_bounds({0, 0, std::max(0.0f, width), std::max(0.0f, height)});
}

void Ui::set_insets(Insets insets) {
  if (insets == insets_) return;
  insets_ = insets;
  arrange();
  invalidate();
}

void Ui::set_theme(const Theme& theme) {
  root_theme_ = std::make_shared<Theme>(theme);
  invalidate();
}

void Ui::set_language(Language language) {
  if (language == language_ || static_cast<std::size_t>(language) >= language_count) return;
  language_ = language;
  invalidate();
}

void Ui::set_background_visible(bool visible) {
  background_ = visible;
  invalidate();
}

void Ui::arrange() {
  Rect area{bounds().x + insets_.left, bounds().y + insets_.top,
            std::max(0.0f, bounds().width - insets_.left - insets_.right),
            std::max(0.0f, bounds().height - insets_.top - insets_.bottom)};
  const Rect whole = area;
  for (const auto& child : children()) {
    if (placed(*child)) continue;
    const float height = std::min(child->docked_height(whole), area.height);
    if (!(height > 0)) continue;
    area.height -= height;
    place(*child, {area.x, area.bottom(), area.width, height});
  }
  for (const auto& child : children())
    if (!placed(*child) && !(child->docked_height(whole) > 0)) place(*child, area);
}

Ui* Widget::ui() const {
  auto* root = const_cast<Widget*>(this);
  while (root->parent_) root = root->parent_;
  return dynamic_cast<Ui*>(root);
}

bool Ui::update(TimePoint now) {
  if (phase_ == Phase::pressed && now >= pressed_at_ + long_press_delay) {
    phase_ = Phase::finished;
    const auto finger = contacts_[0] ? *contacts_[0] : *contacts_[1];
    Widget* user = nullptr;
    if (dispatch(target_, {.kind = Kind::long_press, .position = finger.last, .start = finger.start}, &user) && phase_ == Phase::finished) {
      holder_ = user; // Forgotten if a callback removes it.
      held_at_ = now;
      if (user != target_) cancel_press();
    }
  } else if (holder_ && now >= held_at_ + hold_interval) {
    held_at_ = now;
    const auto finger = contacts_[0] ? *contacts_[0] : *contacts_[1];
    auto* holder = holder_;
    if (!send(holder, {.kind = Kind::hold, .position = finger.last, .start = finger.start})) {
      holder_ = nullptr;
      cancel_press();
    }
  }
  if (next_redraw() > now) return false;
  list_.begin(static_cast<int>(std::lround(bounds().width * pixel_ratio_)),
              static_cast<int>(std::lround(bounds().height * pixel_ratio_)));
  Painter paint(list_, *root_theme_->font, root_theme_->font_scale);
  paint.set_language(language_);
  paint.push({}, pixel_ratio_);
  Frame frame{paint, *root_theme_, now, *this};
  if (background_) paint.box(bounds(), 0, root_theme_->background);
  render(frame);
  if (focus_ && !on_display(focus_)) focus(nullptr); // A field on a page that is gone does not keep the keyboard.
  else if (typing_ != text_request().has_value()) focus_changed(); // Its page has come after the focus.
  return true;
}

bool Ui::on_display(const Widget* widget) const {
  while (widget && widget != this) {
    if (!widget->parent_ || !widget->parent_->reachable(*widget)) return false;
    widget = widget->parent_;
  }
  return widget != nullptr;
}

TimePoint Ui::next_wakeup() const {
  const auto next = next_redraw();
  if (phase_ == Phase::pressed) return std::min(next, pressed_at_ + long_press_delay);
  return holder_ ? std::min(next, held_at_ + hold_interval) : next;
}

bool Ui::dispatch(Widget* target, const Gesture& gesture, Widget** user) {
  const auto slot = dispatching_.size(); // Callbacks may dispatch as well.
  dispatching_.push_back(target);
  bool used = false;
  while (dispatching_[slot] && !used) {
    used = dispatching_[slot]->on_gesture(gesture);
    if (!used && dispatching_[slot]) dispatching_[slot] = dispatching_[slot]->parent_;
  }
  if (user) *user = dispatching_[slot];
  dispatching_.resize(slot);
  return used;
}

bool Ui::send(Widget*& target, const Gesture& gesture) {
  if (!target) return false;
  const auto slot = dispatching_.size();
  dispatching_.push_back(target);
  const bool used = target->on_gesture(gesture);
  target = dispatching_[slot];
  dispatching_.resize(slot);
  return used;
}

void Ui::cancel_press() {
  if (!std::exchange(pressing_, false)) return;
  auto* target = target_;
  send(target, {.kind = Kind::cancel});
}

bool Ui::docked(const Widget* widget) const {
  while (widget && widget->parent_ != this) widget = widget->parent_;
  return widget && widget->docked_height(bounds()) > 0;
}

void Ui::focus_changed() {
  const bool typing = text_request().has_value();
  const bool notify = std::exchange(typing_, typing) || typing;
  if (notify) arrange(); // Shows or hides a Keyboard.
  if (focus_)
    for (auto* ancestor = focus_->parent_; ancestor; ancestor = ancestor->parent_) ancestor->reveal(focus_->bounds());
  if (!notify) return;
  if (const auto adapter = text_focus_adapter.lock()) (*adapter)();
  if (const auto callback = on_text_focus) callback(); // Last, because it may remove anything.
}

void Ui::focus(Widget* widget) {
  if (widget && (!widget->focusable() || widget->ui() != this)) widget = nullptr;
  if (widget != focus_) {
    if (auto* previous = std::exchange(focus_, nullptr)) {
      const auto slot = dispatching_.size(); // The callback may remove the next widget.
      dispatching_.push_back(widget);
      send(previous, {.kind = Kind::blur});
      widget = dispatching_[slot];
      dispatching_.resize(slot);
      if (focus_) return; // It chose another one.
    }
    focus_ = widget;
    send(widget, {.kind = Kind::focus});
  }
  focus_changed();
}

// The next widget in the order of the tree that takes the focus, starting over at the end. It may be the same one.
Widget* Ui::neighbour(bool backwards) const {
  Widget *first = nullptr, *last = nullptr, *before = nullptr, *after = nullptr;
  bool passed = false;
  const auto visit = [&](const auto& self, const Container& container) -> void {
    for (const auto& child : container.children_) {
      if (!container.reachable(*child)) continue;
      if (child.get() == focus_) {
        passed = true;
      } else if (child->focusable()) {
        if (!first) first = child.get();
        if (!passed) before = child.get();
        else if (!after) after = child.get();
        last = child.get();
      }
      if (const auto* inner = dynamic_cast<const Container*>(child.get())) self(self, *inner);
    }
  };
  visit(visit, *this);
  if (!passed) return backwards ? last : first;
  auto* next = backwards ? (before ? before : last) : (after ? after : first);
  return next ? next : focus_;
}

Ui::Contact* Ui::contact(std::int64_t id) {
  for (auto& finger : contacts_)
    if (finger && finger->id == id) return &*finger;
  return nullptr;
}

bool Ui::ignore(std::int64_t id) {
  const auto slot = std::find(ignored_.begin(), ignored_.end(), std::nullopt);
  if (slot != ignored_.end()) *slot = id;
  return slot != ignored_.end();
}

bool Ui::forget(std::int64_t id) {
  const auto slot = std::ranges::find(ignored_, std::optional(id));
  if (slot == ignored_.end()) return false;
  slot->reset();
  return true;
}

bool Ui::pointer_down(std::int64_t id, Point position, TimePoint time) {
  if (contact(id)) pointer_cancel();
  forget(id);
  if (phase_ != Phase::idle && docked(target_)) {
    // Fast typing: the next key goes down before the last one is up.
    cancel_press();
    for (auto& finger : contacts_)
      if (finger) ignore(std::exchange(finger, std::nullopt)->id);
    phase_ = Phase::idle;
    target_ = owner_ = holder_ = nullptr;
  }
  if (phase_ == Phase::idle) {
    if (hit(position)) hover_end(); // Its callback may change what is here.
    auto* target = hit(position);
    if (!target) {
      focus(nullptr);
      return false;
    }
    contacts_[0] = Contact{id, position, position};
    target_ = target;
    if (!docked(target)) touched_ = target;
    owner_ = holder_ = nullptr;
    pressing_ = true;
    if (std::exchange(focus_visible_, false) && focus_) focus_->invalidate();
    phase_ = Phase::pressed;
    pressed_at_ = time;
    dispatch(target_, {.kind = Kind::press, .position = position, .start = position});
    return true;
  }
  // A second finger on the same widget turns the gesture into a pinch.
  const auto free = std::find(contacts_.begin(), contacts_.end(), std::nullopt);
  if (free == contacts_.end() || !target_->bounds().contains(position))
    return hit(position) && ignore(id);
  *free = Contact{id, position, position};
  holder_ = nullptr;
  cancel_press();
  end_drag();
  if (!contacts_[0] || !contacts_[1]) return true; // The callback cancelled the gesture.
  phase_ = Phase::pinching;
  spread_ = distance(contacts_[0]->last, contacts_[1]->last);
  return true;
}

bool Ui::pointer_move(std::int64_t id, Point position, TimePoint time) {
  auto* finger = contact(id);
  if (!finger) return std::ranges::find(ignored_, std::optional(id)) != ignored_.end();
  const Point delta{position.x - finger->last.x, position.y - finger->last.y};
  if (delta == Point{}) return true;
  finger->last = position;
  if (phase_ == Phase::pinching) {
    const auto a = contacts_[0]->last, b = contacts_[1]->last;
    const float spread = distance(a, b);
    // Fingers this close together give no usable ratio.
    if (spread >= 16 && spread_ >= 16)
      dispatch(target_, {.kind = Kind::pinch, .position = middle(a, b), .scale = spread / spread_});
    if (spread >= 16) spread_ = spread;
    return true;
  }
  if (phase_ == Phase::pressed && distance(position, finger->start) >= drag_threshold) {
    const Point travel{position.x - finger->start.x, position.y - finger->start.y};
    Widget* owner = nullptr;
    dispatch(target_, {.kind = Kind::drag_begin, .position = position, .start = finger->start, .delta = travel}, &owner);
    if (!contact(id)) return true; // The callback cancelled the gesture.
    if (owner && owner != target_) {
      owner_ = owner; // Forgotten if the callback removes it.
      cancel_press();
      if (!contact(id)) return true;
      owner = owner_;
    }
    if (owner) pressing_ = false;
    owner_ = owner;
    phase_ = owner_ ? Phase::dragging : Phase::finished;
    velocity_ = {};
    moved_at_ = time;
  } else if (phase_ == Phase::dragging) {
    const float seconds = std::chrono::duration<float>(time - moved_at_).count();
    if (seconds > 0) {
      const float blend = std::min(1.0f, seconds / 0.05f);
      velocity_ = {std::lerp(velocity_.x, delta.x / seconds, blend), std::lerp(velocity_.y, delta.y / seconds, blend)};
      moved_at_ = time;
    }
    owner_->on_gesture({.kind = Kind::drag, .position = position, .start = finger->start, .delta = delta});
  }
  return true;
}

void Ui::end_drag() {
  if (phase_ != Phase::dragging) return;
  phase_ = Phase::finished;
  auto* owner = std::exchange(owner_, nullptr);
  const auto& finger = contacts_[0] ? *contacts_[0] : *contacts_[1];
  owner->on_gesture({.kind = Kind::drag_end, .position = finger.last, .start = finger.start, .velocity = velocity_});
}

bool Ui::pointer_up(std::int64_t id, Point position, TimePoint time) {
  if (!contact(id)) return forget(id);
  pointer_move(id, position, time);
  if (phase_ == Phase::dragging && time - moved_at_ > std::chrono::milliseconds(100)) velocity_ = {};
  if (contact(id)) end_drag();
  if (contact(id) && std::exchange(holder_, nullptr)) cancel_press(); // The long press was the action.
  if (!contact(id)) { // A callback cancelled the gesture.
    forget(id);
    return true;
  }
  auto finger = *contact(id);
  auto* target = target_;
  bool tapped = phase_ == Phase::pressed;
  for (auto& other : contacts_)
    if (other && other->id == id) other.reset();
  if (std::ranges::any_of(contacts_, [](const auto& other) { return other.has_value(); })) {
    phase_ = Phase::finished; // The remaining finger of a pinch does nothing.
    return true;
  }
  const bool released = std::exchange(pressing_, false);
  phase_ = Phase::idle;
  target_ = nullptr;
  if (released && target) {
    const auto slot = dispatching_.size();
    dispatching_.push_back(target);
    const auto before = target->bounds();
    if (before.contains(position) && !docked(target)) focus(target);
    target = dispatching_[slot];
    dispatching_.resize(slot);
    if (target && target->bounds() != before && !before.empty()) {
      // The on-screen keyboard came or went, and moved the target from under the finger.
      const auto& after = target->bounds();
      const auto follow = [&](Point point) {
        return Point{after.x + (point.x - before.x) * (after.width / before.width),
                     after.y + (point.y - before.y) * (after.height / before.height)};
      };
      position = follow(position);
      finger.start = follow(finger.start);
    }
    if (send(target, {.kind = Kind::release, .position = position, .start = finger.start})) tapped = false;
    if (!target) return true;
  }
  if (tapped && time - pressed_at_ < long_press_delay) {
    const bool twice = target == tapped_on_ && time - pressed_at_ <= double_tap_delay && time >= tapped_at_ &&
        tapped_at_ != TimePoint::min() && time - tapped_at_ <= double_tap_delay && distance(position, tapped_) < 40;
    tapped_at_ = twice ? TimePoint::min() : time;
    tapped_ = position;
    tapped_on_ = target;
    dispatch(target, {.kind = twice ? Kind::double_tap : Kind::tap, .position = position, .start = finger.start});
  }
  return true;
}

void Ui::pointer_cancel() {
  end_drag();
  cancel_press();
  contacts_ = {};
  ignored_ = {};
  target_ = owner_ = holder_ = nullptr;
  phase_ = Phase::idle;
}

bool Ui::hover(Point position) {
  if (phase_ != Phase::idle) return true;
  if (hovered_ && hit(position) != hovered_) hover_end();
  hovered_ = hit(position);
  if (!hovered_) return false;
  hovered_->on_gesture({.kind = Kind::hover, .position = position, .start = position});
  return true;
}

void Ui::hover_end() {
  if (auto* previous = std::exchange(hovered_, nullptr)) previous->on_gesture({.kind = Kind::leave});
}

bool Ui::wheel(Point position, Point steps) {
  auto* target = hit(position);
  if (!target) return false;
  dispatch(target, {.kind = Kind::wheel, .position = position, .start = position, .delta = steps});
  return true;
}

bool Ui::key(Key key, bool shift) {
  const Gesture gesture{.kind = Kind::key, .key = key, .shift = shift};
  if (focus_ && !listens()) focus(nullptr);
  if (auto* target = focus_ ? focus_ : on_display(touched_) ? touched_ : nullptr) {
    if (dispatch(target, gesture)) return true;
  } else {
    for (std::size_t i = 0; i < children().size(); ++i) { // A callback may remove children.
      Widget& child = *children()[i];
      if (child.visible() && child.on_gesture(gesture)) return true;
    }
  }
  auto* next = key == Key::tab ? neighbour(shift) : nullptr;
  if (!next) return false;
  focus_visible_ = true;
  next->invalidate();
  focus(next);
  return true;
}

bool Ui::text(std::string_view text) { return listens() && !text.empty() && dispatch(focus_, {.kind = Kind::text, .text = text}); }

void Ui::detached(Widget& widget) {
  const auto inside = [&](const Widget* candidate) {
    while (candidate && candidate != &widget) candidate = candidate->parent_;
    return candidate != nullptr;
  };
  for (auto& current : dispatching_)
    if (inside(current)) current = nullptr;
  if (inside(owner_) || inside(target_)) {
    // The rest of these touches still belongs to the widgets, not to the application.
    for (auto& finger : contacts_)
      if (finger) ignore(finger->id);
    contacts_ = {};
    target_ = owner_ = holder_ = nullptr;
    pressing_ = false;
    phase_ = Phase::idle;
  }
  if (inside(holder_)) holder_ = nullptr;
  if (inside(touched_)) touched_ = nullptr;
  if (inside(hovered_)) hovered_ = nullptr;
  if (inside(tapped_on_)) tapped_on_ = nullptr;
  if (inside(focus_)) {
    focus_ = nullptr;
    focus_changed();
  }
}

} // namespace uwd
