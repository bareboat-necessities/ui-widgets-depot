// Copyright (c) 2026 Mikhail Grushinskiy

#include "uwd/controls/control.hpp"

#include "controls/style.hpp"
#include "uwd/ui.hpp"

#include <utility>

namespace uwd {

void Control::set_enabled(bool enabled) {
  if (enabled == enabled_) return;
  enabled_ = enabled;
  pressed_ = false;
  invalidate();
  if (!enabled && has_focus()) ui()->focus(nullptr);
}

bool Control::has_focus() const {
  const auto* root = ui();
  return root && root->focused() == this;
}

void Control::activate() { Widget::on_gesture({.kind = Gesture::Kind::tap}); }

bool Control::on_gesture(const Gesture& gesture) {
  using Kind = Gesture::Kind;
  const auto set = [this](bool& state, bool value) {
    if (std::exchange(state, value) != value) invalidate();
  };
  switch (gesture.kind) {
    case Kind::press:
      set(pressed_, enabled_);
      return false; // A page that is still sliding stops as well.
    case Kind::cancel: set(pressed_, false); return true;
    case Kind::release: {
      const bool counts = pressed_ && accepts(gesture.position);
      set(pressed_, false);
      if (counts) activate();
      return true;
    }
    case Kind::hover: set(hovered_, enabled_); return true;
    case Kind::leave: set(hovered_, false); return true;
    case Kind::focus:
    case Kind::blur: invalidate(); return true;
    case Kind::key:
      if (!enabled_ || (gesture.key != Key::enter && gesture.key != Key::space)) return false;
      activate();
      return true;
    case Kind::long_press: return enabled_ && Widget::on_gesture(gesture);
    default: return false;
  }
}

void Control::draw_focus(Frame& frame, Rect area, float radius) const {
  if (has_focus() && ui()->focus_visible()) frame.paint.box(area, radius, {}, frame.theme.text, 2);
}

} // namespace uwd
