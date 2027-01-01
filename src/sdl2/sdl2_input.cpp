// Copyright (c) 2026 Mikhail Grushinskiy

#include "uwd/sdl2_input.hpp"

#include <algorithm>
#include <cmath>
#include <limits>
#include <string>
#include <utility>

namespace uwd {
namespace {

constexpr std::int64_t mouse_id = -1;

// When SDL received the event, which may have waited in the queue.
TimePoint event_time(std::uint32_t timestamp) {
  const auto age = static_cast<std::int32_t>(SDL_GetTicks() - timestamp);
  return ReadingClock::now() - std::chrono::milliseconds(std::clamp(age, 0, 1000));
}

} // namespace

Sdl2Input::Sdl2Input(Ui& ui) : ui_(ui), text_focus_(std::make_shared<const std::function<void()>>([this] { text_focus(); })) {
  ui_.text_focus_adapter = text_focus_;
  if (ui_.text_request()) text_focus();
}

Sdl2Input::~Sdl2Input() {
  text_focus_.reset();
  if (started_text_) SDL_StopTextInput();
  if (const auto successor = ui_.text_focus_adapter.lock()) (*successor)(); // It may need the keyboard.
}

float sdl2_display_scale(SDL_Window* window) {
#ifdef __ANDROID__
  float dpi = 0;
  if (SDL_GetDisplayDPI(std::max(0, SDL_GetWindowDisplayIndex(window)), &dpi, nullptr, nullptr) == 0 && dpi > 0) return dpi / 160;
#else
  static_cast<void>(window);
#endif
  return 1;
}

int sdl2_wait_timeout(TimePoint wakeup, TimePoint now) {
  if (wakeup == TimePoint::max()) return -1;
  if (wakeup <= now) return 0;
  const auto wait = std::chrono::ceil<std::chrono::milliseconds>(wakeup - now).count();
  return static_cast<int>(std::min<long long>(wait, std::numeric_limits<int>::max()));
}

void Sdl2Input::fit_window(SDL_Window* window, int framebuffer_width, float ui_scale) {
  window_ = window;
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

// Opens or closes the system's keyboard.
void Sdl2Input::text_focus() {
  if (!ui_.text_request()) {
    if (std::exchange(started_text_, false)) SDL_StopTextInput();
    return;
  }
  // The system moves the window so that this part stays above its keyboard.
  const auto field = ui_.focused()->bounds();
  const auto& whole = ui_.bounds();
  if (!whole.empty()) {
    const float x = area_.width / whole.width, y = area_.height / whole.height;
    SDL_Rect area{static_cast<int>(area_.x + field.x * x), static_cast<int>(area_.y + field.y * y),
                  static_cast<int>(field.width * x), static_cast<int>(field.height * y)};
    SDL_SetTextInputRect(&area);
  }
  // A desktop has it on from the start, and the application may use it too. The user can close the
  // keyboard of a phone, and then expects it back after a tap on the field.
  if (SDL_IsTextInputActive() && !(window_ && SDL_HasScreenKeyboardSupport() && !SDL_IsScreenKeyboardShown(window_))) return;
  if (!SDL_IsTextInputActive()) started_text_ = true;
  SDL_StartTextInput();
}

bool Sdl2Input::key(const SDL_KeyboardEvent& event) {
  const auto code = event.keysym.sym;
  const auto modifiers = event.keysym.mod;
  const bool shift = (modifiers & KMOD_SHIFT) != 0;
  const auto request = ui_.text_request();
  // Ctrl with Alt is AltGr on Windows, which types characters.
  const bool command = ((modifiers & KMOD_CTRL) != 0 && (modifiers & KMOD_ALT) == 0) || (modifiers & KMOD_GUI) != 0;
  if (request && command) {
    switch (code) {
      case SDLK_a: return ui_.key(Key::select_all);
      case SDLK_c:
      case SDLK_x:
        if (request->selected.empty()) return true;
        // Nothing is cut that did not reach the clipboard, which ends at a zero.
        if (request->selected.find('\0') != std::string_view::npos) return true;
        if (SDL_SetClipboardText(std::string(request->selected).c_str()) != 0) return true;
        return code == SDLK_c || ui_.key(Key::backspace);
      case SDLK_v:
        if (char* text = SDL_GetClipboardText()) {
          ui_.text(text);
          SDL_free(text);
        }
        return true;
      default: break;
    }
  }
  switch (code) {
    case SDLK_LEFT: return ui_.key(Key::left, shift);
    case SDLK_RIGHT: return ui_.key(Key::right, shift);
    case SDLK_UP: return ui_.key(Key::up, shift);
    case SDLK_DOWN: return ui_.key(Key::down, shift);
    case SDLK_HOME: return ui_.key(Key::home, shift);
    case SDLK_END: return ui_.key(Key::end, shift);
    case SDLK_TAB: return !command && (modifiers & KMOD_ALT) == 0 && ui_.key(Key::tab, shift);
    case SDLK_RETURN:
    case SDLK_KP_ENTER: return (modifiers & KMOD_ALT) == 0 && ui_.key(Key::enter, shift);
    case SDLK_SPACE: return ui_.key(Key::space, shift);
    case SDLK_BACKSPACE: return ui_.key(Key::backspace, shift);
    case SDLK_DELETE: return ui_.key(Key::erase, shift);
    case SDLK_AC_BACK: // Android's back button.
    case SDLK_ESCAPE: return ui_.key(Key::escape);
    case SDLK_PLUS:
    case SDLK_EQUALS:
    case SDLK_KP_PLUS: return ui_.key(Key::plus);
    case SDLK_MINUS:
    case SDLK_KP_MINUS: return ui_.key(Key::minus);
    // What a field is about to receive as text is no shortcut of the application.
    default: return request && !command && code >= SDLK_SPACE && (code & SDLK_SCANCODE_MASK) == 0;
  }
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
    case SDL_KEYDOWN: return key(event.key);
    case SDL_TEXTINPUT: return ui_.text(event.text.text);
    case SDL_APP_WILLENTERBACKGROUND: // Its fingers may lift unseen.
      ui_.pointer_cancel();
      return false;
    case SDL_WINDOWEVENT:
      if (event.window.event == SDL_WINDOWEVENT_LEAVE) ui_.hover_end();
      if (event.window.event == SDL_WINDOWEVENT_FOCUS_LOST) ui_.pointer_cancel();
      return false; // The application wants to see these too.
    default: return false;
  }
}

} // namespace uwd
