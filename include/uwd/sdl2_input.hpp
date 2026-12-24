#pragma once

#include "uwd/ui.hpp"

#include <SDL.h>

namespace uwd {

// Passes SDL2 events to a Ui. Touches come from finger events, and the mouse
// events SDL synthesizes from them are not used twice.
class Sdl2Input {
public:
  explicit Sdl2Input(Ui& ui) : ui_(ui) {}

  // The part of the window covered by the Ui, in window coordinates. Call this
  // and Ui::set_viewport() whenever the window changes size.
  void set_area(Rect area) { area_ = area; }
  // Covers a whole window. A larger ui_scale enlarges everything for a distant or small screen.
  void fit_window(SDL_Window* window, int framebuffer_width, float ui_scale = 1);

  // Returns whether the widgets used the event. The others belong to the application.
  bool handle(const SDL_Event& event);

private:
  Point logical(float x, float y) const;
  bool mouse_button(const SDL_MouseButtonEvent& event);
  bool finger(const SDL_TouchFingerEvent& event);
  bool wheel(const SDL_MouseWheelEvent& event);

  Ui& ui_;
  Rect area_;
  bool touch_mouse_on_widgets_ = false;
  std::uint32_t buttons_on_widgets_ = 0; // Pressed there, apart from the left one.
};

// The timeout for SDL_WaitEventTimeout(), or -1 to wait for an event.
int sdl2_wait_timeout(TimePoint wakeup, TimePoint now);

} // namespace uwd
