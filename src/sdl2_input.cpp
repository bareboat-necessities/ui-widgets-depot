#include "uwd/sdl2_input.hpp"

#include <algorithm>
#include <cmath>
#include <limits>

namespace uwd {
namespace {

constexpr std::int64_t mouse_id = -1;

// When SDL received the event, which may have waited in the queue.
TimePoint event_time(std::uint32_t timestamp) {
  const auto age = static_cast<std::int32_t>(SDL_GetTicks() - timestamp);
  return ReadingClock::now() - std::chrono::milliseconds(std::clamp(age, 0, 1000));
}

} // namespace

int sdl2_wait_timeout(TimePoint wakeup, TimePoint now) {
  if (wakeup == TimePoint::max()) return -1;
  if (wakeup <= now) return 0;
  const auto wait = std::chrono::ceil<std::chrono::milliseconds>(wakeup - now).count();
  return static_cast<int>(std::min<long long>(wait, std::numeric_limits<int>::max()));
}

void Sdl2Input::fit_window(SDL_Window* window, int framebuffer_width, float ui_scale) {
  int width = 0, height = 0;
  SDL_GetWindowSize(window, &width, &height);
  if (width <= 0 || height <= 0) return;
  if (!std::isfinite(ui_scale) || ui_scale <= 0) ui_scale = 1;
  const auto w = static_cast<float>(width), h = static_cast<float>(height);
  set_area({0, 0, w, h});
  ui_.set_viewport(w / ui_scale, h / ui_scale, static_cast<float>(framebuffer_width) / w * ui_scale);
}

Point Sdl2Input::logical(float x, float y) const {
  if (area_.empty()) return {-1, -1};
  return {(x - area_.x) * ui_.bounds().width / area_.width, (y - area_.y) * ui_.bounds().height / area_.height};
}

bool Sdl2Input::mouse_button(const SDL_MouseButtonEvent& event) {
  const auto position = logical(static_cast<float>(event.x), static_cast<float>(event.y));
  const bool pressed = event.type == SDL_MOUSEBUTTONDOWN;
  if (event.which == SDL_TOUCH_MOUSEID) {
    // Only report whether the matching finger event goes to the widgets.
    if (pressed) touch_mouse_on_widgets_ = ui_.covers(position);
    return touch_mouse_on_widgets_;
  }
  if (event.button != SDL_BUTTON_LEFT) {
    // The widgets do not use these, but the application gets both the press and the release or neither.
    const auto mask = std::uint32_t{1} << (event.button & 31);
    if (pressed && ui_.covers(position)) buttons_on_widgets_ |= mask;
    else if (pressed) buttons_on_widgets_ &= ~mask;
    const bool ours = (buttons_on_widgets_ & mask) != 0;
    if (!pressed) buttons_on_widgets_ &= ~mask;
    return ours;
  }
  const auto time = event_time(event.timestamp);
  return pressed ? ui_.pointer_down(mouse_id, position, time) : ui_.pointer_up(mouse_id, position, time);
}

bool Sdl2Input::finger(const SDL_TouchFingerEvent& event) {
  if (event.touchId == SDL_MOUSE_TOUCHID) return false;
  int width = 0, height = 0;
  if (auto* window = SDL_GetWindowFromID(event.windowID)) SDL_GetWindowSize(window, &width, &height);
  if (width <= 0 || height <= 0) return false;
  const auto position = logical(event.x * static_cast<float>(width), event.y * static_cast<float>(height));
  const auto time = event_time(event.timestamp);
  const auto id = static_cast<std::int64_t>(event.fingerId);
  if (event.type == SDL_FINGERDOWN) return ui_.pointer_down(id, position, time);
  if (event.type == SDL_FINGERUP) return ui_.pointer_up(id, position, time);
  return ui_.pointer_move(id, position, time);
}

bool Sdl2Input::wheel(const SDL_MouseWheelEvent& event) {
  int x = 0, y = 0;
  SDL_GetMouseState(&x, &y);
  const float direction = event.direction == SDL_MOUSEWHEEL_FLIPPED ? -1.0f : 1.0f;
  return ui_.wheel(logical(static_cast<float>(x), static_cast<float>(y)), {direction * event.preciseX, direction * event.preciseY});
}

bool Sdl2Input::handle(const SDL_Event& event) {
  switch (event.type) {
    case SDL_FINGERDOWN:
    case SDL_FINGERMOTION:
    case SDL_FINGERUP: return finger(event.tfinger);
    case SDL_MOUSEBUTTONDOWN:
    case SDL_MOUSEBUTTONUP: return mouse_button(event.button);
    case SDL_MOUSEMOTION: {
      if (event.motion.which == SDL_TOUCH_MOUSEID) return touch_mouse_on_widgets_;
      const auto position = logical(static_cast<float>(event.motion.x), static_cast<float>(event.motion.y));
      if ((event.motion.state & SDL_BUTTON_LMASK) != 0) return ui_.pointer_move(mouse_id, position, event_time(event.motion.timestamp));
      if (event.motion.state != 0) return buttons_on_widgets_ != 0;
      return ui_.hover(position);
    }
    case SDL_MOUSEWHEEL: return event.wheel.which != SDL_TOUCH_MOUSEID && wheel(event.wheel);
    case SDL_KEYDOWN:
      switch (event.key.keysym.sym) {
        case SDLK_LEFT: return ui_.key(Key::left);
        case SDLK_RIGHT: return ui_.key(Key::right);
        case SDLK_HOME: return ui_.key(Key::home);
        case SDLK_ESCAPE: return ui_.key(Key::escape);
        case SDLK_PLUS:
        case SDLK_EQUALS:
        case SDLK_KP_PLUS: return ui_.key(Key::plus);
        case SDLK_MINUS:
        case SDLK_KP_MINUS: return ui_.key(Key::minus);
        default: return false;
      }
    case SDL_WINDOWEVENT:
      if (event.window.event == SDL_WINDOWEVENT_LEAVE) ui_.hover_end();
      if (event.window.event == SDL_WINDOWEVENT_FOCUS_LOST) ui_.pointer_cancel();
      return false; // The application wants to see these too.
    default: return false;
  }
}

} // namespace uwd
