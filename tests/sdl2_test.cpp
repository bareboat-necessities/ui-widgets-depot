// SDL2 events in window coordinates against a Ui that covers part of the window.

#define SDL_MAIN_HANDLED
#include "test.hpp"
#include "uwd/sdl2_input.hpp"
#include "uwd/uwd.hpp"

using namespace uwd;
using namespace std::chrono_literals;

int main() {
  SDL_SetMainReady();
  if (SDL_Init(SDL_INIT_VIDEO) != 0) {
    std::fprintf(stderr, "SDL: %s\n", SDL_GetError());
    return 1;
  }
  auto* window = SDL_CreateWindow("test", 0, 0, 800, 400, 0);
  CHECK(window != nullptr);

  Ui ui;
  Sdl2Input input(ui);
  // The right half of the window, at two window units per logical unit.
  ui.set_viewport(200, 200, 2);
  input.set_area({400, 0, 400, 400});
  auto& gauge = ui.add<CompassGauge>();
  int taps = 0;
  gauge.on_tap = [&] { ++taps; };

  const auto mouse = [&](std::uint32_t type, int x, int y, std::uint32_t which = 0, std::uint8_t button = SDL_BUTTON_LEFT) {
    SDL_Event event{};
    event.type = type;
    event.button.timestamp = SDL_GetTicks();
    event.button.windowID = SDL_GetWindowID(window);
    event.button.which = which;
    event.button.button = button;
    event.button.x = x;
    event.button.y = y;
    return input.handle(event);
  };
  const auto finger = [&](std::uint32_t type, float x, float y) {
    SDL_Event event{};
    event.type = type;
    event.tfinger.timestamp = SDL_GetTicks();
    event.tfinger.windowID = SDL_GetWindowID(window);
    event.tfinger.touchId = 5;
    event.tfinger.fingerId = 9;
    event.tfinger.x = x;
    event.tfinger.y = y;
    return input.handle(event);
  };

  CHECK(!mouse(SDL_MOUSEBUTTONDOWN, 100, 100) && !mouse(SDL_MOUSEBUTTONUP, 100, 100) && taps == 0);
  CHECK(mouse(SDL_MOUSEBUTTONDOWN, 600, 100) && mouse(SDL_MOUSEBUTTONUP, 600, 100) && taps == 1);
  CHECK(mouse(SDL_MOUSEBUTTONDOWN, 600, 100, 0, SDL_BUTTON_RIGHT) && !mouse(SDL_MOUSEBUTTONDOWN, 100, 100, 0, SDL_BUTTON_RIGHT));

  // The release of any button goes where the press went.
  CHECK(!mouse(SDL_MOUSEBUTTONDOWN, 100, 100, 0, SDL_BUTTON_RIGHT) && !mouse(SDL_MOUSEBUTTONUP, 600, 100, 0, SDL_BUTTON_RIGHT));
  CHECK(mouse(SDL_MOUSEBUTTONDOWN, 600, 100, 0, SDL_BUTTON_RIGHT));
  SDL_Event motion{};
  motion.type = SDL_MOUSEMOTION;
  motion.motion.state = SDL_BUTTON_RMASK;
  motion.motion.x = motion.motion.y = 100;
  CHECK(input.handle(motion) && mouse(SDL_MOUSEBUTTONUP, 100, 100, 0, SDL_BUTTON_RIGHT) && !input.handle(motion));

  // SDL sends a mouse event for each touch as well. Only the touch counts.
  const float x = 0.625f, y = 0.5f; // 500, 200 in the window.
  CHECK(mouse(SDL_MOUSEBUTTONDOWN, 500, 200, SDL_TOUCH_MOUSEID) && finger(SDL_FINGERDOWN, x, y));
  CHECK(mouse(SDL_MOUSEBUTTONUP, 500, 200, SDL_TOUCH_MOUSEID) && finger(SDL_FINGERUP, x, y) && taps == 2);
  CHECK(!mouse(SDL_MOUSEBUTTONDOWN, 100, 200, SDL_TOUCH_MOUSEID) && !finger(SDL_FINGERDOWN, 0.125f, y));
  CHECK(!mouse(SDL_MOUSEBUTTONUP, 100, 200, SDL_TOUCH_MOUSEID) && !finger(SDL_FINGERUP, 0.125f, y));

  SDL_Event other{};
  other.type = SDL_USEREVENT;
  CHECK(!input.handle(other));

  input.fit_window(window, 1600, 2);
  CHECK(ui.bounds() == Rect{0, 0, 400, 200} && ui.update(ReadingClock::now()));
  CHECK(ui.draw_list().width() == 1600 && ui.draw_list().height() == 800);

  const auto now = ReadingClock::now();
  CHECK(sdl2_wait_timeout(TimePoint::max(), now) == -1 && sdl2_wait_timeout(TimePoint::min(), now) == 0);
  CHECK(sdl2_wait_timeout(now + 1us, now) == 1 && sdl2_wait_timeout(now + 1500ms, now) == 1500);
  SDL_DestroyWindow(window);
  SDL_Quit();
  return test::result();
}
