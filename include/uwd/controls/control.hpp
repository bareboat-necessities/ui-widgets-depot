// Copyright (c) 2026 Mikhail Grushinskiy

#pragma once

#include "uwd/widget.hpp"

namespace uwd {

// A widget that acts when a finger lifts from it, or on Enter and the space
// bar. It counts a touch of any length and one that slips a little, because
// boats move. A drag that scrolls its page does not count.
class Control : public Widget {
public:
  // Room for a fingertip, in logical units.
  static constexpr float touch_height = 48;

  bool enabled() const { return enabled_; }
  void set_enabled(bool enabled);

  bool focusable() const override { return enabled_; }
  Point design_size() const override { return {160, touch_height}; }

protected:
  bool on_gesture(const Gesture& gesture) override;
  // The control was used. It may be gone after its callbacks. By default this calls on_tap.
  virtual void activate();
  // Whether lifting the finger here still counts.
  virtual bool accepts(Point position) const { return bounds().contains(position); }

  bool pressed() const { return pressed_; }
  bool hovered() const { return hovered_; }
  bool has_focus() const;
  // Marks the control that the keyboard would use.
  void draw_focus(Frame& frame, Rect area, float radius) const;

private:
  bool enabled_ = true, pressed_ = false, hovered_ = false;
};

} // namespace uwd
