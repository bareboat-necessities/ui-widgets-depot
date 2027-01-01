// Copyright (c) 2026 Mikhail Grushinskiy

#pragma once

#include "uwd/layout/stack.hpp"

namespace uwd {

// A column that scrolls when it is taller than its bounds. Drag it, flick it or
// turn the wheel. It scrolls by itself to show the widget with the focus.
class ScrollView : public Column {
public:
  float offset() const { return offset_; }
  void scroll_to(float offset);
  // How far it can scroll.
  float range() const;

protected:
  void draw(Frame& frame) override;
  void arrange() override;
  bool on_gesture(const Gesture& gesture) override;
  bool reachable(const Widget& child) const override { return child.visible(); }
  void reveal(Rect area) override;

private:
  bool scroll_by(float distance); // Returns whether it moved.
  float offset_ = 0;
  float speed_ = 0; // After a flick, in units per second.
  TimePoint moved_at_{};
};

} // namespace uwd
