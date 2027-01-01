// Copyright (c) 2026 Mikhail Grushinskiy

#include "uwd/widget.hpp"

#include <algorithm>

namespace uwd {

std::string_view quality_text(DataQuality quality, Language language) {
  switch (quality) {
    case DataQuality::valid: return "";
    case DataQuality::estimated: return translate(Message::estimated_short, language);
    case DataQuality::stale: return translate(Message::stale, language);
    case DataQuality::unavailable: return "—";
    case DataQuality::invalid: break;
  }
  return translate(Message::invalid, language);
}

Text status_suffix(DataQuality quality, Language language) {
  if (quality != DataQuality::estimated && quality != DataQuality::stale) return {};
  return Text(" ").add(quality_text(quality, language));
}

Text reading_text(const Reading<double>& reading, DataQuality status, int decimals, std::string_view unit, Language language) {
  if (!reading.value || status == DataQuality::invalid || status == DataQuality::unavailable)
    return quality_text(status, language);
  return Text().add_number(*reading.value, decimals).add(unit).add(status_suffix(status, language));
}

Color quality_color(const Theme& theme, DataQuality quality) {
  switch (quality) {
    case DataQuality::valid: return theme.text;
    case DataQuality::estimated: return theme.estimated;
    case DataQuality::stale: return theme.stale;
    case DataQuality::unavailable: return theme.missing;
    case DataQuality::invalid: break;
  }
  return theme.invalid;
}

Theme Theme::day() {
  Theme t;
  t.background = rgb(0xd5dde4);
  t.panel = rgb(0xf7f9fb);
  t.face = rgb(0xe6ebf0);
  t.border = rgb(0xb4bfca);
  t.tick = rgb(0x4c5966);
  t.text = rgb(0x10161c);
  t.muted = t.missing = rgb(0x4a5765);
  t.blue = t.estimated = t.forecast = rgb(0x0b62b0);
  t.green = t.starboard = rgb(0x17713a);
  t.amber = t.stale = rgb(0x9a5200);
  t.red = t.needle = t.port = t.invalid = rgb(0xc02020);
  return t;
}

Theme Theme::night() {
  Theme t;
  t.background = rgb(0x000000);
  t.panel = rgb(0x0a0404);
  t.face = rgb(0x160808);
  t.border = rgb(0x351212);
  t.tick = rgb(0x7a2c2c);
  t.text = rgb(0xb84040);
  t.muted = t.missing = rgb(0x8a3434);
  t.blue = t.estimated = t.forecast = rgb(0xa04848);
  t.green = t.starboard = rgb(0x2f6b3c); // Keeps port and starboard distinct.
  t.amber = t.stale = rgb(0xb05a20);
  t.red = t.needle = t.port = t.invalid = rgb(0xc83030);
  return t;
}

void Frame::wake_at(TimePoint time) const {
  widget.redraw_at_ = std::min(widget.redraw_at_, std::max(time, add_delay(now, widget.refresh_interval_)));
}

void Frame::readout(std::string_view text) const {
  widget.readout_.clear();
  widget.readout_.add(text);
}

Widget::~Widget() = default;

void Widget::set_bounds(Rect bounds) {
  placed_ = true;
  if (bounds == bounds_) return;
  move_to(bounds);
  // It may have left its parent's area, whose next frame then lacks it.
  if (parent_) static_cast<Widget*>(parent_)->invalidate();
}

void Widget::move_to(Rect bounds) {
  if (bounds == bounds_) return;
  bounds_ = bounds;
  invalidate();
  arrange();
}

void Widget::set_visible(bool visible) {
  if (visible == visible_) return;
  visible_ = visible;
  invalidate();
  // The frame without this widget is due to its parent.
  if (parent_) static_cast<Widget*>(parent_)->invalidate();
  relayout();
}

void Widget::relayout() {
  for (Widget* ancestor = parent_; ancestor; ancestor = ancestor->parent_) ancestor->arrange();
}

void Widget::set_theme(std::shared_ptr<const Theme> theme) {
  theme_ = std::move(theme);
  invalidate();
}

void Widget::set_stale_timeout(Duration timeout) {
  stale_timeout_ = std::max(Duration::zero(), timeout);
  invalidate();
}

bool Widget::on_gesture(const Gesture& gesture) {
  if (gesture.kind != Gesture::Kind::tap && gesture.kind != Gesture::Kind::long_press) return false;
  // A copy, because the callback may remove this widget.
  const auto callback = gesture.kind == Gesture::Kind::long_press ? on_long_press : on_tap;
  if (!callback) return false;
  callback();
  return true;
}

Widget* Widget::hit(Point) { return touch_enabled_ ? this : nullptr; }

void Widget::render(Frame& parent) {
  redraw_at_ = TimePoint::max();
  if (!visible_ || bounds_.empty()) return;
  last_drawn_ = parent.now;
  const Theme& theme = theme_ ? *theme_ : parent.theme;
  Frame frame{parent.paint, theme, parent.now, *this};
  if (theme_) frame.paint.set_font(*theme.font, theme.font_scale);
  draw(frame);
  if (theme_) frame.paint.set_font(*parent.theme.font, parent.theme.font_scale);
}

void Container::adopt(std::unique_ptr<Widget> child) {
  child->parent_ = this;
  child->invalidate();
  children_.push_back(std::move(child));
  arrange();
  relayout();
}

void Container::raise(Widget& child) {
  const auto at = std::ranges::find(children_, &child, &std::unique_ptr<Widget>::get);
  if (at == children_.end()) return;
  std::rotate(at, at + 1, children_.end());
  invalidate();
}

std::unique_ptr<Widget> Container::remove(Widget& child) {
  const auto at = std::find_if(children_.begin(), children_.end(),
                               [&](const auto& candidate) { return candidate.get() == &child; });
  if (at == children_.end()) return nullptr;
  auto removed = std::move(*at);
  children_.erase(at);
  child.parent_ = nullptr;
  invalidate();
  arrange();
  relayout();
  detached(child); // Last, because the loss of the focus has a callback that may remove this container.
  return removed;
}

void Container::detached(Widget& widget) {
  if (parent_) parent_->detached(widget);
}

bool Container::shown(const Widget& child) const {
  const auto& a = bounds();
  const auto& b = child.bounds_;
  return child.visible_ && !b.empty() && b.x < a.right() && a.x < b.right() && b.y < a.bottom() && a.y < b.bottom();
}

void Container::draw(Frame& frame) {
  for (const auto& child : children_)
    if (shown(*child)) child->render(frame);
}

Widget* Container::hit(Point position) {
  for (auto child = children_.rbegin(); child != children_.rend(); ++child) {
    if (!shown(**child) || !(*child)->bounds_.contains(position)) continue;
    if (auto* target = (*child)->hit(position)) return target;
  }
  return Widget::hit(position);
}

TimePoint Container::next_redraw() const {
  auto next = Widget::next_redraw();
  if (!visible() || bounds().empty()) return next;
  for (const auto& child : children_)
    if (shown(*child)) next = std::min(next, child->next_redraw());
  return next;
}

} // namespace uwd
