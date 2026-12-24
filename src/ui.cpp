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

void Ui::set_theme(const Theme& theme) {
  root_theme_ = std::make_shared<Theme>(theme);
  invalidate();
}

void Ui::set_background_visible(bool visible) {
  background_ = visible;
  invalidate();
}

void Ui::arrange() {
  for (const auto& child : children())
    if (!placed(*child)) place(*child, bounds());
}

bool Ui::update(TimePoint now) {
  if (phase_ == Phase::pressed && now >= pressed_at_ + long_press_delay) {
    phase_ = Phase::finished;
    const auto& finger = contacts_[0] ? *contacts_[0] : *contacts_[1];
    dispatch(target_, {.kind = Kind::long_press, .position = finger.last, .start = finger.start});
  }
  if (next_redraw() > now) return false;
  list_.begin(static_cast<int>(std::lround(bounds().width * pixel_ratio_)),
              static_cast<int>(std::lround(bounds().height * pixel_ratio_)));
  Painter paint(list_, *root_theme_->font, root_theme_->font_scale);
  paint.push({}, pixel_ratio_);
  Frame frame{paint, *root_theme_, now, *this};
  if (background_) paint.box(bounds(), 0, root_theme_->background);
  render(frame);
  return true;
}

TimePoint Ui::next_wakeup() const {
  const auto next = next_redraw();
  return phase_ == Phase::pressed ? std::min(next, pressed_at_ + long_press_delay) : next;
}

Widget* Ui::dispatch(Widget* target, const Gesture& gesture) {
  while (target && !target->on_gesture(gesture)) target = target->parent_;
  return target;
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

bool Ui::pointer_down(std::int64_t id, Point position, TimePoint time) {
  if (contact(id)) pointer_cancel();
  if (phase_ == Phase::idle) {
    auto* target = hit(position);
    if (!target) return false;
    hover_end();
    contacts_[0] = Contact{id, position, position};
    target_ = focus_ = target;
    owner_ = nullptr;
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
  end_drag();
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
    owner_ = dispatch(target_, {.kind = Kind::drag_begin, .position = position, .start = finger->start, .delta = travel});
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
  if (!contact(id)) {
    const auto slot = std::ranges::find(ignored_, std::optional(id));
    if (slot == ignored_.end()) return false;
    slot->reset();
    return true;
  }
  pointer_move(id, position, time);
  auto* finger = contact(id); // A callback may have cancelled the gesture.
  if (!finger) return true;
  const auto released = *finger;
  if (phase_ == Phase::dragging && time - moved_at_ > std::chrono::milliseconds(100)) velocity_ = {};
  end_drag();
  auto* target = target_;
  const bool tapped = phase_ == Phase::pressed;
  for (auto& other : contacts_)
    if (other && other->id == id) other.reset();
  if (std::ranges::any_of(contacts_, [](const auto& other) { return other.has_value(); })) {
    phase_ = Phase::finished; // The remaining finger of a pinch does nothing.
    return true;
  }
  phase_ = Phase::idle;
  target_ = nullptr;
  if (tapped && time - pressed_at_ < long_press_delay) {
    const bool twice = time - pressed_at_ <= double_tap_delay && time >= tapped_at_ &&
        tapped_at_ != TimePoint::min() && time - tapped_at_ <= double_tap_delay && distance(position, tapped_) < 40;
    tapped_at_ = twice ? TimePoint::min() : time;
    tapped_ = position;
    dispatch(target, {.kind = twice ? Kind::double_tap : Kind::tap, .position = position, .start = released.start});
  }
  return true;
}

void Ui::pointer_cancel() {
  end_drag();
  contacts_ = {};
  ignored_ = {};
  target_ = owner_ = nullptr;
  phase_ = Phase::idle;
}

bool Ui::hover(Point position) {
  if (phase_ != Phase::idle) return true;
  auto* target = hit(position);
  if (target != hovered_) hover_end();
  hovered_ = target;
  if (target) target->on_gesture({.kind = Kind::hover, .position = position, .start = position});
  return target != nullptr;
}

void Ui::hover_end() {
  if (auto* previous = std::exchange(hovered_, nullptr)) previous->on_gesture({.kind = Kind::leave});
}

bool Ui::wheel(Point position, Point steps) {
  auto* target = hit(position);
  dispatch(target, {.kind = Kind::wheel, .position = position, .start = position, .delta = steps});
  return target != nullptr;
}

bool Ui::key(Key key) {
  const Gesture gesture{.kind = Kind::key, .key = key};
  if (focus_) return dispatch(focus_, gesture) != nullptr;
  return std::ranges::any_of(children(), [&](const auto& child) {
    return child->visible() && static_cast<Widget&>(*child).on_gesture(gesture);
  });
}

void Ui::detached(Widget& widget) {
  const auto inside = [&](const Widget* candidate) {
    while (candidate && candidate != &widget) candidate = candidate->parent_;
    return candidate != nullptr;
  };
  if (inside(owner_) || inside(target_)) {
    contacts_ = {};
    target_ = owner_ = nullptr;
    phase_ = Phase::idle;
  }
  if (inside(focus_)) focus_ = nullptr;
  if (inside(hovered_)) hovered_ = nullptr;
}

} // namespace uwd
