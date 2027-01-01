// Copyright (c) 2026 Mikhail Grushinskiy

// Ownership, removal and borrowed memory. The checks are only half of it:
// tools/sanitize.sh finds any access that these cases make to memory that is
// gone, never written or never freed.

#include "test.hpp"
#include "uwd/software_renderer.hpp"
#include "uwd/uwd.hpp"

#include <algorithm>
#include <cmath>
#include <limits>
#include <memory>
#include <string>
#include <utility>
#include <vector>

using namespace uwd;
using namespace std::chrono_literals;

namespace {

const TimePoint t0 = TimePoint{} + 1000s;
// Too long for the places inside a std::string or a std::function, so that it has memory of its own.
const std::string long_text = "a text that is too long to be stored in place";

Point middle(const Widget& widget) {
  const auto& area = widget.bounds();
  return {area.x + area.width / 2, area.y + area.height / 2};
}

struct Screen {
  Ui ui;
  TimePoint now = t0;
  Screen() { ui.set_viewport(400, 600); }
  void wait(Duration time) { ui.update(now += time); }
  void down(Point at) { ui.pointer_down(1, at, now); }
  void up(Point at) { ui.pointer_up(1, at, now); }
  void tap(Point at, Duration held = 50ms) {
    wait(1s); // Not a double tap.
    down(at);
    wait(held);
    up(at);
    wait(16ms);
  }
  void tap(const Widget& widget, Duration held = 50ms) { tap(middle(widget), held); }
};

// Counts how many exist.
class Counted : public Widget {
public:
  Counted() { ++alive; }
  ~Counted() override { --alive; }
  static inline int alive = 0;

protected:
  void draw(Frame& frame) override { frame.paint.box(bounds(), 0, frame.theme.panel); }
};

void containers_own_their_children() {
  {
    Ui ui;
    ui.set_viewport(400, 600);
    auto& column = ui.add<Column>();
    auto& first = column.add<Counted>();
    column.add<Panel>("Panel").add<Counted>();
    ui.add<Tabs>().add_tab<Counted>("Tab");
    ui.add<Form>().add_field<Counted>("Field");
    ui.adopt(std::make_unique<Counted>());
    CHECK(Counted::alive == 5);
    ui.update(t0);

    column.remove(first); // Dropping the result destroys the widget.
    CHECK(Counted::alive == 4);
    {
      auto kept = ui.remove(column);
      CHECK(kept.get() == &column && !column.parent() && !column.ui() && Counted::alive == 4);
    }
    CHECK(Counted::alive == 3);

    // A stranger stays where it is.
    Ui other;
    auto& stranger = other.add<Counted>();
    CHECK(!ui.remove(stranger) && stranger.parent() == &other && Counted::alive == 4);
  }
  CHECK(Counted::alive == 0);

  // As deep as nobody nests them.
  Ui deep;
  Container* inner = &deep;
  for (int i = 0; i < 500; ++i) inner = &inner->add<Column>();
  inner->add<Counted>();
  deep.set_viewport(400, 600);
  deep.update(t0);
}

std::vector<std::unique_ptr<Widget>> one_of_each() {
  std::vector<std::unique_ptr<Widget>> widgets;
  const auto add = [&](auto widget) { widgets.push_back(std::move(widget)); };
  add(std::make_unique<Button>("Button"));
  add(std::make_unique<Checkbox>("Checkbox"));
  add(std::make_unique<Switch>("Switch"));
  add(std::make_unique<ChoiceList>(std::vector<Label>{"One", "Two"}));
  add(std::make_unique<Dropdown>(std::vector<Label>{"One", "Two"}));
  add(std::make_unique<TextInput>("Text"));
  add(std::make_unique<NumberInput>());
  add(std::make_unique<Caption>("Caption"));
  add(std::make_unique<Menu>(std::vector<MenuItem>{{.text = "Item"}}));
  add(std::make_unique<Keyboard>());
  add(std::make_unique<CompassGauge>());
  add(std::make_unique<WindInstrumentPanel>());
  add(std::make_unique<MotionChart>(MotionChart::Motion::heave));
  const auto fill = [](Container& container) { container.add<TextInput>("Inside"), container.add<Button>("Inside"); };
  auto column = std::make_unique<Column>();
  fill(*column);
  add(std::move(column));
  auto view = std::make_unique<ScrollView>();
  for (int i = 0; i < 9; ++i) fill(*view);
  add(std::move(view));
  auto grid = std::make_unique<Grid>();
  fill(*grid);
  add(std::move(grid));
  auto pages = std::make_unique<Pages>();
  fill(*pages);
  add(std::move(pages));
  auto tabs = std::make_unique<Tabs>();
  fill(tabs->add_tab("One"));
  fill(tabs->add_tab("Two"));
  add(std::move(tabs));
  auto form = std::make_unique<Form>();
  form->add_field<TextInput>("Name");
  form->add_field<NumberInput>("Number");
  add(std::move(form));
  return widgets;
}

// Removes each kind of widget in the middle of each kind of input, uses it
// without its Ui and after the end of that Ui, and then in another one.
void widgets_move_between_trees() {
  const auto kinds = one_of_each().size();
  for (std::size_t kind = 0; kind < kinds; ++kind) {
    for (int state = 0; state < 7; ++state) {
      auto screen = std::make_unique<Screen>();
      auto& widget = *one_of_each().at(kind).release();
      screen->ui.adopt(std::unique_ptr<Widget>(&widget));
      widget.set_bounds({50, 50, 300, 400});
      screen->ui.add<Keyboard>();
      if (auto* menu = dynamic_cast<Menu*>(&widget)) menu->open(Point{100, 100});
      screen->wait(16ms);
      const Point at = middle(widget);
      switch (state) {
        case 0: break;
        case 1: screen->ui.hover(at); break;
        case 2: screen->down(at); break;
        case 3: screen->down(at), screen->wait(600ms), screen->wait(100ms); break; // Holds it.
        case 4:
          screen->down(at);
          screen->ui.pointer_move(1, {at.x + 30, at.y + 5}, screen->now += 16ms);
          break;
        case 5:
          screen->down(at);
          screen->ui.pointer_down(2, {at.x + 40, at.y}, screen->now);
          screen->ui.pointer_move(2, {at.x + 60, at.y}, screen->now += 16ms);
          break;
        default: // The keyboard focus, or an open menu.
          screen->ui.key(Key::tab);
          screen->ui.text("x");
          screen->tap(at);
      }
      auto kept = screen->ui.remove(widget);
      CHECK(kept && !widget.ui() && !widget.parent());
      // The rest of the input finds nothing.
      screen->wait(16ms);
      screen->ui.pointer_move(1, {at.x + 60, at.y + 30}, screen->now += 16ms);
      screen->ui.pointer_up(2, at, screen->now);
      screen->up(at);
      screen->ui.key(Key::enter);
      screen->ui.text("y");
      screen->ui.hover(at);
      screen->wait(1s);

      const auto change = [&] {
        widget.set_visible(false);
        widget.set_visible(true);
        widget.set_theme(std::make_shared<const Theme>(Theme::night()));
        widget.set_bounds({10, 10, 200, 300});
        widget.invalidate();
        if (auto* control = dynamic_cast<Control*>(&widget)) control->set_enabled(false), control->set_enabled(true);
        if (auto* menu = dynamic_cast<Menu*>(&widget)) menu->close(), menu->open(Point{});
        if (auto* pages = dynamic_cast<Pages*>(&widget)) pages->set_page(1);
        if (auto* tabs = dynamic_cast<Tabs*>(&widget)) tabs->set_tab(1);
        if (auto* form = dynamic_cast<Form*>(&widget)) CHECK(form->submit());
      };
      change();
      screen.reset();
      change();

      Screen other;
      other.ui.adopt(std::move(kept));
      if (auto* menu = dynamic_cast<Menu*>(&widget)) menu->open(Point{100, 100});
      CHECK(widget.ui() == &other.ui);
      other.wait(16ms);
      other.tap(middle(widget));
      other.ui.key(Key::tab);
      other.wait(16ms);
    }
  }
}

// The callbacks that no other test uses for this.
void callbacks_destroy_their_widgets() {
  int calls = 0;
  Screen screen;
  auto& ui = screen.ui;
  // Keeps a capture in memory of the callback itself, and reads it at the end.
  const auto destroy = [&](Widget& widget) {
    return [&calls, &widget, note = long_text](auto&&...) {
      widget.parent()->remove(widget);
      calls += note == long_text;
    };
  };
  const auto expect = [&](int count) {
    screen.wait(16ms);
    CHECK(calls == count && ui.children().empty());
    calls = 0;
  };
  {
    auto& box = ui.add<Column>().add<Checkbox>("Checkbox");
    box.on_change = destroy(*box.parent());
    screen.tap(box);
    expect(1);
  }
  {
    auto& list = ui.add<Column>().add<ChoiceList>(std::vector<Label>{"One", "Two"});
    list.on_change = destroy(*list.parent());
    screen.tap(list);
    expect(1);
  }
  {
    auto& dropdown = ui.add<Dropdown>(std::vector<Label>{"One", "Two"});
    dropdown.on_change = destroy(dropdown);
    ui.focus(&dropdown);
    ui.key(Key::down);
    expect(1);
  }
  {
    auto& input = ui.add<Column>().add<TextInput>();
    input.on_change = destroy(*input.parent());
    ui.focus(&input);
    ui.text("x");
    expect(1);
  }
  {
    auto& input = ui.add<TextInput>();
    input.on_submit = destroy(input);
    ui.focus(&input);
    ui.key(Key::enter);
    expect(1);
  }
  {
    // While its button repeats, and by the loss of the focus.
    auto& number = ui.add<Column>().add<NumberInput>(NumberInput::Options{.value = 50});
    number.on_change = [&, remove = destroy(*number.parent())](double value) { if (value >= 53) remove(); };
    screen.wait(16ms);
    const Point more{number.bounds().right() - 10, number.bounds().y + 10};
    screen.down(more);
    for (int i = 0; i < 20; ++i) screen.wait(100ms);
    screen.up(more);
    expect(1);
  }
  for (const bool by_key : {false, true}) {
    auto& column = ui.add<Column>();
    auto& number = column.add<NumberInput>();
    auto& next = column.add<TextInput>(); // Goes as well, just before it gets the focus.
    number.on_change = destroy(column);
    screen.tap(number);
    ui.text("7");
    if (by_key) ui.key(Key::tab);
    else screen.tap(next);
    expect(1);
    CHECK(!ui.focused());
  }
  {
    auto& menu = ui.add<Menu>(std::vector<MenuItem>{{.text = "Item"}});
    menu.on_close = destroy(menu);
    menu.open(Point{100, 100});
    screen.wait(16ms);
    ui.key(Key::escape);
    expect(1);
  }
  for (const bool swipe : {false, true}) {
    auto& pages = ui.add<Pages>();
    pages.add<Counted>(), pages.add<Counted>();
    pages.on_change = destroy(pages);
    screen.wait(16ms);
    if (swipe) {
      screen.down({300, 100});
      for (float x = 280; x > 60; x -= 20) ui.pointer_move(1, {x, 100}, screen.now += 16ms);
      screen.up({60, 100});
    } else {
      screen.tap({300, pages.bounds().bottom() - 10});
    }
    expect(1);
  }
  {
    auto& tabs = ui.add<Tabs>();
    tabs.add_tab("One"), tabs.add_tab("Two");
    tabs.on_change = destroy(tabs);
    screen.tap({300, 20});
    expect(1);
  }
  CHECK(Counted::alive == 0);
}

// Callbacks of the focus come in the middle of other work.
void focus_callbacks_destroy_widgets() {
  for (int kind = 0; kind < 4; ++kind) {
    Screen screen;
    auto& ui = screen.ui;
    auto& input = ui.add<Column>().add<TextInput>();
    if (kind == 0) { // A menu, when it gives the focus back.
      auto& menu = ui.add<Menu>(std::vector<MenuItem>{{.text = "Item"}});
      ui.key(Key::tab);
      menu.open(Point{100, 100});
      ui.on_text_focus = [&] { ui.remove(menu); };
      ui.key(Key::escape);
      CHECK(ui.focused() == &input && ui.children().size() == 1);
    } else if (kind == 1) { // The container that is removing the field.
      ui.focus(&input);
      ui.on_text_focus = [&] { ui.remove(*ui.children().front()); };
      input.parent()->remove(input);
      CHECK(ui.children().empty());
    } else { // A form that is about to submit, through the Ui or a field of its own.
      auto& form = ui.add<Form>();
      auto& number = form.add_field<NumberInput>("Number");
      bool submitted = false;
      form.on_submit = [&] { submitted = true; };
      ui.focus(&number);
      ui.text("7");
      if (kind == 2) ui.on_text_focus = [&] { ui.remove(form); };
      else number.on_change = [&](double) { ui.remove(form); };
      CHECK(!form.submit() && !submitted && ui.children().size() == 1);
    }
  }
}

void validators_change_their_form() {
  for (int kind = 0; kind < 5; ++kind) {
    Screen screen;
    auto& ui = screen.ui;
    auto& form = ui.add<Form>();
    auto &first = form.add_field<TextInput>("First"), &second = form.add_field<TextInput>("Second"), &third = form.add_field<TextInput>("Third");
    bool submitted = false, checked = false;
    form.on_submit = [&] { submitted = true; };
    form.set_validator(first, [] { return Label("Wrong"); });
    form.set_validator(second, [&, kind] {
      if (kind == 0) first.parent()->remove(first);
      if (kind == 1) form.remove(*first.parent());
      if (kind == 2) form.remove(*second.parent());
      if (kind == 3) form.remove(*third.parent());
      if (kind == 4) ui.remove(form);
      return Label();
    });
    form.set_validator(third, [&] { checked = true; return Label(); });
    const bool passes = kind < 2; // Without the first field nothing is wrong.
    CHECK(form.submit() == passes && submitted == passes && checked == (kind < 3));
    CHECK(kind == 4 ? ui.children().empty() : passes || ui.focused() == &first);
  }
}

// A child that takes the panel with it when the panel claims a long press.
class Fragile : public Counted {
protected:
  bool on_gesture(const Gesture& gesture) override {
    if (gesture.kind != Gesture::Kind::cancel) return false;
    parent()->parent()->remove(*parent());
    return true;
  }
};

void long_presses_end_with_their_widget() {
  Screen screen;
  auto& column = screen.ui.add<Column>();
  auto& child = column.add<Fragile>();
  column.on_long_press = [] {};
  screen.wait(16ms);
  screen.down(middle(child));
  for (int i = 0; i < 20; ++i) screen.wait(100ms);
  CHECK(screen.ui.children().empty());
}

// A callback may replace or clear itself while it runs.
void callbacks_replace_themselves() {
  Screen screen;
  auto& button = screen.ui.add<Button>("Button");
  std::string result;
  button.on_tap = [&, note = long_text] {
    button.on_tap = nullptr;
    result = note;
  };
  screen.tap(button);
  CHECK(result == long_text && !button.on_tap);

  auto& input = screen.ui.add<TextInput>(long_text);
  input.on_change = [&, note = long_text](std::string_view text) {
    input.on_change = nullptr;
    input.set_text("short"); // The old text was in memory that is free now.
    result = std::string(text) + note;
  };
  screen.ui.focus(&input);
  screen.ui.text("!");
  CHECK(result == long_text + "!" + long_text && input.text() == "short");

  auto& menu = screen.ui.add<Menu>();
  menu.set_items({{.text = "Item", .action = [&, note = long_text] {
    menu.set_items({});
    result = note;
  }}});
  menu.open(Point{100, 100});
  screen.ui.key(Key::down);
  screen.ui.key(Key::enter);
  CHECK(result == long_text && menu.items().empty());
}

// Widgets given their own contents.
void contents_may_overlap() {
  Screen screen;
  auto& input = screen.ui.add<TextInput>(long_text);
  input.set_text(input.text().substr(2));
  CHECK(input.text() == long_text.substr(2));
  screen.ui.focus(&input);
  screen.ui.key(Key::select_all);
  screen.ui.text(screen.ui.text_request()->selected);
  CHECK(input.text() == long_text.substr(2));
  screen.ui.key(Key::home);
  screen.ui.text(input.text());
  CHECK(input.text() == long_text.substr(2) + long_text.substr(2));

  auto& menu = screen.ui.add<Menu>();
  menu.set_items({{.text = "More", .submenu = {{.text = Label(long_text)}, {.text = "Two"}}}});
  menu.set_items(menu.items().front().submenu);
  CHECK(menu.items().size() == 2);

  Text text("abc");
  text.add(text).add(text.view().substr(1));
  CHECK(text.view() == "abcabcbcabc");
}

// Arguments may go as soon as a call returns.
void arguments_are_copied() {
  Screen screen;
  auto& column = screen.ui.add<Column>();
  auto name = std::make_unique<std::string>(long_text);
  const std::string_view view = *name;
  auto& button = column.add<Button>(view);
  auto& input = column.add<TextInput>(view);
  auto& empty = column.add<TextInput>();
  empty.set_placeholder(view);
  auto& depth = column.add<EnvironmentalGauge>(EnvironmentalMetric::pressure);
  depth.set_tide_datum(view);
  auto& clock = column.add<ClockGauge>();
  clock.set_time(1h, view);
  auto theme = std::make_shared<Theme>(Theme::day());
  const std::weak_ptr<const Theme> watch = theme;
  button.set_theme(theme);
  screen.ui.set_theme(*theme);
  theme.reset();
  name.reset();
  screen.wait(16ms);
  CHECK(button.readout() == long_text && input.text() == long_text && empty.readout() == long_text);
  CHECK(!watch.expired());
  column.remove(button);
  CHECK(watch.expired());
}

// A new widget may get the address of an old one, but none of its settings.
void layouts_forget_removed_widgets() {
  Ui ui;
  ui.set_viewport(400, 200);
  auto& grid = ui.add<Grid>(2);
  grid.set_gap(0), grid.set_padding(0);
  auto& wide = grid.add<Counted>();
  grid.set_span(wide, 2);
  CHECK(wide.bounds().width == 400);
  grid.adopt(grid.remove(wide));
  grid.add<Counted>();
  CHECK(wide.bounds().width == 200);

  auto& row = ui.add<Row>();
  row.set_gap(0), row.set_padding(0);
  auto& narrow = row.add<Counted>();
  row.add<Counted>();
  row.set_size(narrow, 50);
  CHECK(narrow.bounds().width == 50);
  auto kept = row.remove(narrow);
  row.adopt(std::move(kept));
  CHECK(narrow.bounds().width == 200);
}

// Views without a terminator, in memory of exactly their size.
void text_ends_where_it_says() {
  const std::string samples[]{"", "a", "é", "日本", "سلام", "سلا", "🙂", "a\u200f", "{0}", "{"};
  Screen screen;
  auto& input = screen.ui.add<TextInput>();
  auto& caption = screen.ui.add<Caption>();
  screen.ui.focus(&input);
  for (const auto& sample : samples) {
    for (std::size_t size = 0; size <= sample.size(); ++size) { // Also in the middle of a character.
      const std::vector<char> exact(sample.begin(), sample.begin() + static_cast<std::ptrdiff_t>(size));
      const std::string_view view(exact.data(), exact.size());
      std::size_t count = 0;
      for (auto rest = view; !rest.empty(); ++count) next_character(rest);
      CHECK(count <= size);
      CHECK(std::isfinite(text_width(default_font(), default_font().bold, view, 20, Language::ar)));
      CHECK(Text(view).view() == view);
      caption.set_text(view);
      input.set_text(view);
      screen.ui.text(view);
      screen.ui.key(Key::left);
      screen.ui.key(Key::backspace);
      screen.wait(16ms);
    }
  }
  // Every length around the capacity, for characters of every size.
  for (const std::string_view character : {"a", "é", "日", "🙂"}) {
    for (std::size_t lead = 0; lead < 5; ++lead) {
      Text full(std::string(lead, '-'));
      for (int i = 0; i < 300; ++i) full.add(character);
      CHECK(full.view().size() <= Text::capacity && (full.view().size() - lead) % character.size() == 0);
      CHECK(full.view().size() + character.size() > Text::capacity);
    }
  }
}

// Pixels of exactly the size of the target.
void drawing_stays_inside_the_target() {
  Screen screen;
  auto& form = screen.ui.add<Form>();
  form.add_field<TextInput>("Name", long_text);
  form.add<CompassGauge>().set_heading_deg(10);
  form.add<MotionChart>(MotionChart::Motion::yaw).append_sample(t0, 1);
  screen.wait(16ms);
  const auto list = screen.ui.draw_list(); // A copy, which needs neither the widgets nor the Ui.
  screen.ui.remove(form);
  screen.wait(16ms);
  CHECK(list.primitives().size() > screen.ui.draw_list().primitives().size());
  struct Target {
    int width, height, padding;
  };
  for (const auto& [width, height, padding] : {Target{400, 600, 0}, Target{400, 600, 12}, Target{64, 64, 0}, Target{1, 1, 0},
                                               Target{1000, 20, 0}, Target{7, 0, 0}}) {
    const auto stride = static_cast<std::size_t>(width * 4 + padding);
    // The last row has no padding.
    const auto size = height > 0 ? stride * static_cast<std::size_t>(height) - static_cast<std::size_t>(padding) : 0;
    std::vector<std::uint8_t> pixels(size, 7);
    render_software(list, default_font(), {pixels.data(), width, height, stride});
    bool kept = true;
    for (int y = 0; y + 1 < height; ++y)
      for (int x = 0; x < padding; ++x) kept &= pixels[static_cast<std::size_t>(y) * stride + static_cast<std::size_t>(width * 4 + x)] == 7;
    CHECK(kept);
  }
}

// Numbers that have no place on a dial, a screen or a clock.
void extreme_numbers() {
  using Limits = std::numeric_limits<double>;
  const double values[]{Limits::quiet_NaN(), Limits::infinity(), -Limits::infinity(), Limits::max(), Limits::lowest(),
                        Limits::denorm_min(), 1e300, 1e39, -1e19, 1e10, -0.0};
  Ui ui;
  auto& grid = ui.add<Grid>();
  auto& speed = grid.add<WindSpeedGauge>();
  auto& wind = grid.add<WindAngleGauge>();
  auto& compass = grid.add<CompassGauge>();
  auto& heel = grid.add<HeelGauge>();
  auto& engine = grid.add<EngineGauge>(EngineGauge::Instrument::rpm);
  auto& tanks = grid.add<TankLevelsGauge>();
  tanks.set_tanks({{"Fuel", 50}});
  auto& horizon = grid.add<ArtificialHorizonGauge>();
  auto& waves = grid.add<WaveDirectionGauge>();
  auto& turn = grid.add<RateOfTurnGauge>();
  auto& moon = grid.add<MoonPhaseGauge>();
  auto& current = grid.add<CurrentGauge>();
  auto& depth = grid.add<EnvironmentalGauge>(EnvironmentalMetric::pressure);
  auto& chart = grid.add<MotionChart>(MotionChart::Motion::yaw);
  auto& history = grid.add<EnvironmentalChart>(EnvironmentalMetric::pressure);
  chart.set_interaction_enabled(true);
  auto& number = grid.add<NumberInput>(NumberInput::Options{.low = -1e9, .high = 1e9, .decimals = 6});
  auto& view = grid.add<ScrollView>();
  for (int i = 0; i < 9; ++i) view.add<Button>("Button");
  auto now = t0;
  std::vector<std::uint8_t> pixels(300 * 200 * 4);
  for (const double value : values) {
    const auto small = static_cast<float>(std::clamp(value, -3e38, 3e38)); // Keeps a NaN.
    ui.set_viewport(300, 200);
    speed.set_speed_kn(value), speed.set_range(value, 0);
    wind.set_angle_deg(value), wind.set_speed_kn(value);
    compass.set_heading_deg(value);
    heel.set_angle_deg(value), heel.set_limit_deg(value);
    engine.set_reading(value);
    tanks.set_level(0, Reading<double>::measured(value));
    tanks.set_level(99, Reading<double>::measured(value));
    horizon.set_attitude({value, value, value});
    waves.set_direction_deg(value, value);
    turn.set_rate_deg_per_min(value), turn.set_limit_deg_per_min(value);
    moon.set_phase(value);
    current.set_current(value, value);
    depth.set_reading(value);
    chart.append_sample(now, value);
    chart.zoom_view(value, value), chart.pan_view(value);
    chart.set_window(TimeSeriesChart::Seconds(value)), chart.set_vertical_range(value, 1);
    chart.set_forecast(now, TimeSeriesChart::Seconds(value), {{now + 1s, value}});
    history.append_observation(TimeSeriesChart::WallTime::max(), value);
    history.append_observation(TimeSeriesChart::WallTime::min(), value);
    number.set_value(value), number.set_range(value, value), number.set_range(-1e9, 1e9);
    view.scroll_to(small);
    grid.set_gap(small), grid.set_gap(1), grid.set_padding(small), grid.set_padding(1);
    ui.update(now += 16ms);
    render_software(ui.draw_list(), default_font(), {pixels.data(), 300, 200, 300 * 4});

    const Point far{small, small};
    ui.pointer_down(1, {150, 100}, now);
    ui.pointer_move(1, far, now += 1ms);
    ui.pointer_down(2, far, now);
    ui.pointer_up(1, far, now);
    ui.pointer_up(2, far, now);
    ui.hover(far);
    ui.wheel({150, 100}, far);
    ui.set_insets({small, small, small, small});
    ui.set_insets({});
    ui.set_viewport(300, 200, small);
    ui.set_viewport(small, 200);
    ui.update(now += 16ms);
    const Text text = uwd::number(value, 2);
    CHECK(!text.empty());
  }
}

} // namespace

int main() {
  containers_own_their_children();
  widgets_move_between_trees();
  callbacks_destroy_their_widgets();
  focus_callbacks_destroy_widgets();
  validators_change_their_form();
  long_presses_end_with_their_widget();
  callbacks_replace_themselves();
  contents_may_overlap();
  arguments_are_copied();
  layouts_forget_removed_widgets();
  text_ends_where_it_says();
  drawing_stays_inside_the_target();
  extreme_numbers();
  CHECK(Counted::alive == 0);
  return test::result();
}
