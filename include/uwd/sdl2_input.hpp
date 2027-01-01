// Copyright (c) 2026 Mikhail Grushinskiy

#pragma once

#include "uwd/ui.hpp"

#include <SDL.h>

#include <functional>
#include <memory>

namespace uwd {

// Passes SDL2 events to a Ui. Touches come from finger events, and the mouse
// events SDL synthesizes from them are not used twice. While a text field has
// the focus it turns SDL's text input on, which opens the keyboard of a phone,
// and it connects the field to the clipboard. The Ui must outlive it.
class Sdl2Input {
public:
  explicit Sdl2Input(Ui& ui);
  ~Sdl2Input();
  Sdl2Input(const Sdl2Input&) = delete;
  Sdl2Input& operator=(const Sdl2Input&) = delete;

  // The part of the window covered by the Ui, in window coordinates. Call this
  // and Ui::set_viewport() whenever the window changes size.
  void set_area(Rect area) { area_ = area; }
  // Covers a whole window. A larger ui_scale enlarges everything for a distant or small screen.
  // On Android, multiply it by sdl2_display_scale().
  void fit_window(SDL_Window* window, int framebuffer_width, float ui_scale = 1);

  // Returns whether the widgets used the event. The others belong to the application.
  bool handle(const SDL_Event& event);

private:
  Point logical(float x, float y) const;
  bool mouse_button(const SDL_MouseButtonEvent& event);
  bool finger(const SDL_TouchFingerEvent& event);
  bool wheel(const SDL_MouseWheelEvent& event);
  bool key(const SDL_KeyboardEvent& event);
  void text_focus();

  Ui& ui_;
  std::shared_ptr<const std::function<void()>> text_focus_; // The Ui calls it.
  Rect area_;
  SDL_Window* window_ = nullptr;
  bool started_text_ = false; // SDL's text input was off before.
  bool touch_mouse_on_widgets_ = false;
  std::uint32_t buttons_on_widgets_ = 0; // Pressed there, apart from the left one.
};

// Window units per logical unit. SDL measures windows in pixels on Android, so
// this is the density of the display there. It is 1 on other systems.
float sdl2_display_scale(SDL_Window* window);

// The timeout for SDL_WaitEventTimeout(), or -1 to wait for an event.
int sdl2_wait_timeout(TimePoint wakeup, TimePoint now);

} // namespace uwd
