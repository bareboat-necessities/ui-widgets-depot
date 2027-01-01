// Copyright (c) 2026 Mikhail Grushinskiy

#include "uwd/layout/scroll_view.hpp"

#include <algorithm>
#include <cmath>

namespace uwd {

float ScrollView::range() const {
  const float hidden = design_height(bounds().width) - bounds().height;
  return hidden > 0.5f ? hidden : 0; // Rounding is not worth a scroll bar.
}

void ScrollView::arrange() {
  const float hidden = range();
  offset_ = std::clamp(offset_, 0.0f, hidden);
  arrange_in({bounds().x, bounds().y - offset_, bounds().width, bounds().height + hidden});
}

void ScrollView::scroll_to(float offset) {
  speed_ = 0;
  if (std::isfinite(offset)) scroll_by(offset - offset_);
}

bool ScrollView::scroll_by(float distance) {
  const float before = offset_;
  offset_ += distance;
  arrange();
  if (offset_ == before) return false;
  invalidate();
  return true;
}

void ScrollView::reveal(Rect area) {
  constexpr float margin = 12;
  const float above = area.y - margin - bounds().y, below = area.bottom() + margin - bounds().bottom();
  if (above < 0) scroll_to(offset_ + above);
  else if (below > 0) scroll_to(offset_ + std::min(below, above));
}

void ScrollView::draw(Frame& frame) {
  if (speed_ != 0) {
    const float seconds = moved_at_ == TimePoint{} ? 0.016f
        : std::clamp(std::chrono::duration<float>(frame.now - moved_at_).count(), 0.0f, 0.1f);
    moved_at_ = frame.now;
    const float before = offset_;
    offset_ += speed_ * seconds;
    arrange();
    speed_ *= std::exp(-3.5f * seconds);
    if (std::abs(speed_) < 20 || (offset_ == before && seconds > 0)) speed_ = 0;
    else frame.wake_at(frame.now + std::chrono::milliseconds(16));
  }
  const float hidden = range();
  if (hidden <= 0) return Column::draw(frame);
  const Painter::Clip clip(frame.paint, bounds());
  Column::draw(frame);
  const float track = bounds().height - 8, thumb = std::max(24.0f, track * bounds().height / (bounds().height + hidden));
  frame.paint.box({bounds().right() - 5, bounds().y + 4 + (track - thumb) * offset_ / hidden, 3, thumb}, 1.5f, frame.theme.tick.with_opacity(0.6f));
}

bool ScrollView::on_gesture(const Gesture& gesture) {
  switch (gesture.kind) {
    case Gesture::Kind::press:
      speed_ = 0;
      return Column::on_gesture(gesture);
    case Gesture::Kind::drag_begin:
      if (std::abs(gesture.delta.y) <= std::abs(gesture.delta.x) || range() <= 0) return false;
      [[fallthrough]];
    case Gesture::Kind::drag:
      scroll_by(-gesture.delta.y);
      return true;
    case Gesture::Kind::drag_end:
      speed_ = -gesture.velocity.y;
      moved_at_ = {};
      invalidate();
      return true;
    case Gesture::Kind::wheel:
      speed_ = 0;
      return gesture.delta.y != 0 && scroll_by(-gesture.delta.y * 48);
    default: return Column::on_gesture(gesture);
  }
}

} // namespace uwd
