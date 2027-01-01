// Copyright (c) 2026 Mikhail Grushinskiy

// Scheduling, touch handling, layout and allocations.

#include "test.hpp"
#include "uwd/uwd.hpp"
#ifdef UWD_TEST_DEMO
#include "demo.hpp"
#endif

#include <atomic>
#include <cstdlib>
#include <functional>
#include <new>
#include <string>
#include <utility>

namespace {
std::atomic<std::size_t> allocations{0};
}

#ifndef UWD_TEST_SANITIZED // The sanitizers have their own, and check that new and delete match.
void* operator new(std::size_t size) {
  ++allocations;
  if (void* memory = std::malloc(size ? size : 1)) return memory;
  throw std::bad_alloc();
}
void* operator new(std::size_t size, const std::nothrow_t&) noexcept {
  ++allocations;
  return std::malloc(size ? size : 1);
}
void operator delete(void* memory) noexcept { std::free(memory); }
void operator delete(void* memory, std::size_t) noexcept { std::free(memory); }
void operator delete(void* memory, const std::nothrow_t&) noexcept { std::free(memory); }
#endif

using namespace uwd;
using namespace std::chrono_literals;
using Kind = Gesture::Kind;

namespace {

class Probe : public Widget {
public:
  explicit Probe(std::vector<Kind> accepted = {}) : accepted_(std::move(accepted)) {}
  std::vector<Gesture> seen;
  std::size_t count(Kind kind) const {
    return static_cast<std::size_t>(std::ranges::count(seen, kind, &Gesture::kind));
  }

protected:
  void draw(Frame& frame) override { frame.paint.box(bounds(), 0, frame.theme.panel); }
  bool on_gesture(const Gesture& gesture) override {
    seen.push_back(gesture);
    return std::ranges::find(accepted_, gesture.kind) != accepted_.end() || Widget::on_gesture(gesture);
  }

private:
  std::vector<Kind> accepted_;
};

const TimePoint t0 = TimePoint{} + 1000s;

void redraws_only_when_needed() {
  Ui ui;
  ui.set_viewport(300, 300);
  auto& gauge = ui.add<CompassGauge>();
  CHECK(ui.next_wakeup() == TimePoint::min());
  CHECK(ui.update(t0) && !ui.update(t0) && ui.next_wakeup() == TimePoint::max());
  CHECK(gauge.bounds() == ui.bounds()); // Fills the viewport unless placed.
  const auto revision = ui.draw_list().revision();
  gauge.set_heading_deg(10);
  CHECK(ui.update(t0 + 1s) && ui.draw_list().revision() != revision && gauge.readout() == "010°");
  gauge.set_heading_deg(10);
  gauge.set_heading_deg(370);
  CHECK(!ui.update(t0 + 2s));
  ui.set_viewport(300, 300);
  CHECK(!ui.update(t0 + 2s));

  // Fast data waits for the interval, and its last value is still shown.
  gauge.set_refresh_interval(100ms);
  gauge.set_heading_deg(20);
  CHECK(ui.update(t0 + 3s));
  gauge.set_heading_deg(21);
  gauge.set_heading_deg(22);
  CHECK(!ui.update(t0 + 3050ms) && ui.next_wakeup() == t0 + 3100ms);
  CHECK(ui.update(t0 + 3100ms) && gauge.readout() == "022°" && ui.next_wakeup() == TimePoint::max());

  // A hidden widget costs nothing.
  gauge.set_visible(false);
  CHECK(ui.update(t0 + 4s));
  gauge.set_heading_deg(50);
  CHECK(!ui.update(t0 + 5s) && ui.next_wakeup() == TimePoint::max());
  gauge.set_visible(true);
  CHECK(ui.update(t0 + 6s) && gauge.readout() == "050°");
}

void readings_become_stale() {
  Ui ui;
  ui.set_viewport(300, 200);
  auto& gauge = ui.add<EnvironmentalGauge>(EnvironmentalMetric::depth);
  gauge.set_stale_timeout(2s);
  gauge.set_measurement({4.2, t0, DataQuality::valid});
  CHECK(ui.update(t0) && gauge.readout() == "4.2 m" && ui.next_wakeup() == t0 + 2s);
  gauge.set_measurement({4.2, t0 + 1s, DataQuality::valid}); // The same value, but fresh.
  ui.update(t0 + 1s);
  CHECK(ui.next_wakeup() == t0 + 3s && ui.update(t0 + 3s) && gauge.readout() == "4.2 m STALE");
  CHECK(ui.next_wakeup() == TimePoint::max());
  gauge.set_measurement({});
  CHECK(ui.update(t0 + 4s) && gauge.readout() == "—");
  gauge.set_reading(-3);
  CHECK(ui.update(t0 + 5s) && gauge.readout() == "INVALID");
}

void taps_and_long_presses() {
  Ui ui;
  ui.set_viewport(400, 200);
  auto& probe = ui.add<Probe>();
  probe.set_bounds({0, 0, 200, 200});
  int taps = 0, presses = 0;
  probe.on_tap = [&] { ++taps; };
  probe.on_long_press = [&] { ++presses; };
  ui.update(t0);

  // Outside every widget the application keeps the finger, even over a widget.
  CHECK(!ui.pointer_down(1, {300, 100}, t0) && !ui.pointer_move(1, {100, 100}, t0) && !ui.pointer_up(1, {100, 100}, t0));
  CHECK(!ui.covers({300, 100}) && ui.covers({100, 100}) && probe.seen.empty());

  CHECK(ui.pointer_down(1, {100, 100}, t0) && ui.pointer_move(1, {104, 103}, t0 + 50ms) && ui.pointer_up(1, {104, 103}, t0 + 90ms));
  CHECK(taps == 1);
  ui.pointer_down(1, {110, 100}, t0 + 200ms);
  ui.pointer_up(1, {110, 100}, t0 + 250ms);
  CHECK(taps == 1 && probe.count(Kind::double_tap) == 1);
  ui.pointer_down(1, {110, 100}, t0 + 400ms); // A third tap starts over.
  ui.pointer_up(1, {110, 100}, t0 + 450ms);
  CHECK(taps == 2 && probe.count(Kind::double_tap) == 1);

  ui.pointer_down(1, {100, 100}, t0 + 2s);
  CHECK(ui.next_wakeup() == t0 + 2s + Ui::long_press_delay);
  ui.update(t0 + 2499ms);
  CHECK(presses == 0);
  ui.update(t0 + 2500ms);
  CHECK(presses == 1);
  ui.pointer_up(1, {100, 100}, t0 + 3s);
  CHECK(taps == 2 && presses == 1);

  // A cancelled touch does nothing.
  ui.pointer_down(1, {100, 100}, t0 + 5s);
  ui.pointer_cancel();
  CHECK(!ui.pointer_up(1, {100, 100}, t0 + 5s) && taps == 2 && ui.next_wakeup() == TimePoint::max());

  // A widget can be removed from its own callback.
  auto& closing = ui.add<Probe>();
  closing.set_bounds({200, 0, 200, 200});
  std::unique_ptr<Widget> removed;
  closing.on_tap = [&] { removed = ui.remove(closing); };
  ui.pointer_down(1, {300, 100}, t0 + 6s);
  ui.pointer_up(1, {300, 100}, t0 + 6s);
  CHECK(removed.get() == &closing && !ui.covers({300, 100}));
  ui.key(Key::left); // The focused widget is gone.
}

void drags_and_pinches() {
  Ui ui;
  ui.set_viewport(400, 400);
  auto& probe = ui.add<Probe>(std::vector{Kind::drag_begin, Kind::pinch});
  ui.pointer_down(1, {100, 100}, t0);
  ui.pointer_move(1, {105, 100}, t0 + 10ms);
  CHECK(probe.count(Kind::drag_begin) == 0);
  ui.pointer_move(1, {120, 100}, t0 + 20ms);
  CHECK(probe.count(Kind::drag_begin) == 1 && probe.seen.back().delta == Point{20, 0});
  for (int i = 1; i <= 10; ++i) ui.pointer_move(1, {120.0f + 10.0f * static_cast<float>(i), 100}, t0 + 20ms + i * 10ms);
  ui.pointer_up(1, {220, 100}, t0 + 125ms);
  CHECK(probe.count(Kind::drag) >= 10 && probe.seen.back().kind == Kind::drag_end);
  CHECK(probe.seen.back().velocity.x > 500 && probe.seen.back().velocity.x < 1100 && probe.count(Kind::tap) == 0);

  probe.seen.clear();
  ui.pointer_down(1, {150, 200}, t0 + 1s);
  ui.pointer_down(2, {250, 200}, t0 + 1s);
  CHECK(ui.pointer_down(3, {300, 300}, t0 + 1s) && ui.pointer_move(3, {310, 300}, t0 + 1s)); // Ignored but kept.
  ui.pointer_move(2, {350, 200}, t0 + 1100ms);
  CHECK(probe.count(Kind::pinch) == 1 && probe.seen.back().scale == 2 && probe.seen.back().position == Point{250, 200});
  CHECK(ui.pointer_up(3, {310, 300}, t0 + 1200ms) && !ui.pointer_up(3, {310, 300}, t0 + 1200ms));
  ui.pointer_up(2, {350, 200}, t0 + 1200ms);
  ui.pointer_move(1, {50, 200}, t0 + 1300ms);
  ui.pointer_up(1, {50, 200}, t0 + 1300ms);
  CHECK(probe.count(Kind::pinch) == 1 && probe.count(Kind::tap) == 0 && probe.count(Kind::drag_begin) == 0);
}

// Calls back on one kind of gesture, and does not use any.
class Reactor : public Widget {
public:
  Reactor(Kind kind, std::function<void()> react) : kind_(kind), react_(std::move(react)) {}

protected:
  void draw(Frame&) override {}
  bool on_gesture(const Gesture& gesture) override {
    if (gesture.kind != kind_) return false;
    const auto react = react_; // The widget may be gone afterwards.
    react();
    return false;
  }

private:
  Kind kind_;
  std::function<void()> react_;
};

// Callbacks may remove the widget they belong to. The sanitizer build finds any later access.
void callbacks_remove_widgets() {
  for (const auto kind : {Kind::press, Kind::tap, Kind::double_tap, Kind::long_press, Kind::drag_begin, Kind::hover, Kind::leave,
                          Kind::wheel, Kind::key}) {
    Ui ui;
    ui.set_viewport(200, 200);
    Widget* self = nullptr;
    int reactions = 0;
    self = &ui.add<Reactor>(kind, [&] {
      ++reactions;
      ui.remove(*self);
    });
    ui.update(t0);
    if (kind == Kind::hover || kind == Kind::leave) {
      ui.hover({50, 50});
      // Pressing ends the hover, which removes the widget about to be pressed.
      CHECK(!ui.pointer_down(1, {50, 50}, t0));
    } else if (kind == Kind::wheel) {
      ui.wheel({50, 50}, {0, 1});
    } else if (kind == Kind::key) {
      ui.key(Key::home);
    } else {
      for (int tap = 0; tap < 2; ++tap) {
        ui.pointer_down(1, {50, 50}, t0 + tap * 100ms);
        if (kind == Kind::long_press) ui.update(t0 + 600ms);
        if (kind == Kind::drag_begin) ui.pointer_move(1, {90, 50}, t0 + 10ms);
        ui.pointer_up(1, {50, 50}, t0 + tap * 100ms + 20ms);
      }
    }
    CHECK(reactions == 1 && ui.children().empty());
    CHECK(!ui.pointer_down(1, {50, 50}, t0 + 5s) && !ui.pointer_up(1, {50, 50}, t0 + 5s));
  }

  // The usual way: a button that closes its own panel.
  Ui ui;
  ui.set_viewport(200, 200);
  auto& panel = ui.add<Grid>();
  auto& button = panel.add<Probe>();
  std::string note = "a capture that is too long to be stored in place";
  std::size_t length = 0;
  button.on_tap = [&ui, &panel, &length, note] {
    ui.remove(panel);
    length = note.size();
  };
  ui.update(t0);
  CHECK(ui.pointer_down(1, {50, 50}, t0) && ui.pointer_up(1, {50, 50}, t0 + 50ms));
  CHECK(ui.children().empty() && length == note.size());
}

void callbacks_cancel_gestures() {
  for (const auto kind : {Kind::drag_begin, Kind::drag, Kind::drag_end}) {
    Ui ui;
    ui.set_viewport(200, 200);
    class Canceller : public Probe {
    public:
      Canceller(Ui& ui, Kind kind) : Probe({Kind::drag_begin, Kind::drag, Kind::drag_end, Kind::pinch}), ui_(ui), kind_(kind) {}

    protected:
      bool on_gesture(const Gesture& gesture) override {
        if (gesture.kind == kind_ && !std::exchange(cancelled_, true)) ui_.pointer_cancel();
        return Probe::on_gesture(gesture);
      }

    private:
      Ui& ui_;
      Kind kind_;
      bool cancelled_ = false;
    };
    auto& probe = ui.add<Canceller>(ui, kind);
    ui.update(t0);
    ui.pointer_down(1, {50, 50}, t0);
    ui.pointer_move(1, {80, 50}, t0 + 10ms);
    ui.pointer_move(1, {90, 50}, t0 + 20ms);
    ui.pointer_down(2, {150, 50}, t0 + 30ms); // Ends a drag, to begin a pinch.
    ui.pointer_move(2, {160, 50}, t0 + 40ms);
    CHECK(probe.count(Kind::pinch) == 0);
    ui.pointer_up(1, {90, 50}, t0 + 50ms);
    ui.pointer_up(2, {160, 50}, t0 + 60ms);
    // Everything works again.
    probe.seen.clear();
    CHECK(ui.pointer_down(3, {50, 50}, t0 + 2s) && ui.pointer_up(3, {50, 50}, t0 + 2s + 50ms) && probe.count(Kind::tap) == 1);
  }
}

// The application never sees the end of a touch that began on a widget.
void removed_widgets_keep_their_touches() {
  Ui ui;
  ui.set_viewport(200, 200);
  auto& probe = ui.add<Probe>(std::vector{Kind::pinch});
  ui.update(t0);
  CHECK(ui.pointer_down(1, {50, 50}, t0) && ui.pointer_down(2, {90, 50}, t0));
  ui.remove(probe);
  CHECK(ui.pointer_move(1, {60, 50}, t0 + 10ms) && ui.pointer_move(2, {95, 50}, t0 + 10ms));
  CHECK(ui.pointer_up(1, {60, 50}, t0 + 20ms) && ui.pointer_up(2, {95, 50}, t0 + 20ms));
  CHECK(!ui.pointer_move(1, {60, 50}, t0 + 30ms) && !ui.pointer_up(1, {60, 50}, t0 + 30ms));
  CHECK(!ui.pointer_down(1, {50, 50}, t0 + 1s) && !ui.pointer_move(1, {60, 50}, t0 + 1s));
}

void double_taps_need_one_widget() {
  Ui ui;
  ui.set_viewport(200, 200);
  auto &left = ui.add<Probe>(), &right = ui.add<Probe>();
  left.set_bounds({0, 0, 100, 200});
  right.set_bounds({100, 0, 100, 200});
  int taps = 0;
  right.on_tap = [&] { ++taps; };
  ui.update(t0);
  const auto tap = [&](float x, TimePoint time) {
    ui.pointer_down(1, {x, 50}, time);
    ui.pointer_up(1, {x, 50}, time + 20ms);
  };
  tap(95, t0);
  tap(105, t0 + 100ms);
  CHECK(right.count(Kind::double_tap) == 0 && taps == 1);
  tap(105, t0 + 200ms);
  CHECK(right.count(Kind::double_tap) == 1);
}

void layout_changes_redraw_once() {
  Ui ui;
  ui.set_viewport(200, 200);
  auto& gauge = ui.add<CompassGauge>();
  ui.update(t0);
  gauge.set_bounds({500, 0, 100, 100});
  CHECK(ui.update(t0 + 1s) && ui.draw_list().primitives().size() == 1); // Only the background is left.
  gauge.set_heading_deg(5);
  CHECK(!ui.update(t0 + 2s) && ui.next_wakeup() == TimePoint::max());
  gauge.set_bounds({0, 0, 100, 100});
  CHECK(ui.update(t0 + 3s) && ui.draw_list().primitives().size() > 10);
  gauge.set_bounds({});
  CHECK(ui.update(t0 + 4s) && ui.draw_list().primitives().size() == 1);
  gauge.set_bounds({-10, -10, 100, 100});

  // A minimized window does not keep the application awake.
  ui.set_viewport(0, 0);
  ui.update(t0 + 5s);
  CHECK(!ui.update(t0 + 6s) && ui.next_wakeup() == TimePoint::max());
  ui.set_viewport(200, 200);
  CHECK(ui.update(t0 + 7s) && ui.draw_list().primitives().size() > 10);
}

void grids() {
  for (const Point size : {Point{1024, 600}, Point{600, 1024}, Point{320, 240}, Point{2560, 400}}) {
    Ui ui;
    ui.set_viewport(size.x, size.y);
    auto& grid = ui.add<Grid>();
    std::vector<Widget*> cells;
    for (int i = 0; i < 7; ++i) cells.push_back(&grid.add<CompassGauge>());
    grid.set_span(*cells[2], 2);
    for (std::size_t i = 0; i < cells.size(); ++i) {
      const auto& a = cells[i]->bounds();
      CHECK(!a.empty() && a.x >= 0 && a.y >= 0 && a.right() <= size.x + 0.01f && a.bottom() <= size.y + 0.01f);
      for (std::size_t j = 0; j < i; ++j) {
        const auto& b = cells[j]->bounds();
        CHECK(a.x >= b.right() || b.x >= a.right() || a.y >= b.bottom() || b.y >= a.bottom());
      }
    }
    // The last row reaches the right edge.
    CHECK(std::abs(cells.back()->bounds().right() - (size.x - 8)) < 0.01f);
  }
  Ui ui;
  ui.set_viewport(400, 200);
  auto& grid = ui.add<Grid>(2);
  grid.set_gap(0);
  grid.set_padding(0);
  auto &left = grid.add<Probe>(), &right = grid.add<Probe>();
  CHECK(left.bounds() == Rect{0, 0, 200, 200} && right.bounds() == Rect{200, 0, 200, 200});
  ui.update(t0 + 1h);
  grid.set_padding(5000); // Nothing is left to see.
  CHECK(ui.update(t0 + 2h));
  grid.set_padding(0);
  const auto removed = grid.remove(left);
  CHECK(removed && right.bounds() == Rect{0, 0, 400, 200});
}

TimePoint settle(Ui& ui, TimePoint now) {
  for (int i = 0; i < 100 && ui.next_wakeup() != TimePoint::max(); ++i) ui.update(now += 16ms);
  CHECK(ui.next_wakeup() == TimePoint::max());
  return now;
}

void pages() {
  Ui ui;
  ui.set_viewport(400, 300);
  auto& pages = ui.add<Pages>();
  std::vector<CompassGauge*> gauges;
  for (int i = 0; i < 3; ++i) gauges.push_back(&pages.add<CompassGauge>());
  auto now = settle(ui, t0);
  gauges[2]->set_heading_deg(3);
  CHECK(!ui.update(now)); // Off screen.

  const auto swipe = [&](float from, float to) {
    ui.pointer_down(1, {from, 100}, now);
    for (int i = 1; i <= 10; ++i) {
      now += 16ms;
      ui.pointer_move(1, {std::lerp(from, to, static_cast<float>(i) / 10), 101}, now);
      ui.update(now);
    }
    ui.pointer_up(1, {to, 101}, now);
    now = settle(ui, now);
  };
  swipe(350, 50);
  CHECK(pages.page() == 1 && gauges[1]->bounds().x == 0 && gauges[0]->bounds().x == -400);
  swipe(200, 230); // Too short and slow.
  CHECK(pages.page() == 1);
  swipe(50, 350);
  swipe(50, 350);
  CHECK(pages.page() == 0);
  // The strip under the pages, either side of its middle.
  ui.pointer_down(1, {300, 290}, now);
  ui.pointer_up(1, {300, 290}, now);
  now = settle(ui, now);
  CHECK(pages.page() == 1);
  CHECK(ui.key(Key::right) && pages.page() == 2 && !ui.key(Key::right) && ui.key(Key::left) && pages.page() == 1);
  now = settle(ui, now);
  pages.set_page(0, false);
  CHECK(ui.update(now) && ui.next_wakeup() == TimePoint::max() && gauges[0]->bounds().x == 0);

  // Pages that ignore touches do not react to them between their children either.
  pages.set_touch_enabled(false);
  const auto dots = Point{ui.bounds().width / 2, ui.bounds().bottom() - 2};
  CHECK(!ui.covers(dots));
}

void themes() {
  Ui ui;
  ui.set_viewport(300, 200);
  ui.set_background_visible(false);
  auto &first = ui.add<Probe>(), &second = ui.add<Probe>();
  second.set_theme(std::make_shared<Theme>(Theme::night()));
  ui.set_theme(Theme::day());
  ui.update(t0);
  CHECK(ui.draw_list().primitives().size() == 2);
  CHECK(ui.draw_list().primitives()[0].fill == Theme::day().panel && ui.draw_list().primitives()[1].fill == Theme::night().panel);
  CHECK(first.bounds() == second.bounds());
}

#ifdef UWD_TEST_DEMO
// Every instrument at once: once buffers have grown, neither new data nor drawing allocates.
void steady_state_does_not_allocate(Language language) {
  Ui ui;
  ui.set_language(language);
  ui.set_viewport(1024, 600);
  auto now = ReadingClock::now();
  Demo demo(ui, now, std::chrono::sys_days(std::chrono::year(2026) / 6 / 24));
  const auto round = [&](int updates) {
    for (std::size_t page = 0; page < 5; ++page) {
      demo.pages().set_page(page, false);
      for (int i = 0; i < updates; ++i) {
        demo.update(now += Demo::interval);
        CHECK(ui.update(now));
      }
    }
  };
  for (int i = 0; i < 3 * 60 * 20; ++i) demo.update(now += Demo::interval); // Fill two minutes of retention.
  round(400);
  const auto before = allocations.load();
  round(200);
  CHECK(allocations.load() == before);
}

void controls_do_not_allocate(Language language) {
  Ui ui;
  ui.set_language(language);
  ui.set_viewport(400, 600);
  ControlsDemo demo(ui);
  auto& tabs = demo.build(ui);
  ui.add<Keyboard>();
  auto now = t0;
  for (std::size_t tab = 0; tab < 3; ++tab) {
    tabs.set_tab(tab, false);
    if (tab == 0) ui.key(Key::tab); // A text field with a caret that blinks, and the keyboard.
    const auto draw = [&](int frames) {
      for (int i = 0; i < frames; ++i) {
        tabs.invalidate();
        CHECK(ui.update(now += 100ms));
      }
    };
    draw(20);
    CHECK(ui.text_request().has_value() == (tab == 0));
    const auto before = allocations.load();
    draw(20);
    CHECK(allocations.load() == before);
  }
}
#endif

} // namespace

int main() {
  redraws_only_when_needed();
  readings_become_stale();
  taps_and_long_presses();
  drags_and_pinches();
  callbacks_remove_widgets();
  callbacks_cancel_gestures();
  removed_widgets_keep_their_touches();
  double_taps_need_one_widget();
  layout_changes_redraw_once();
  grids();
  pages();
  themes();
#ifdef UWD_TEST_DEMO
  steady_state_does_not_allocate(Language::en);
  steady_state_does_not_allocate(Language::ar);
  controls_do_not_allocate(Language::en);
  controls_do_not_allocate(Language::ar);
#endif
  return test::result();
}
