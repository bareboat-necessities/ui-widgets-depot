// Copyright (c) 2026 Mikhail Grushinskiy

// Buttons, choices, menus, inputs, tabs, forms and the layouts around them.

#include "test.hpp"
#include "uwd/uwd.hpp"

#include <algorithm>
#include <string>
#include <utility>

using namespace uwd;
using namespace std::chrono_literals;

namespace {

// A Ui with a finger and a clock.
struct Screen {
  Ui ui;
  TimePoint now = TimePoint{} + 1000s;

  explicit Screen(float width = 400, float height = 600) {
    ui.set_viewport(width, height);
  }
  void wait(Duration time) { ui.update(now += time); }
  void settle() {
    for (int i = 0; i < 300; ++i) wait(16ms);
  }
  void down(Point at, std::int64_t id = 1) { ui.pointer_down(id, at, now); }
  void up(Point at, std::int64_t id = 1) { ui.pointer_up(id, at, now); }
  void tap(Point at, Duration held = 50ms) {
    wait(0ms);
    down(at);
    wait(held);
    up(at);
    wait(16ms);
  }
  void tap(const Widget& widget, Duration held = 50ms) { tap(middle(widget), held); }
  void drag(Point from, Point to) {
    down(from);
    for (int i = 1; i <= 10; ++i) {
      now += 16ms;
      const float t = static_cast<float>(i) / 10;
      ui.pointer_move(1, {std::lerp(from.x, to.x, t), std::lerp(from.y, to.y, t)}, now);
      ui.update(now);
    }
    wait(200ms); // No flick.
    up(to);
  }
  static Point middle(const Widget& widget) {
    const auto& area = widget.bounds();
    return {area.x + area.width / 2, area.y + area.height / 2};
  }
};

void buttons() {
  Screen screen;
  auto& column = screen.ui.add<Column>();
  auto &button = column.add<Button>("Save"), &other = column.add<Button>("Other");
  int taps = 0, holds = 0;
  button.on_tap = [&] { ++taps; };
  screen.tap(button);
  CHECK(taps == 1 && button.readout() == "Save");
  // Quick taps all count, and so does a slow one.
  screen.tap(button, 10ms);
  screen.tap(button, 10ms);
  CHECK(taps == 3);
  screen.tap(button, 900ms);
  CHECK(taps == 4);
  // A finger that slips counts inside the button only.
  const auto middle = Screen::middle(button);
  screen.drag(middle, {middle.x + 40, middle.y + 5});
  CHECK(taps == 5);
  screen.drag(middle, Screen::middle(other));
  CHECK(taps == 5);
  screen.down(middle);
  screen.ui.pointer_cancel();
  CHECK(taps == 5);

  button.set_enabled(false);
  screen.tap(button);
  CHECK(taps == 5 && screen.ui.focused() == nullptr);
  button.set_enabled(true);

  button.on_long_press = [&] { ++holds; };
  screen.tap(button, 900ms);
  CHECK(taps == 5 && holds == 1);
  screen.tap(button);
  CHECK(taps == 6 && holds == 1);

  // Removing itself and its container.
  std::string note = "a capture that is too long to be stored in place";
  std::size_t length = 0;
  other.on_tap = [&ui = screen.ui, &column, &length, note] {
    ui.remove(column);
    length = note.size();
  };
  screen.tap(other);
  CHECK(length == note.size() && screen.ui.children().empty());
}

void keyboard_navigation() {
  Screen screen;
  auto& column = screen.ui.add<Column>();
  auto& first = column.add<Button>("1");
  column.add<Caption>("not a stop");
  auto& off = column.add<Button>("off");
  off.set_enabled(false);
  auto& inner = column.add<Row>();
  auto& check = inner.add<Checkbox>("2");
  auto& hidden = column.add<Button>("hidden");
  hidden.set_visible(false);
  auto& last = column.add<TextInput>();
  int taps = 0;
  first.on_tap = [&] { ++taps; };
  screen.wait(0ms);
  CHECK(screen.ui.key(Key::tab) && screen.ui.focused() == &first && screen.ui.focus_visible());
  CHECK(screen.ui.key(Key::enter) && screen.ui.key(Key::space) && taps == 2);
  CHECK(screen.ui.key(Key::tab) && screen.ui.focused() == &check && screen.ui.key(Key::space) && check.checked());
  CHECK(screen.ui.key(Key::tab) && screen.ui.focused() == &last && screen.ui.text_request());
  CHECK(screen.ui.key(Key::tab) && screen.ui.focused() == &first && !screen.ui.text_request());
  CHECK(screen.ui.key(Key::tab, true) && screen.ui.focused() == &last);
  screen.tap(check);
  CHECK(screen.ui.focused() == &check && !screen.ui.focus_visible());
  check.set_enabled(false);
  CHECK(screen.ui.focused() == nullptr);
  screen.ui.focus(&last);
  const auto removed = column.remove(last);
  CHECK(screen.ui.focused() == nullptr && !screen.ui.text("x"));
  Ui empty;
  CHECK(!empty.key(Key::tab));
  // Tab shows the focus also where it has nowhere else to go.
  Screen single;
  auto& only = single.ui.add<Button>("Only");
  single.tap(only);
  CHECK(!single.ui.focus_visible() && single.ui.key(Key::tab) && single.ui.focused() == &only && single.ui.focus_visible());
  CHECK(single.ui.next_wakeup() <= single.now && single.ui.key(Key::tab, true) && single.ui.focused() == &only);
}

void choices() {
  Screen screen;
  auto& column = screen.ui.add<Column>();
  auto& check = column.add<Checkbox>("Sound");
  auto& toggle = column.add<Switch>("Light", true);
  auto& radio = column.add<ChoiceList>(std::vector<Label>{"Dusk", "Day", "Night"});
  auto& many = column.add<ChoiceList>(std::vector<Label>{"A", "B", "C", "D"}, ChoiceList::Mode::any);
  many.set_columns(2);
  std::string log;
  check.on_change = [&](bool on) { log += on ? "+" : "-"; };
  toggle.on_change = check.on_change;
  screen.tap(check);
  screen.tap(check);
  screen.tap(toggle);
  CHECK(log == "+--" && !check.checked() && !toggle.checked());
  check.set_checked(true);
  CHECK(log == "+--" && check.checked());

  int changes = 0;
  radio.on_change = [&](std::size_t option, bool on) {
    CHECK(on && radio.selection() == option);
    ++changes;
  };
  CHECK(!radio.selection());
  const auto row = [&](std::size_t i) { return Point{radio.bounds().x + 20, radio.bounds().y + 48 * static_cast<float>(i) + 24}; };
  screen.tap(row(2));
  screen.tap(row(1));
  screen.tap(row(1)); // One stays selected.
  CHECK(changes == 2 && radio.selection() == 1u && !radio.selected(2) && radio.readout() == "Day");
  screen.drag(row(0), row(2)); // Another row than the one touched.
  CHECK(changes == 2);
  CHECK(screen.ui.focused() == &radio);

  screen.tap({many.bounds().right() - 20, many.bounds().bottom() - 10});
  screen.tap({many.bounds().x + 20, many.bounds().y + 10});
  CHECK(many.selected(0) && !many.selected(1) && !many.selected(2) && many.selected(3) && many.selection() == 0u);
  CHECK(screen.ui.key(Key::right) && screen.ui.key(Key::space) && many.selected(1));
  many.select(9);
  many.set_options({"X"});
  CHECK(!many.selection() && many.size() == 1);
}

void menus() {
  Screen screen;
  auto& column = screen.ui.add<Column>();
  auto& button = column.add<Button>("Open");
  std::string log;
  auto& menu = screen.ui.add<Menu>(std::vector<MenuItem>{
      {.text = "Mark", .action = [&] { log += "mark "; }},
      {.text = "Off", .action = [&] { log += "off "; }, .enabled = false},
      {.text = "More", .submenu = {{.text = "Deep", .action = [&] { log += "deep "; }}}}});
  menu.on_close = [&] { log += "closed "; };
  int behind = 0;
  button.on_tap = [&] {
    ++behind;
    menu.open(button);
  };
  CHECK(!menu.is_open());
  screen.tap(button);
  CHECK(menu.is_open() && behind == 1 && screen.ui.focused() == &menu);
  const auto row = [&](int i) { return Point{40, button.bounds().bottom() + 4 + 6 + 48 * static_cast<float>(i) + 24}; };
  screen.tap(row(1)); // Disabled.
  CHECK(menu.is_open() && log.empty());
  screen.tap(row(0));
  CHECK(!menu.is_open() && log == "closed mark ");
  screen.tap(button);
  screen.tap(row(2));
  CHECK(menu.is_open());
  screen.tap(row(0)); // Back.
  screen.tap(row(2));
  screen.tap(row(1));
  CHECK(!menu.is_open() && log == "closed mark closed deep ");

  // A tap beside it only closes it, even over the button.
  screen.tap(button);
  screen.tap(button);
  CHECK(!menu.is_open() && behind == 3);

  // Keys, which return to the opener.
  log.clear();
  screen.ui.focus(nullptr);
  screen.ui.key(Key::tab);
  CHECK(screen.ui.focused() == &button && screen.ui.key(Key::enter) && menu.is_open());
  screen.wait(16ms);
  for (const auto key : {Key::up, Key::right, Key::down, Key::down, Key::enter}) CHECK(screen.ui.key(key));
  CHECK(!menu.is_open() && log == "closed deep " && screen.ui.focused() == &button);
  menu.open(Point{390, 590}); // Stays on the screen.
  screen.wait(16ms);
  CHECK(screen.ui.key(Key::tab) && screen.ui.focused() == &menu && screen.ui.key(Key::escape) && !menu.is_open());

  // Closing by removal, from an action.
  menu.set_items({{.text = "Remove", .action = [&] { screen.ui.remove(menu); }}});
  screen.tap(button);
  screen.tap(row(0));
  CHECK(screen.ui.children().size() == 1);
}

void dropdowns() {
  Screen screen(400, 300);
  auto& column = screen.ui.add<Column>();
  std::vector<Label> options;
  for (int i = 0; i < 30; ++i) options.emplace_back(std::to_string(i));
  auto& dropdown = column.add<Dropdown>(options);
  dropdown.set_placeholder("Choose");
  std::vector<std::size_t> chosen;
  dropdown.on_change = [&](std::size_t option) { chosen.push_back(option); };
  screen.tap(dropdown);
  CHECK(screen.ui.children().size() == 2 && dropdown.readout() == "Choose");
  screen.tap({60, 100});
  CHECK(screen.ui.children().size() == 1 && chosen.size() == 1 && dropdown.selection() == chosen[0]);
  // A long list scrolls under the finger, without choosing.
  screen.tap(dropdown);
  screen.drag({60, 250}, {60, 80});
  CHECK(screen.ui.children().size() == 2 && chosen.size() == 1);
  screen.tap({60, 100});
  CHECK(chosen.size() == 2 && chosen[1] > chosen[0] + 2);
  dropdown.select(29);
  CHECK(screen.ui.key(Key::down) && dropdown.selection() == 29u && screen.ui.key(Key::up) && dropdown.selection() == 28u);

  // The open list outlives its owner.
  screen.tap(dropdown);
  column.remove(dropdown);
  screen.tap({60, 100});
  CHECK(screen.ui.children().size() == 1);
}

void text_inputs() {
  Screen screen;
  auto& column = screen.ui.add<Column>();
  auto& input = column.add<TextInput>("ab");
  std::string seen;
  int submitted = 0, notified = 0;
  screen.ui.on_text_focus = [&] { ++notified; };
  input.on_change = [&](std::string_view text) { seen = text; };
  CHECK(!screen.ui.text("x"));
  screen.tap(input); // Behind the end of the text.
  CHECK(screen.ui.text_request() && screen.ui.text_request()->kind == InputKind::text && notified == 1);
  CHECK(screen.ui.text("ç\n\x01日") && seen == "abç日" && input.text() == seen); // No line breaks or controls.
  CHECK(screen.ui.key(Key::backspace) && seen == "abç" && screen.ui.key(Key::backspace) && seen == "ab");
  screen.ui.key(Key::home);
  screen.ui.key(Key::erase);
  screen.ui.text("\xff" "x");
  CHECK(seen == "xb");
  screen.ui.key(Key::right, true);
  CHECK(screen.ui.text_request()->selected == "b" && screen.ui.text("yz") && seen == "xyz");
  screen.ui.key(Key::select_all);
  CHECK(screen.ui.text_request()->selected == "xyz" && screen.ui.key(Key::left) && screen.ui.text_request()->selected.empty());
  screen.ui.text("0");
  CHECK(seen == "0xyz");
  input.set_max_length(5);
  CHECK(screen.ui.text("é") && seen == "0éxyz" && screen.ui.text("1") && input.text() == "0éxyz");
  CHECK(screen.ui.key(Key::minus) && screen.ui.key(Key::space) && input.text() == "0éxyz"); // These come as text.
  input.on_submit = [&] { ++submitted; };
  CHECK(screen.ui.key(Key::enter) && submitted == 1);

  // The caret blinks, so the field asks for frames only while it has the focus.
  screen.wait(16ms);
  CHECK(screen.ui.next_wakeup() > screen.now && screen.ui.next_wakeup() <= screen.now + 530ms);
  screen.tap(input);
  CHECK(notified == 2); // Brings back a keyboard that the user has closed.
  screen.tap({200, 500});
  CHECK(!screen.ui.focused() && notified == 3 && screen.ui.next_wakeup() == TimePoint::max());

  // Tapping and dragging in the text.
  input.set_max_length(100);
  input.set_text("WWWWWWWWWW");
  screen.wait(16ms);
  const auto area = input.bounds();
  screen.tap({area.x + 15, area.y + 24});
  screen.ui.text("<");
  CHECK(input.text().front() == '<');
  screen.drag({area.x + 60, area.y + 24}, {area.x + 390, area.y + 30});
  const auto selected = std::string(screen.ui.text_request()->selected);
  CHECK(selected.size() >= 6 && selected.size() <= 10 && input.text().ends_with(selected));
  screen.tap(input, 700ms);
  CHECK(screen.ui.text_request()->selected == input.text());

  auto& secret = column.add<TextInput>("", InputKind::password);
  screen.tap(secret);
  CHECK(screen.ui.text("héllo") && secret.text() == "héllo");
  screen.ui.key(Key::select_all);
  screen.wait(16ms);
  CHECK(screen.ui.text_request()->kind == InputKind::password && screen.ui.text_request()->selected.empty() && secret.readout().empty());
  secret.set_enabled(false);
  screen.wait(16ms);
  CHECK(secret.readout().empty() && !screen.ui.focused());

  // Narrow, empty and huge ones draw without trouble.
  secret.set_enabled(true);
  screen.ui.focus(&input);
  input.set_text(std::string(900, 'x'));
  for (const float width : {0.0f, 20.0f, 33.0f, 60.0f, 400.0f}) {
    screen.ui.set_viewport(width, 600);
    screen.wait(16ms);
  }
}

void network_inputs() {
  Screen screen;
  auto& form = screen.ui.add<Form>();
  auto& host = form.add_field<HostInput>("Host");
  auto& address = form.add_field<IPv4Input>("Bind");
  auto& port = form.add_field<PortInput>("Port");
  auto& keyboard = screen.ui.add<Keyboard>();
  for (const auto* text : {"localhost", "test-1.local", "pc_2", "192.0.2.1", "[::]", "[::1]", "[2001:db8::a]",
                           "[1:2:3:4:5:6:7:8]", "[::ffff:192.0.2.1]", "[1:2:3:4:5:6:192.0.2.1]"}) {
    host.set_text(text);
    CHECK(host.valid() && HostInput::valid_server(text));
  }
  for (const auto* text : {"", " bad", "a..b", ".a", "a.", "a/b", "name:90", "127.1", "999.0.0.1", "::1", "[]", "[:::]",
                           "[1:2:3]", "[1:2:3:4:5:6:7:8::]", "[1::2::3]", "[::12345]", "[::xyz]", "[::1:]",
                           "[::ffff:300.0.0.1]", "[1.2.3.4::]", "[1:2:3:4:5:6:7:8:9]"}) {
    host.set_text(text);
    CHECK(!host.valid());
  }
  const std::string label(63, 'a');
  const auto longest = label + "." + label + "." + label + "." + std::string(61, 'b');
  host.set_text(longest);
  CHECK(host.valid() && HostInput::valid_server(longest + ":65535"));
  host.set_text(longest + "c");
  CHECK(!host.valid() && !HostInput::valid_server(longest + "c:1"));
  CHECK(!HostInput::valid_server(label + "b.local:80") && !HostInput::valid_server("a." + label + "b"));
  CHECK(!HostInput::valid_server("a.-bad") && !HostInput::valid_server("bad-.local"));
  CHECK(HostInput::valid_server("test.local:2947") && HostInput::valid_server("[::1]:2947"));
  for (const auto* text : {"test:", ":12", "test:0", "test:65536", "test:2e3", "test:1:2", "[::1]:-1", "name@test:80"})
    CHECK(!HostInput::valid_server(text));
  for (const auto* text : {"", "localhost", "[::1]", "1.2.3", "0.0.0.0.", "1..2.3", "1.2.3.04", "1.2.3.256", "1.2.3.4:9"}) {
    address.set_text(text);
    CHECK(!address.valid());
  }
  for (const auto* text : {"", "-1", "+1", "0", "65536", "2e3", "80 "}) {
    port.set_text(text);
    CHECK(!port.value());
  }
  port.set_text("65535");
  CHECK(port.value() == 65535);
  port.set_text("1");
  CHECK(port.value() == 1);

  int changes = 0;
  address.on_change = [&](std::string_view) { ++changes; };
  address.set_text("0.0.0.0");
  CHECK(address.valid() && changes == 0);
  form.set_validator(address, [&] { return Label(address.valid() ? "" : "Check address"); });
  host.set_text("");
  screen.tap(host);
  CHECK(screen.ui.text_request()->kind == InputKind::host);
  // Switch to digits and enter a bracketed IPv6 loopback address entirely by touch.
  const auto key = [&](float x, int row) { screen.tap({x, keyboard.bounds().y + 31 + 54 * static_cast<float>(row)}); };
  key(30, 3);
  key(134, 2);
  key(212, 2);
  key(212, 2);
  key(24, 0);
  key(173, 2);
  CHECK(host.text() == "[::1]" && host.valid());
  key(365, 3);
  CHECK(screen.ui.focused() == &address && screen.ui.text_request()->kind == InputKind::ipv4);
  screen.ui.key(Key::select_all);
  key(50, 2);
  key(350, 3);
  CHECK(address.text() == "1." && changes == 2 && !form.validate() && screen.ui.focused() == &address);
  screen.ui.text("2.3.4");
  CHECK(address.text() == "1.2.3.4" && form.validate());
  screen.ui.key(Key::select_all);
  screen.ui.text("255.255.255.255");
  CHECK(address.valid() && address.text() == "255.255.255.255");
  screen.ui.key(Key::enter);
  screen.wait(16ms);
  CHECK(screen.ui.focused() == &port && screen.ui.text_request()->kind == InputKind::digits);
  key(350, 3);
  CHECK(port.text() == "10");
}

void arabic_input() {
  Screen screen;
  screen.ui.set_language(Language::ar);
  auto& column = screen.ui.add<Column>();
  auto& input = column.add<TextInput>("سلام");
  screen.tap({input.bounds().x + 20, input.bounds().y + 24}); // Left of the text, which is its end.
  screen.ui.text("!");
  CHECK(input.text() == "سلام!");
  screen.wait(16ms);
  screen.ui.key(Key::backspace);
  screen.wait(16ms);
  screen.ui.key(Key::right); // Towards the start.
  screen.ui.text("x");
  CHECK(input.text() == "سلاxم");
  screen.wait(16ms);
  screen.tap({input.bounds().right() - 15, input.bounds().y + 24});
  screen.ui.text("y");
  CHECK(input.text() == "yسلاxم");
}

void number_inputs() {
  Screen screen;
  auto& column = screen.ui.add<Column>();
  auto& input = column.add<NumberInput>(NumberInput::Options{.value = 1.8, .low = -5, .high = 12, .step = 0.1, .decimals = 1, .unit = "m"});
  std::vector<double> seen;
  input.on_change = [&](double value) { seen.push_back(value); };
  screen.wait(0ms);
  CHECK(input.value() == 1.8 && input.readout() == "1.8 m");
  const auto area = input.bounds();
  const Point less{area.x + 20, area.y + 24}, more{area.right() - 20, area.y + 24};
  screen.tap(more);
  screen.tap(more);
  screen.tap(less);
  CHECK((seen == std::vector{1.9, 2.0, 1.9}) && !screen.ui.text_request()); // The buttons open no keyboard.
  screen.tap(input);
  CHECK(screen.ui.text_request() && screen.ui.text_request()->kind == InputKind::number && screen.ui.text_request()->selected == "1.9");
  for (const auto* text : {"-", "3", "x", ",", "2", "5", "."}) screen.ui.text(text);
  CHECK(input.value() == 1.9); // Until it is complete.
  screen.ui.key(Key::enter);
  screen.wait(16ms);
  CHECK(input.value() == -3.2 && seen.back() == -3.2 && input.readout() == "−3.2 m");
  screen.ui.key(Key::select_all);
  screen.ui.text("99");
  screen.ui.focus(nullptr);
  screen.wait(16ms);
  CHECK(input.value() == 12 && input.readout() == "12.0 m");
  screen.tap(input);
  screen.ui.key(Key::backspace);
  screen.ui.focus(nullptr);
  screen.wait(16ms);
  CHECK(input.value() == 12 && input.readout() == "12.0 m"); // Nothing typed changes nothing.
  screen.ui.focus(&input);
  screen.ui.key(Key::select_all);
  screen.ui.text("7");
  CHECK(screen.ui.key(Key::up) && input.value() == 7.1); // From what was typed.

  // Holding a button repeats it.
  seen.clear();
  screen.down(less);
  for (int i = 0; i < 100; ++i) screen.wait(16ms);
  screen.up(less);
  CHECK(seen.size() >= 8 && seen.size() <= 16);
  const auto count = seen.size();
  screen.settle();
  CHECK(seen.size() == count);

  auto& whole = column.add<NumberInput>();
  screen.tap(whole);
  screen.ui.text("-1.5");
  screen.ui.text("42");
  screen.ui.focus(nullptr);
  CHECK(whole.value() == 42);
  whole.set_value(1e300);
  CHECK(whole.value() == 100);
  whole.set_range(-1e300, 1e300);
  whole.set_value(-123456789);
  screen.wait(16ms);
  CHECK(whole.value() == -123456789 && whole.readout() == "−123456789");
}

void stacks() {
  Screen screen;
  auto& column = screen.ui.add<Column>();
  column.set_gap(10);
  column.set_padding(5);
  auto &top = column.add<Button>(), &rest = column.add<Button>(), &bottom = column.add<Button>();
  column.set_size(bottom, 30);
  column.set_grow(rest);
  CHECK(top.bounds() == Rect{5, 5, 390, 48} && rest.bounds() == Rect{5, 63, 390, 492} && bottom.bounds() == Rect{5, 565, 390, 30});
  top.set_visible(false);
  CHECK(rest.bounds() == Rect{5, 5, 390, 550});
  auto& row = column.add<Row>();
  row.set_padding(0);
  row.set_gap(10);
  auto &a = row.add<Button>(), &b = row.add<Button>(), &c = row.add<Button>();
  row.set_size(a, 70);
  row.set_grow(c, 3);
  CHECK(a.bounds().width == 70 && b.bounds().width == 75 && c.bounds().width == 225 && c.bounds().right() == 395 && row.bounds().height == 48);
  // A child that grows moves the others, however deep it is.
  auto& panel = row.add<Panel>("Title");
  auto& list = panel.add<ChoiceList>(std::vector<Label>{"1"});
  const float before = row.bounds().height;
  list.set_options({"1", "2", "3"});
  CHECK(row.bounds().height == before + 96 && row.bounds().bottom() == 595 && list.bounds().y >= panel.bounds().y + 36);

  // What a change leaves without any space goes from the screen as well.
  Screen lone;
  auto& stack = lone.ui.add<Column>();
  auto& button = stack.add<Button>("Button");
  const auto redraws = [&] {
    lone.wait(16ms);
    return !lone.ui.draw_list().primitives().empty() && lone.ui.draw_list().primitives().size() == 1;
  };
  CHECK(!redraws());
  stack.set_size(button, 0);
  CHECK(redraws());
  stack.set_size(button, 48);
  CHECK(!redraws());
  stack.set_padding(1000);
  CHECK(redraws());
}

void scrolling() {
  Screen screen(300, 200);
  auto& view = screen.ui.add<ScrollView>();
  std::vector<Button*> buttons;
  int taps = 0;
  for (int i = 0; i < 20; ++i) {
    buttons.push_back(&view.add<Button>(std::to_string(i)));
    buttons.back()->on_tap = [&] { ++taps; };
  }
  screen.wait(0ms);
  const float range = 20 * 48 + 21 * 8 - 200;
  CHECK(view.range() == range);
  screen.drag({100, 150}, {100, 50});
  CHECK(view.offset() == 100 && taps == 0);
  screen.tap({100, 100});
  CHECK(taps == 1);
  // A flick goes on, and stops by itself.
  screen.down({100, 150});
  for (int i = 1; i <= 5; ++i) {
    screen.now += 10ms;
    screen.ui.pointer_move(1, {100, 150.0f - 20 * static_cast<float>(i)}, screen.now);
  }
  screen.up({100, 50});
  const float released = view.offset();
  screen.settle();
  CHECK(view.offset() > released + 100 && view.offset() <= range && screen.ui.next_wakeup() == TimePoint::max());
  CHECK(screen.ui.wheel({100, 100}, {0, 50}) && view.offset() == 0);
  view.scroll_to(1e9f);
  CHECK(view.offset() == range);
  // The Tab key reaches what is out of sight.
  view.scroll_to(0);
  screen.ui.focus(nullptr);
  for (int i = 0; i < 12; ++i) screen.ui.key(Key::tab);
  CHECK(screen.ui.focused() == buttons[11] && buttons[11]->bounds().y >= 0 && buttons[11]->bounds().bottom() <= 200);
  for (int i = 0; i < 19; ++i) view.remove(*buttons[static_cast<std::size_t>(i)]);
  CHECK(view.offset() == 0 && view.range() == 0);
}

void tabs() {
  Screen screen;
  auto& tabs = screen.ui.add<Tabs>();
  auto& first = tabs.add_tab<Column>("One");
  auto& second = tabs.add_tab("Two");
  auto& input = first.add<TextInput>();
  auto& button = second.add<Button>("Go");
  std::vector<std::size_t> seen;
  tabs.on_change = [&](std::size_t tab) { seen.push_back(tab); };
  screen.wait(0ms);
  CHECK(tabs.tab() == 0 && first.bounds() == Rect{0, 52, 400, 548} && !screen.ui.covers({500, 100}));
  screen.tap(input);
  CHECK(screen.ui.text_request());
  screen.tap({300, 20});
  screen.settle();
  CHECK(tabs.tab() == 1 && seen == std::vector<std::size_t>{1} && second.bounds().x == 0);
  tabs.set_tab(0, false);
  screen.ui.focus(&input);
  tabs.set_tab(1, false);
  screen.wait(16ms);
  CHECK(!screen.ui.text_request()); // A field that is gone keeps no keyboard.
  int taps = 0;
  button.on_tap = [&] { ++taps; };
  screen.tap(button);
  CHECK(taps == 1);
  screen.drag({50, 300}, {350, 300});
  screen.settle();
  CHECK(tabs.tab() == 0 && seen == std::vector<std::size_t>{1, 0, 1, 0});
  screen.tap({20, 598}); // No dots there.
  CHECK(tabs.tab() == 0);
  for (int i = 0; i < 8; ++i) tabs.add_tab("More");
  screen.wait(16ms);
  tabs.set_tab(9, false); // Its title scrolls into view.
  screen.wait(16ms);
  screen.tap({395 - 88, 20});
  screen.settle();
  CHECK(tabs.tab() == 8);

  Screen phone;
  auto& below = phone.ui.add<Tabs>(Tabs::Side::bottom);
  CHECK((below.add_tab("One").bounds() == Rect{0, 0, 400, 548}));
}

void forms() {
  Screen screen(360, 300);
  auto& form = screen.ui.add<Form>();
  auto& name = form.add_field<TextInput>("Name");
  auto& draft = form.add_field<NumberInput>("Draft", NumberInput::Options{.value = 1, .high = 9});
  auto& type = form.add_field<Dropdown>("Type", std::vector<Label>{"A", "B"});
  auto& pin = form.add_field<TextInput>("PIN");
  auto& save = form.add<Button>("Save");
  save.on_tap = [&] { form.submit(); };
  int saved = 0;
  form.on_submit = [&] { ++saved; };
  form.set_validator(name, [&] { return Label(name.text().empty() ? "Enter a name" : ""); });
  form.set_validator(type, [&] { return Label(type.selection() ? "" : "Choose one"); });
  screen.wait(0ms);
  CHECK(name.bounds().width == 344 && name.bounds().y == 8 + 26); // Under its label.
  const float height = form.range();
  CHECK(!form.submit() && saved == 0 && screen.ui.focused() == &name && form.range() == height + 48);
  // Enter goes through the text fields.
  screen.ui.text("Aurora");
  CHECK(screen.ui.key(Key::enter) && screen.ui.focused() == &draft);
  screen.ui.text("3");
  CHECK(screen.ui.key(Key::enter) && screen.ui.focused() == &pin && draft.value() == 3);
  type.select(1);
  CHECK(screen.ui.key(Key::enter) && saved == 1 && form.range() == height);
  // Tapping the button completes the number first.
  screen.ui.focus(&draft);
  screen.ui.key(Key::select_all);
  screen.ui.text("5");
  form.scroll_to(1e9f);
  screen.tap(save);
  CHECK(saved == 2 && draft.value() == 5);
  form.set_error(pin, "Taken");
  CHECK(form.range() == height + 24 && form.validate() && form.range() == height);

  screen.ui.set_viewport(800, 400);
  CHECK(name.bounds().x > 300 && name.bounds().y == 8 && form.range() == 0); // Beside its label.
  const float y = pin.bounds().y;
  type.set_visible(false); // Together with its label.
  CHECK(pin.bounds().y == y - 56);
  type.set_visible(true);
  CHECK(pin.bounds().y == y);

  // A form that closes once it is complete, by its button and by a key of the on-screen keyboard.
  for (const bool by_key : {false, true}) {
    Screen closing(400, 600);
    auto& keyboard = closing.ui.add<Keyboard>();
    auto& dialog = closing.ui.add<Form>();
    auto& field = dialog.add_field<TextInput>("Name");
    auto& ok = dialog.add<Button>("OK");
    ok.on_tap = [&dialog] { dialog.submit(); };
    std::string note = "a capture that is too long to be stored in place";
    std::string result;
    dialog.on_submit = [&ui = closing.ui, &dialog, &field, &result, note] {
      result = std::string(field.text()) + note;
      ui.remove(dialog);
    };
    closing.tap(field);
    closing.ui.text("x");
    if (by_key) closing.tap({380, keyboard.bounds().bottom() - 20});
    else closing.tap(ok);
    CHECK(result == "x" + note && closing.ui.children().size() == 1 && !closing.ui.focused());
  }
}

void on_screen_keyboard() {
  Screen screen(400, 600);
  auto& form = screen.ui.add<Form>();
  auto& keyboard = screen.ui.add<Keyboard>();
  std::vector<TextInput*> fields;
  for (int i = 0; i < 6; ++i) fields.push_back(&form.add_field<TextInput>("Field"));
  auto& number = form.add_field<NumberInput>("Number");
  CHECK(screen.ui.key(Key::tab) && screen.ui.focused() == fields[0]); // Hidden, it leaves other keyboards alone.
  screen.ui.focus(nullptr);
  screen.wait(0ms);
  CHECK(form.bounds().height == 600 && screen.ui.covers({200, 590}));
  screen.tap(*fields[5]);
  const float top = keyboard.bounds().y;
  CHECK(top == 600 - (4 * 54 + 8) && form.bounds().height == top);
  CHECK(fields[5]->bounds().bottom() <= top && fields[5]->bounds().y >= 0); // Scrolled into view.
  // Ten keys to a row of letters, which act when touched.
  const auto key = [&](float column, int row) { return Point{4 + 39.2f * (column + 0.5f), top + 4 + 54 * (static_cast<float>(row) + 0.5f)}; };
  screen.tap(key(0, 0));
  CHECK(fields[5]->text() == "q" && screen.ui.focused() == fields[5]);
  // Two thumbs: the second key goes down before the first is up.
  screen.down(key(1, 0), 1);
  screen.down(key(2, 0), 2);
  screen.up(key(1, 0), 1);
  screen.up(key(2, 0), 2);
  CHECK(fields[5]->text() == "qwe");
  screen.wait(16ms);
  screen.tap(key(0.2f, 2)); // Shift, for one letter.
  screen.tap(key(0, 0));
  screen.tap(key(0, 0));
  CHECK(fields[5]->text() == "qweQq");
  screen.down(key(8.8f, 2)); // Backspace repeats.
  for (int i = 0; i < 100; ++i) screen.wait(16ms);
  screen.up(key(8.8f, 2));
  CHECK(fields[5]->text().empty() && screen.ui.focused() == fields[5]);
  screen.tap(key(9.3f, 3)); // Enter.
  CHECK(screen.ui.focused() == &number);
  screen.tap({50, 580}); // Zero is wide.
  screen.tap({50, keyboard.bounds().y + 20});
  CHECK(screen.ui.key(Key::enter) && number.value() == 7);
  CHECK(!screen.ui.focused() && form.bounds().height == 600);
  screen.wait(16ms);
  screen.tap(*fields[0]);
  CHECK(form.bounds().height < 600);
  keyboard.set_automatic(false);
  CHECK(form.bounds().height == 600);

  // Insets, and a map that shows beside the widgets.
  screen.ui.set_insets({10, 40, 0, 20});
  CHECK((form.bounds() == Rect{10, 40, 390, 540}));
  keyboard.set_automatic(true);
  CHECK(keyboard.bounds().bottom() == 580);
}

// A tap counts where the finger found the widget, although the tap itself closes the keyboard.
void taps_that_close_the_keyboard() {
  Screen screen;
  auto& form = screen.ui.add<Form>();
  screen.ui.add<Keyboard>();
  auto& input = form.add<TextInput>();
  for (int i = 0; i < 6; ++i) form.add<Button>("Filler");
  auto& save = form.add<Button>("Save");
  auto& list = form.add<ChoiceList>(std::vector<Label>{"One", "Two", "Three"});
  int taps = 0;
  save.on_tap = [&] { ++taps; };
  const auto type = [&] {
    screen.ui.focus(&input);
    form.scroll_to(1000);
    screen.wait(16ms);
  };
  type();
  const auto before = save.bounds();
  screen.tap(save);
  CHECK(taps == 1 && !screen.ui.text_request() && save.bounds() != before);
  type();
  screen.tap({list.bounds().x + 20, list.bounds().y + 60});
  CHECK(list.selection() == 1u);
}

void options_change_while_in_use() {
  Screen screen;
  auto& column = screen.ui.add<Column>();
  auto& list = column.add<ChoiceList>(std::vector<Label>{"One", "Two"});
  screen.ui.focus(&list);
  list.set_options({"Only"});
  CHECK(!list.selection() && screen.ui.key(Key::enter) && list.selection() == 0u);

  auto& dropdown = column.add<Dropdown>(std::vector<Label>{"A", "B"});
  int changes = 0;
  dropdown.on_change = [&](std::size_t) { ++changes; };
  const auto count = screen.ui.children().size();
  screen.tap(dropdown);
  CHECK(screen.ui.children().size() == count + 1);
  dropdown.set_options({"B", "A"});
  CHECK(screen.ui.children().size() == count && !dropdown.selection() && changes == 0);
  // One that is disabled takes no choice from a menu that is still open.
  screen.tap(dropdown);
  dropdown.set_enabled(false);
  screen.ui.key(Key::down);
  screen.ui.key(Key::enter);
  CHECK(screen.ui.children().size() == count && !dropdown.selection() && changes == 0);
}

// A menu may outlive the options that it shows.
void choices_from_old_menus() {
  Screen screen;
  auto& column = screen.ui.add<Column>();
  auto& field = column.add<TextInput>();
  auto& dropdown = column.add<Dropdown>(std::vector<Label>{"A", "B"});
  int changes = 0;
  dropdown.on_change = [&](std::size_t) { ++changes; };
  const auto open = [&] {
    screen.ui.focus(&dropdown);
    screen.ui.key(Key::enter);
  };
  open();
  open(); // A second one over the first.
  CHECK(screen.ui.children().size() == 3);
  dropdown.set_options({"B", "A"});
  CHECK(screen.ui.children().size() == 1);
  // A callback that changes the options after the tap, but before the choice counts.
  screen.ui.focus(&dropdown);
  screen.ui.key(Key::enter);
  screen.ui.on_text_focus = [&] { dropdown.set_options({"C", "D"}); };
  dynamic_cast<Menu&>(*screen.ui.children().back()).on_close = [&] { screen.ui.focus(&field); };
  screen.ui.key(Key::down);
  screen.ui.key(Key::enter);
  CHECK(screen.ui.focused() == &field && screen.ui.children().size() == 1);
  CHECK(!dropdown.selection() && changes == 0);
}

// What the user cannot see takes no input, also before the next frame.
void hidden_fields_take_no_input() {
  Screen screen;
  auto& pages = screen.ui.add<Pages>();
  auto& input = pages.add<Column>().add<TextInput>("secret");
  pages.add<Column>();
  int notified = 0;
  screen.ui.on_text_focus = [&] { ++notified; };
  const auto type = [&] {
    input.set_visible(true);
    pages.set_page(0, false);
    screen.ui.focus(&input);
    screen.wait(16ms);
    screen.ui.key(Key::select_all);
    CHECK(screen.ui.text_request() && screen.ui.text_request()->selected == "secret");
  };
  type();
  input.set_visible(false);
  CHECK(!screen.ui.text_request() && !screen.ui.text("x"));
  screen.ui.key(Key::backspace);
  CHECK(input.text() == "secret" && !screen.ui.focused() && notified == 2);
  type();
  pages.set_page(1, false);
  CHECK(!screen.ui.text_request() && !screen.ui.text("x") && input.text() == "secret");
  // One that gets the focus before its page comes takes input once it is there.
  screen.wait(16ms);
  CHECK(!screen.ui.focused());
  notified = 0;
  screen.ui.focus(&input);
  pages.set_page(0, false);
  screen.wait(16ms);
  CHECK(screen.ui.text("x") && notified == 1);
}

void disabled_menus() {
  Screen screen;
  int uses = 0;
  auto& menu = screen.ui.add<Menu>(std::vector<MenuItem>{{.text = "Item", .action = [&] { ++uses; }},
                                                         {.text = "More", .submenu = {{.text = "Inside"}}}});
  menu.open(Point{100, 100});
  menu.set_enabled(false);
  for (const auto key : {Key::down, Key::enter, Key::down, Key::down, Key::right, Key::space}) screen.ui.key(key);
  screen.wait(16ms);
  CHECK(uses == 0 && menu.is_open() && menu.readout() != "Inside");
  screen.ui.key(Key::escape);
  CHECK(!menu.is_open());
}

// The arrows follow the screen also at the ends of a selection and in a ligature.
void arabic_arrows() {
  Screen screen;
  auto& input = screen.ui.add<TextInput>("\u0645\u0628");
  screen.ui.focus(&input);
  screen.wait(16ms);
  const auto typed = [&](Key key) {
    input.set_text("\u0645\u0628");
    input.invalidate();
    screen.wait(16ms);
    screen.ui.key(Key::select_all);
    screen.ui.key(key);
    screen.ui.text("1");
    return std::string(input.text());
  };
  CHECK(typed(Key::left) == "\u0645\u06281" && typed(Key::right) == "1\u0645\u0628");

  input.set_text("\u0644\u0627"); // Drawn as one character.
  screen.wait(16ms);
  screen.ui.key(Key::right);
  screen.ui.text("1");
  CHECK(input.text() == "\u06441\u0627");
}

// Text set just now has not been drawn yet, and a paste may hold nothing for a single line.
void edits_before_the_next_frame() {
  Screen screen;
  auto& input = screen.ui.add<TextInput>("\u0645\u0645");
  screen.ui.focus(&input);
  screen.wait(16ms);
  input.set_text("ab");
  screen.ui.key(Key::left);
  screen.ui.text("X");
  CHECK(input.text() == "aXb");
  input.set_text("\u0645\u0628");
  screen.ui.key(Key::right);
  screen.ui.text("1");
  CHECK(input.text() == "\u06451\u0628");

  input.set_text("ab");
  screen.ui.key(Key::select_all);
  screen.ui.text("\n");
  CHECK(input.text() == "ab" && screen.ui.text_request()->selected == "ab");
}

// Takes the place of the one before it in memory.
class Slotted : public TextInput {
public:
  static void* operator new(std::size_t) { return slot; }
  static void operator delete(void*) {}

private:
  alignas(std::max_align_t) static inline std::byte slot[4096];
};
static_assert(sizeof(Slotted) <= 4096);

void menus_know_their_opener() {
  Screen screen;
  auto& column = screen.ui.add<Column>();
  auto& menu = screen.ui.add<Menu>(std::vector<MenuItem>{{.text = "Item"}});
  auto& opener = column.add<Slotted>();
  screen.ui.key(Key::tab);
  menu.open(Point{100, 100});
  column.remove(opener);
  column.add<Slotted>();
  screen.ui.key(Key::escape);
  CHECK(!menu.is_open() && !screen.ui.focused());
}

void numbers_between_steps() {
  Screen screen;
  auto& column = screen.ui.add<Column>();
  auto& input = column.add<NumberInput>(NumberInput::Options{.value = 2, .low = 0, .high = 1.24, .decimals = 1});
  int changes = 0;
  input.on_change = [&](double) { ++changes; };
  const double value = input.value();
  screen.ui.focus(&input);
  screen.ui.key(Key::enter);
  screen.ui.focus(nullptr);
  CHECK(input.value() == value && changes == 0);
  screen.ui.focus(&input);
  screen.ui.text("0.5");
  screen.ui.focus(nullptr);
  CHECK(input.value() == 0.5 && changes == 1);
}

} // namespace

int main() {
  buttons();
  keyboard_navigation();
  choices();
  menus();
  dropdowns();
  text_inputs();
  network_inputs();
  arabic_input();
  number_inputs();
  stacks();
  scrolling();
  tabs();
  forms();
  on_screen_keyboard();
  taps_that_close_the_keyboard();
  options_change_while_in_use();
  choices_from_old_menus();
  hidden_fields_take_no_input();
  disabled_menus();
  arabic_arrows();
  numbers_between_steps();
  edits_before_the_next_frame();
  menus_know_their_opener();
  return test::result();
}
