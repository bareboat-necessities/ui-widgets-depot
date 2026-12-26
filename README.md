# ui-widgets-depot

Touch-friendly marine instruments in C++20 for applications that draw with Vulkan and SDL2, such as the BBN chartplotter. It offers the instruments of [gtk-gauges](https://github.com/bareboat-necessities/gtk-gauges) without GTK, in an LVGL-like style, and is meant for small boards like the Raspberry Pi. It speaks the 24 languages of the chartplotter, and builds for Linux and Windows on amd64 and arm64.

| | |
| --- | --- |
| ![Wind page](docs/wind-dusk.png) | ![Vessel page](docs/vessel-dusk.png) |
| ![Water page in the day theme](docs/water-day.png) | ![Motion page in the night theme](docs/motion-night.png) |

## Build

You need CMake 3.22, a C++20 compiler, and the Vulkan and SDL2 development files. On Debian, Ubuntu and Raspberry Pi OS:

```sh
sudo apt install cmake g++ ninja-build libvulkan-dev libsdl2-dev
cmake -S . -B build -G Ninja
cmake --build build
./build/showcase
```

On Windows, install `sdl2`, `vulkan-headers` and `vulkan-loader` with vcpkg and pass its toolchain file to CMake.

In the showcase, swipe to change pages. Long-press an instrument to switch between the dusk, day and night themes. `--fullscreen` and `--ui-scale 1.5` suit small screens. It starts in the system's language, and `--language ja` picks another.

| Target | Contents | Needs |
| --- | --- | --- |
| `uwd::core` | Instruments, layout, gestures, software renderer | Only the standard library |
| `uwd::vulkan` | `VulkanRenderer` | Vulkan 1.0, no extensions |
| `uwd::sdl2` | `Sdl2Input` | SDL2 2.0.18 |

Use them through `add_subdirectory()`, or after `cmake --install` through `find_package(uwd CONFIG)`. `UWD_BUILD_VULKAN=OFF` and `UWD_BUILD_SDL2=OFF` leave parts out.

## Use it in an application

The library draws inside your render pass and has no window, thread or timer of its own.

```cpp
#include <uwd/uwd.hpp>
#include <uwd/sdl2_input.hpp>
#include <uwd/vulkan_renderer.hpp>

using namespace std::chrono_literals;

uwd::Ui ui;
uwd::Sdl2Input input(ui);
input.fit_window(window, framebuffer_width);  // Again whenever the window changes size.
ui.set_background_visible(false);             // The chart shows between the instruments.

auto& compass = ui.add<uwd::CompassGauge>();
compass.set_bounds({16, 16, 240, 190});
compass.set_stale_timeout(3s);

uwd::VulkanRenderer renderer(physical_device, device, {render_pass, 0, samples, srgb_format}, frames_in_flight);

// The main loop
SDL_Event event;
const int timeout = uwd::sdl2_wait_timeout(ui.next_wakeup(), uwd::ReadingClock::now());
if (SDL_WaitEventTimeout(&event, timeout) && !input.handle(event)) move_the_map(event);

compass.set_heading_deg(274);                 // Whenever data arrives.

if (ui.update(uwd::ReadingClock::now()) || chart_changed) {
  renderer.prepare(commands, frame, ui.draw_list());  // Before vkCmdBeginRenderPass().
  draw_chart(commands);
  renderer.draw(commands, frame, ui.draw_list());     // Inside the render pass.
}
```

[`examples/showcase.cpp`](examples/showcase.cpp) is a complete program.

`input.handle()` returns whether the widgets used the event, so touches that miss them still pan the map. A finger stays with whichever side it first touched.

`update()` returns `false` when nothing on screen would change, and `next_wakeup()` says when to look again. Without new data, only charts that scroll with time ask for further frames.

Use a widget tree from one thread only. Hand sensor data to that thread, for example with an SDL user event.

## Instruments

| Class | Shows |
| --- | --- |
| `CircularGauge` | Any value on a dial with zones, a needle and an optional value arc |
| `WindAngleGauge`, `WindSpeedGauge`, `WindInstrumentPanel` | Apparent wind angle and speed |
| `CompassGauge` | True or magnetic heading on a rotating card |
| `RudderGauge`, `HeelGauge` | Port and starboard angles |
| `TankLevelsGauge`, `EngineGauge`, `PowerFeedsGauge`, `ClockGauge` | Tanks, engine, electrical flows, time |
| `ArtificialHorizonGauge`, `RateOfTurnGauge`, `WaveDirectionGauge` | Attitude and heave, turn rate, wave direction |
| `EnvironmentalGauge`, `EnvironmentalChart` | Weather, depth, sea temperature, tide and current, with unit conversion |
| `CurrentGauge`, `MoonPhaseGauge`, `SolarEventsGauge` | Current set and speed, moon, sunrise and sunset |
| `TimeSeriesChart`, `MotionChart` | History and forecasts of any value, live or replayed |

Setters take a plain value, `std::nullopt` for missing data, or a `Reading<T>` with a timestamp and quality. Stale, estimated, missing and invalid data are labelled, and only valid or estimated data move a needle.

Call `set_interaction_enabled(true)` on a chart to make it respond to touch: tap to read a value, drag to look back, pinch to zoom, double-tap to return.

`Grid` arranges instruments and picks the number of columns that shows them largest, so a page suits portrait and landscape. `Pages` adds swiping between them. For your own widget, derive from `Widget` and implement `draw()`.

`ui.set_theme()` takes `Theme::dusk()`, `Theme::day()`, `Theme::night()` or your own colors.

## Languages

| | |
| --- | --- |
| ![Weather page in Arabic](docs/weather-dusk-ar.png) | ![Vessel page in Japanese](docs/vessel-dusk-ja.png) |

The instruments show their own texts in Arabic, Chinese (simplified), Czech, Dutch, English, Finnish, French, German, Greek, Hungarian, Italian, Japanese, Korean, Norwegian, Persian, Polish, Portuguese, Romanian, Russian, Serbian (Cyrillic), Spanish, Swedish, Turkish and Ukrainian. English is the default. The language can change at any time:

```cpp
if (const auto language = uwd::find_language("pt-BR")) ui.set_language(*language);  // Also "pt" or "pt_BR.UTF-8".
```

Texts that you pass in are shown as they are. Where a setter takes a `Label`, you can pass a `Message` in place of your own text, and it follows the language:

```cpp
tanks.set_tanks({{uwd::Message::fuel, 72}, {uwd::Message::fresh_water, 58}, {"Bilge", 3}});
clock.set_time(seconds_since_midnight, uwd::short_date(ui.language(), 6, 24));  // "Jun 24", "24 июн.", "6月24日"
```

- As in the chartplotter, numbers keep the decimal point and units keep their international symbols, such as `kn`, `hPa` and `min`.
- Arabic and Persian text is joined and reads from right to left. The layout is not mirrored, so port stays on the left.
- Long names shrink to fit their place.
- The font has the complete alphabets of these languages and Japanese kana. It has only the Chinese characters and Korean syllables that the instruments use themselves. For your own texts, add more with `tools/bake_font.py --text FILE`. An unknown character shows as `?`.
- Native speakers have not reviewed the translations yet. Corrections to [`src/text/messages.inc`](src/text/messages.inc) are welcome.

## Cost

The five showcase pages at 1024×600, 31 instruments in all:

| | |
| --- | --- |
| Heap for all instruments, history and the draw list | 171 KiB |
| Vulkan memory, including the font | 2.0 MiB with two frames in flight |
| Draw calls for a page | 1 |
| CPU time to record a page | 0.02 to 0.09 ms |
| Heap allocations per frame once running | None, which a test enforces |

These come from an x86-64 machine with a software Vulkan driver. **It has not been measured on a Raspberry Pi yet.** Run `./build/benchmark` there for CPU time and heap. Chart history takes 16 bytes per sample.

Every shape is one quad whose edges the fragment shader smooths, so the widgets look the same with or without multisampling. The font is a distance field that stays sharp at any size. With the characters of all languages it takes 1.9 MiB in the program and again in Vulkan memory.

## Differences from gtk-gauges

- The namespace is `uwd`. Class and setter names are mostly unchanged.
- Widgets belong to a `Ui` or `Container` and are made with `add<T>()`.
- `Theme` replaces `GaugeTheme`, and there is no `RefreshScheduler`: the application's loop does that work.
- The font is built in. It has the scripts of the [languages](#languages) above and no others.
- Screen readers get no information. `Widget::readout()` returns the text an application could pass on.

## Development

```sh
ctest --test-dir build --output-on-failure
./build/snapshot some-directory      # Every page as a PNG, without a GPU.
./build/snapshot some-directory ar   # The same in Arabic.
python3 tools/compile_shaders.py     # After changing shaders/.
```

The tests compare Vulkan's output with the software renderer and run the validation layer when it is installed. `tools/bake_font.py` regenerates the font, which is needed when a translation uses a new Chinese, Japanese or Korean character. A test reports missing ones.

## Licence

[MIT](LICENSE). The font data comes from [Montserrat](https://github.com/JulietaUla/Montserrat) and [Noto Sans](https://github.com/notofonts) under the SIL Open Font License, with the copyright notices of [Montserrat](third_party/montserrat/OFL.txt) and [Noto](third_party/noto/OFL.txt).
