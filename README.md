# ui-widgets-depot

Touch-friendly marine instruments and controls in C++20 for applications that draw with Vulkan and SDL2, such as the BBN chartplotter. It offers the instruments of [gtk-gauges](https://github.com/bareboat-necessities/gtk-gauges) without GTK, and buttons, menus, inputs, tabs and forms in an LVGL-like style. It is meant for small boards like the Raspberry Pi and for phones. The instruments speak the 24 languages of the chartplotter. It builds for Linux and Windows on amd64 and arm64, for Android, and as a library for iOS.

| | |
| --- | --- |
| ![Wind page](docs/wind-dusk.png) | ![Vessel page](docs/vessel-dusk.png) |
| ![Water page in the day theme](docs/water-day.png) | ![Motion page in the night theme](docs/motion-night.png) |

## Numeric instruments

`uwd::NumericDisplay` is the base widget for a single measurement. Supply values
in display units. The title, unit and value fit the available bounds. The
widget keeps zero distinct from missing data and marks estimated, stale and
invalid readings. `BearingDisplay` specializes just the number format for
courses and headings, rounding 359.6° to 000°.

```cpp
auto& speed = ui.add<uwd::NumericDisplay>("SOG", "kn", 1);
speed.set_bounds({8, 8, 180, 100});
speed.set_stale_timeout(std::chrono::seconds(5));
speed.set_value(6.4);
auto& heading = ui.add<uwd::BearingDisplay>("HDG", "°T");
heading.set_bounds({196, 8, 180, 100});
heading.set_reading({38, uwd::ReadingClock::now(), uwd::DataQuality::estimated});
```

Use `set_reading` for timestamped samples and `set_value(std::nullopt)`
on loss. Override `format_value` for another numeric convention. Run
`build/snapshot snapshots 810 360 dusk` to reproduce this example.

![Dusk numeric readouts with an estimated heading and missing water speed](docs/numeric-dusk.png)

## Build

You need CMake 3.22, a C++20 compiler, and the Vulkan and SDL2 development files. On Debian, Ubuntu and Raspberry Pi OS:

```sh
sudo apt install cmake g++ ninja-build libvulkan-dev libsdl2-dev
cmake -S . -B build -G Ninja
cmake --build build
./build/showcase
```

On Windows, install `sdl2`, `vulkan-headers` and `vulkan-loader` with vcpkg and pass its toolchain file to CMake.

In the showcase, swipe to change pages. Long-press an instrument to switch between the dusk, day and night themes. `--fullscreen` and `--ui-scale 1.5` suit small screens. It starts in the system's language, and `--language ja` picks another. `--page 5` starts with the controls, and `--keyboard` shows the on-screen keyboard without a touchscreen.

| Target | Contents | Needs |
| --- | --- | --- |
| `uwd::core` | Instruments, controls, layout, gestures, software renderer | Only the standard library |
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

## Controls

![The controls on a phone: a form, a number field with its keyboard, choices and a menu](docs/controls-phone.png)

| Class | LVGL | Purpose |
| --- | --- | --- |
| `Button` | `lv_button` | Plain, primary, danger and flat styles, with a tap and a long press |
| `Checkbox`, `Switch` | `lv_checkbox`, `lv_switch` | On or off |
| `ChoiceList` | several `lv_checkbox` | One of several options, or any number of them |
| `Dropdown` | `lv_dropdown` | One of several options in little space |
| `Menu` | `lv_menu` | Actions and submenus, opened next to a widget or at a point |
| `TextInput` | `lv_textarea` | A line of text or a password, with selection and clipboard |
| `HostInput`, `IPv4Input`, `PortInput` | `lv_textarea` | A host name or IP literal, an IPv4 address, or a port, each with a matching keyboard |
| `NumberInput` | `lv_spinbox` | A number with a range, a step and a unit, typed or stepped |
| `Keyboard` | `lv_keyboard` | Letters or digits on the screen, for systems without such a keyboard |
| `Tabs` | `lv_tabview` | Panels to tap or swipe through, with the bar at the top or bottom |
| `Form` | none | Labelled fields with validation |
| `Caption` | `lv_label` | A line of text |
| `Row`, `Column`, `Panel`, `ScrollView` | flex layout | Arrange any widgets, instruments included |

Unlike in LVGL, widgets are objects with typed setters, `std::function` callbacks and automatic lifetimes. There are no event codes, style objects or user data pointers.

```cpp
auto& tabs = ui.add<uwd::Tabs>();
auto& form = tabs.add_tab<uwd::Form>("Boat");
auto& name = form.add_field<uwd::TextInput>("Name");
auto& draft = form.add_field<uwd::NumberInput>("Draft", uwd::NumberInput::Options{
    .value = 1.8, .high = 12, .step = 0.1, .decimals = 1, .unit = "m"});
form.set_validator(name, [&] { return uwd::Label(name.text().empty() ? "Enter a name" : ""); });
form.add<uwd::Button>("Save", uwd::Button::Style::primary).on_tap = [&] { form.submit(); };
form.on_submit = [&] { save(name.text(), draft.value()); };  // Only when every visible field is valid.

auto& gauges = tabs.add_tab<uwd::Grid>("Gauges");
gauges.add<uwd::CompassGauge>();

ui.add<uwd::Keyboard>();  // Appears while a field needs it. Leave it out on phones.
```

- Rows are 48 units high, enough for a fingertip. A touch counts when the finger lifts from the control, however long it lasted and also if it slipped a little, because boats move. A drag scrolls or turns the page instead.
- The Tab key, arrows, Enter, the space bar and Escape reach everything without a touchscreen. `ui.focus()` moves the focus from code.
- Setting a value does not call `on_change`. Only the user's actions do. `Tabs::set_tab()` and `Pages::set_page()` do call it.
- A callback may remove its own widget, so `on_submit` can close its form.
- A form does not check fields that are hidden, so ignore their values.
- The controls show only your texts, so there is nothing to translate in them. `Keyboard::set_letters()` takes other alphabets than QWERTY.
- Input methods that compose characters, as for Chinese and Japanese, deliver only the finished text.

[`examples/controls_demo.cpp`](examples/controls_demo.cpp) shows how to combine the controls.

### Network fields

Include `<uwd/controls/network_input.hpp>` or `<uwd/uwd.hpp>`. Each field
keeps the editable text, including incomplete values. Validate on submission
and supply error messages in the application's language.

```cpp
auto& host = form.add_field<uwd::HostInput>("Server", "printer.local");
auto& port = form.add_field<uwd::PortInput>("Port", "8080");
form.set_validator(host, [&] { return uwd::Label(host.valid() ? "" : "Check the server name or address"); });
form.set_validator(port, [&] { return uwd::Label(port.value() ? "" : "Enter a port from 1 to 65535"); });
```

`HostInput` accepts local names (including underscores), dotted IPv4 and
bracketed IPv6 such as `[::1]`. Names allow up to 63 ASCII characters per
label and 253 in total, with no trailing dot or hyphen at either end of a
label. The symbol keys include brackets and a colon.
`HostInput::valid_server()` checks the same syntax with an optional port.
For a field limited to four decimal octets, use `IPv4Input` and its digit
and dot keypad. `PortInput::value()` returns an optional 16-bit port. These
checks are local and do not query DNS or connect to a server.

## Marine icons

[128 OpenBridge symbols](include/uwd/icon.hpp) cover chart controls, instruments and onboard systems. The gallery groups them by use.

![Day, dusk and night colors with anchor sizes from 16 to 96 pixels](docs/icon-themes.png)

Buttons follow the active theme automatically. In a custom widget, use `frame.theme.text` for ordinary symbols and roles such as `frame.theme.port`, `frame.theme.starboard` and `frame.theme.red` for status colors. A fixed RGB tint stays the same across themes.

| Group | Examples from `uwd::Icon` |
| --- | --- |
| Waypoints and GPS | `waypoint_add_iec`, `waypoint_edit_iec`, `waypoint_next_iec`, `sensor_gps_full` |
| Alarms and rescue | `alarm_general`, `alarm_fire`, `alarm_aground`, `mob` (alias of `alarm_pob`) |
| AIS | `ais_target_activated_iec`, `ais_target_dangerous_iec`, `ais_aton_virtual_iec` |
| Weather and instruments | `weather`, `fog`, `wind_true_5`, `wind_apparent_5`, `engine`, `diesel_engine` |
| Autopilot | `command_autopilot`, `command_auto_track`, `manual` |
| Navigation lights | `light_lantern_port`, `light_lantern_stbd`, `light_aol` |
| Bilge and tanks | `bilge`, `pump_static_horizontal`, `tank`, `energy_fuel`, `energy_oil`, `sensor_water_drop_google` |

![OpenBridge symbols rendered by uwd](docs/openbridge.png)

```cpp
auto& route = ui.add<uwd::Button>("Route");
route.set_bounds({0, 0, 144, 48});
route.set_icon(uwd::Icon::route_planning);

auto& anchor = ui.add<uwd::Button>();
anchor.set_bounds({152, 0, 48, 48});
anchor.set_icon(uwd::Icon::anchorwatch);

// In a custom widget's draw(uwd::Frame& frame)
frame.paint.icon(uwd::Icon::depth, {12, 12, 32, 32}, frame.theme.text);
```

Buttons use the label color and place the icon before the label, including in right-to-left layouts. Empty labels center the symbol. Pass `Icon::none` to clear it. The painter fits the square SVG viewport inside the given rectangle. Use 16–96 framebuffer pixels for typical controls. Supply color and context for state indicators such as dangerous AIS targets.

Each icon uses one glyph quad in the built-in atlas. The 128 symbols add 512 KiB to the atlas and need no runtime assets. A custom font atlas without these fields skips icons. The fields preserve the SVG silhouettes at UI sizes. They do not reproduce multicolor artwork or provide unlimited vector zoom.

To regenerate, install CairoSVG, Pillow, NumPy and SciPy, then run from the repository root with npm available.

```sh
work=$(mktemp -d)
(cd "$work" && npm pack --ignore-scripts @oicl/openbridge-webcomponents@1.0.1 && tar xzf ./*.tgz)
python3 tools/bake_icons.py "$work/package"
```

## Phones

`Sdl2Input` opens the system's keyboard for a text field and closes it again. Android's back button first closes an open menu. Three things are up to the application:

- **Size.** Android measures windows in pixels, so pass `sdl2_display_scale(window)` as the scale of `fit_window()`.
- **Edges.** `ui.set_insets()` keeps widgets off notches and system bars. SDL2 does not report these, so ask the system.
- **Background.** Android takes the Vulkan surface away while the app is in the background. Create a new one after `SDL_APP_DIDENTERFOREGROUND`, as the showcase does.

[`examples/android`](examples/android) builds the showcase as an app for arm64 and amd64, from Android 7. You need the Android SDK, JDK 17 and Gradle 8.9 or a later 8:

```sh
git clone --depth 1 --branch release-2.32.10 https://github.com/libsdl-org/SDL examples/android/SDL
gradle -p examples/android assembleDebug
adb install examples/android/app/build/outputs/apk/debug/app-debug.apk
```

For iOS, build the libraries with `-DCMAKE_SYSTEM_NAME=iOS -DCMAKE_OSX_DEPLOYMENT_TARGET=16.3` and link them into your app with SDL2 and MoltenVK. There is no example app for iOS, and nothing has run on an iPhone yet.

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
- Native speakers have not reviewed the translations yet. Corrections to [`messages_basic.inc`](src/text/messages_basic.inc) and [`messages_marine.inc`](src/text/messages_marine.inc) in `src/text` are welcome.

## Cost

The showcase at 1024×600, with 31 instruments on five pages and a page of controls:

| | |
| --- | --- |
| Heap for all instruments, controls, history and the draw list | 197 KiB |
| Vulkan memory, including the font | about 2.5 MiB with two frames in flight |
| Draw calls for a page | 1 for instruments, about 10 for controls |
| CPU time to record a page | 0.01 to 0.1 ms |
| Heap allocations per frame once running | None, which a test enforces |

These come from an x86-64 machine with a software Vulkan driver. **It has not been measured on a Raspberry Pi yet.** Run `./build/benchmark` there for CPU time and heap. Chart history takes 16 bytes per sample.

Every shape is one quad whose edges the fragment shader smooths, so the widgets look the same with or without multisampling. The font is a distance field that stays sharp at any size. With the characters of all languages and the marine icons it takes 2.4 MiB in the program and again in Vulkan memory.

## Differences from gtk-gauges

- The namespace is `uwd`. Class and setter names are mostly unchanged.
- Widgets belong to a `Ui` or `Container` and are made with `add<T>()`.
- `Theme` replaces `GaugeTheme`, and there is no `RefreshScheduler`: the application's loop does that work.
- The font is built in. It has the scripts of the [languages](#languages) above and no others.
- Screen readers get no information. `Widget::readout()` returns the text an application could pass on.

## Development

| Directory in `src/` | Contents |
| --- | --- |
| `text` | Fonts, shaping, languages and translations |
| `graphics` | The painter and the software renderer |
| `ui` | The widget tree, gestures, focus and scheduling |
| `layout` | Grids, pages, rows, columns and scrolling |
| `controls` | Buttons, inputs, menus, tabs and forms |
| `instruments` | Gauges and charts |
| `vulkan`, `sdl2` | One library each |

```sh
ctest --test-dir build --output-on-failure
./build/snapshot some-directory      # Every page as a PNG, without a GPU.
./build/snapshot some-directory ar   # The same in Arabic.
./build/snapshot some-directory 390 760 2   # As on a phone.
python3 tools/compile_shaders.py     # After changing shaders/.
```

The tests compare Vulkan's output with the software renderer and run the validation layer when it is installed. `tools/bake_font.py` regenerates the font, which is needed when a translation uses a new Chinese, Japanese or Korean character. A test reports missing ones.

`tools/sanitize.sh` builds the tests with a sanitizer and runs them, on Linux with Clang and GCC. CI does the same for every pull request.

```sh
tools/sanitize.sh address     # Use after free, out of bounds, leaks, invalid iterators.
tools/sanitize.sh undefined   # Null and misaligned pointers, overflows, casts.
tools/sanitize.sh leak        # Leaks alone.
tools/sanitize.sh thread      # Data races between widget trees on different threads.
tools/sanitize.sh memory      # Uninitialized reads. Builds an instrumented libc++ first.
```

After the tests, `build-sanitize/address/tests/uwd_random_test 1000 500` tries 500 more random widget trees, starting with seed 1000.

## Licence

[MIT](LICENSE). The font data comes from [Montserrat](https://github.com/JulietaUla/Montserrat) and [Noto Sans](https://github.com/notofonts) under the SIL Open Font License, with the copyright notices of [Montserrat](third_party/montserrat/OFL.txt) and [Noto](third_party/noto/OFL.txt).

The [OpenBridge icon data](third_party/openbridge/OpenBridge.txt) comes from @oicl/openbridge-webcomponents 1.0.1 under [Apache 2.0](third_party/openbridge/Apache-2.0.txt).
