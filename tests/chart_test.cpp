// Copyright (c) 2026 Mikhail Grushinskiy

// History, forecasts, clocks and touch inspection of the time-series chart.

#include "test.hpp"
#include "uwd/uwd.hpp"

#include <algorithm>
#include <random>
#include <tuple>
#include <utility>

using namespace uwd;
using namespace std::chrono_literals;
using Chart = TimeSeriesChart;
using Wall = Chart::WallTime;

namespace {

const Wall w0 = std::chrono::sys_days(std::chrono::year(2026) / 6 / 24);
const TimePoint t0 = TimePoint{} + 1000s;

bool near(double a, double b, double tolerance = 1e-4) { return std::abs(a - b) <= tolerance; }

Chart::Options options(Chart::Scale scale = Chart::Scale::automatic) { return {"TEST", " u", 0.1, 1, scale}; }

std::optional<double> value_at(const Chart& chart, auto time) {
  const auto item = chart.inspect_at(time);
  return item ? std::optional(item->value) : std::nullopt;
}

void ordered_samples() {
  Chart chart(options());
  chart.set_clock_mode(Chart::ClockMode::manual);
  CHECK(chart.append_sample(t0, 1) && chart.append_sample(t0 + 1s, 2) && !chart.append_sample(t0, 5));
  CHECK(chart.append_sample(t0 + 1s, 3) && chart.sample_count() == 2); // Replaces.
  CHECK(!chart.append_observation(w0, 1) && !chart.set_predictions({w0, w0 + 1h}, {}));
  CHECK(chart.append_sample(t0 + 2s, std::nullopt) && chart.append_sample(t0 + 3s, 4));
  CHECK(chart.advance_display_time(t0 + 10s) && !chart.advance_display_time(t0 + 9s) && !chart.advance_display_time(w0));
  CHECK(value_at(chart, t0 + 400ms) == 1.0 && value_at(chart, t0 + 600ms) == 3.0);
  CHECK(!chart.inspect_at(t0 + 1500ms) && !chart.inspect_at(t0 + 2s) && value_at(chart, t0 + 3s) == 4.0);
  CHECK(!chart.inspect_at(t0 + 4s) && !chart.inspect_at(w0));

  // The window bounds the history, and so does the capacity.
  CHECK(chart.append_sample(t0 + 21s, 5) && chart.sample_count() == 4);
  chart.set_sample_capacity(2);
  CHECK(chart.sample_count() == 2);
  for (int i = 0; i < 100; ++i) chart.append_sample(t0 + 22s + i * 1ms, i);
  CHECK(chart.sample_count() == 2 && value_at(chart, t0 + 3s) == std::nullopt);
  chart.clear();
  CHECK(chart.sample_count() == 0 && chart.append_observation(w0, 1));
}

// Late observations end up as if they had arrived in order.
void late_observations() {
  std::mt19937 random(7);
  std::vector<Chart::Observation> all;
  for (int i = 0; i < 500; ++i)
    all.push_back({w0 + i * 1s, Reading<double>::measured(i % 37 == 0 ? std::optional<double>() : (i * 97) % 360)});
  for (const auto scale : {Chart::Scale::automatic, Chart::Scale::continuous_degrees, Chart::Scale::bearing_degrees}) {
    Chart ordered(options(scale)), shuffled(options(scale)), batched(options(scale));
    for (auto* chart : {&ordered, &shuffled, &batched}) {
      chart->set_window(1000s);
      chart->set_clock_mode(Chart::ClockMode::manual);
    }
    for (const auto& item : all) CHECK(ordered.append_observation(item.time, item.reading));
    auto mixed = all;
    std::ranges::shuffle(mixed, random);
    for (const auto& item : mixed) CHECK(shuffled.append_observation(item.time, item.reading));
    CHECK(batched.append_observations(std::span(mixed).first(200)) && batched.append_observations(std::span(mixed).subspan(150)));
    for (auto* chart : {&ordered, &shuffled, &batched}) chart->advance_display_time(w0 + 600s);
    CHECK(shuffled.sample_count() == 500 && batched.sample_count() == 500);
    for (const auto& item : all) {
      const auto expected = value_at(ordered, item.time);
      CHECK(expected == value_at(shuffled, item.time) && expected == value_at(batched, item.time));
    }
  }
}

void unwraps_angles() {
  Chart chart(options(Chart::Scale::continuous_degrees));
  chart.set_clock_mode(Chart::ClockMode::manual);
  int i = 0;
  for (double angle : {350.0, 10.0, 170.0, 190.0, 350.0, 5.0}) chart.append_sample(t0 + i++ * 1s, angle);
  chart.advance_display_time(t0 + 10s);
  CHECK(near(*value_at(chart, t0), -10) && near(*value_at(chart, t0 + 1s), 10) && near(*value_at(chart, t0 + 3s), 190));
  CHECK(near(*value_at(chart, t0 + 4s), 350) && near(*value_at(chart, t0 + 5s), 365));
  // A gap starts a new run.
  chart.append_sample(t0 + 6s, std::nullopt);
  chart.append_sample(t0 + 7s, 20);
  CHECK(near(*value_at(chart, t0 + 7s), 20));
}

void forecasts() {
  Chart chart(options());
  chart.set_window(1h);
  chart.set_clock_mode(Chart::ClockMode::manual);
  const auto curve = [](Wall start, double base) {
    std::vector<Chart::Prediction> values;
    for (int i = 0; i <= 6; ++i) values.push_back({start + i * 10min, base + i});
    return values;
  };
  CHECK(chart.set_predictions({w0, w0 + 2h}, curve(w0, 10)));
  CHECK(chart.set_predictions({w0 + 20min, w0 + 40min, w0 + 25min}, curve(w0 + 20min, 50)));
  CHECK(chart.set_predictions({w0 + 20min, w0 + 40min, w0 + 25min}, curve(w0 + 20min, 60))); // Replaces.
  CHECK(chart.forecast_issue_count() == 2);
  CHECK(!chart.set_predictions({w0, w0}, curve(w0, 1)) && !chart.set_predictions({w0, w0 + 1h}, {{w0 + 1min, 1.0}, {w0 + 1min, 2.0}}));
  CHECK(!chart.set_predictions({w0, w0 + 1h}, curve(w0, 1), {{w0 + 2h, 1, Chart::EventKind::high_tide}}));

  chart.advance_display_time(w0 + 1min);
  const auto item = chart.inspect_at(w0 + 15min);
  CHECK(chart.has_active_forecast() && item && item->predicted && item->interpolated && near(item->value, 11.5));
  CHECK(!chart.inspect_at(w0 + 61min));
  chart.advance_display_time(w0 + 24min); // Generated but not yet available.
  CHECK(near(*value_at(chart, w0 + 30min), 13));
  chart.advance_display_time(w0 + 25min);
  CHECK(near(*value_at(chart, w0 + 30min), 61));
  chart.advance_display_time(w0 + 40min); // Expired. The superseded issue does not return.
  CHECK(!chart.has_active_forecast() && !chart.inspect_at(w0 + 50min));

  // Replay shows the forecast of that time.
  chart.append_observation(w0, 1);
  chart.set_clock_mode(Chart::ClockMode::replay);
  CHECK(chart.seek(w0 + 10min) && near(*value_at(chart, w0 + 30min), 13));
  CHECK(!chart.seek(t0));

  CHECK(chart.set_forecast_retention({.max_issues = 1}) && chart.forecast_issue_count() == 1);
  CHECK(!chart.set_forecast_retention({.max_issues = 0}));
  chart.clear_forecast();
  CHECK(chart.forecast_issue_count() == 0 && chart.sample_count() == 1);

  Chart steady(options());
  CHECK(!steady.set_forecast(t0, 10s, {{t0 + 2s, 1.0}, {t0 + 1s, 2.0}}));
  steady.set_clock_mode(Chart::ClockMode::manual);
  CHECK(steady.set_forecast(t0, 10s, {{t0 + 1s, 1.0}, {t0 + 5s, 2.0}, {t0 + 60s, 9.0}}));
  steady.advance_display_time(t0);
  CHECK(value_at(steady, t0 + 5s) == 2.0 && !steady.inspect_at(t0 + 60s));
}

void replay_clock() {
  Chart chart(options());
  auto clock = t0;
  chart.set_clock_sources({[&] { return clock; }, {}});
  chart.append_sample(t0, 1);
  CHECK(chart.monotonic_display_time() == t0 && !chart.absolute_display_time() && !chart.resume_replay());
  chart.set_clock_mode(Chart::ClockMode::replay);
  CHECK(chart.seek(t0 - 5s) && chart.resume_replay(2) && !chart.resume_replay(0));
  clock += 3s;
  CHECK(chart.monotonic_display_time() == t0 + 1s);
  chart.pause_replay();
  clock += 3s;
  CHECK(chart.monotonic_display_time() == t0 + 1s && !chart.replay_running());
  chart.set_clock_mode(Chart::ClockMode::live);
  CHECK(chart.monotonic_display_time() == clock);
}

void touch() {
  Ui ui;
  ui.set_viewport(420, 200);
  auto& chart = ui.add<Chart>(options());
  auto clock = t0;
  chart.set_clock_sources({[&] { return clock; }, {}});
  chart.set_history_retention(100s);
  for (int i = 0; i <= 80; ++i) chart.append_sample(t0 - 80s + i * 1s, i);
  auto now = ReadingClock::now();
  const auto tap = [&](Point at) {
    now += 1s;
    ui.pointer_down(1, at, now);
    ui.pointer_up(1, at, now);
    ui.update(now);
  };
  ui.update(now);
  CHECK(chart.readout() == "80.0 u");
  tap({230, 100});
  CHECK(chart.readout() == "80.0 u"); // Off by default.
  chart.set_interaction_enabled(true);
  tap({231.5f, 100}); // The middle of a window of 20 s.
  CHECK(chart.readout() == "MEASURED · −10 s · 70.0 u");
  ui.pointer_down(1, {231.5f, 100}, now + 100ms);
  ui.pointer_up(1, {231.5f, 100}, now + 100ms); // Too late for the first tap, which was handled a second later.
  chart.reset_view();
  ui.update(now);
  CHECK(chart.readout() == "80.0 u" && chart.following_clock());

  // Dragging right by half the plot reveals ten older seconds.
  now += 1s;
  ui.pointer_down(1, {100, 100}, now);
  ui.pointer_move(1, {266.5f, 100}, now + 20ms);
  ui.pointer_up(1, {266.5f, 100}, now + 20ms);
  CHECK(!chart.following_clock());
  tap({231.5f, 100});
  CHECK(chart.readout() == "MEASURED · −20 s · 60.0 u");
  ui.key(Key::home);
  CHECK(chart.following_clock());

  // Spreading two fingers zooms in around the point between them.
  now += 1s;
  ui.pointer_down(1, {181.5f, 100}, now);
  ui.pointer_down(2, {281.5f, 100}, now);
  ui.pointer_move(1, {131.5f, 100}, now);
  ui.pointer_move(2, {331.5f, 100}, now);
  ui.pointer_up(1, {131.5f, 100}, now);
  ui.pointer_up(2, {331.5f, 100}, now);
  tap({66, 100});
  CHECK(chart.readout() == "MEASURED · −15 s · 65.0 u");
  CHECK(!chart.zoom_view(0) && chart.zoom_view(0.001) && !chart.zoom_view(0.5)); // Never wider than the window.
  chart.set_interaction_enabled(false);
  CHECK(chart.following_clock());

  // An inspected view returns to live by itself.
  chart.set_interaction_enabled(true);
  chart.set_return_to_live_after(std::chrono::duration<double>(0.001));
  chart.zoom_view(2);
  const auto due = ReadingClock::now() + 5ms;
  while (ReadingClock::now() < due) {}
  ui.update(ReadingClock::now());
  CHECK(chart.following_clock() && chart.readout() == "80.0 u");
}

// A dense history costs a bounded number of shapes and keeps its peaks.
void dense_history() {
  Ui ui;
  ui.set_viewport(420, 200);
  auto& chart = ui.add<Chart>(options());
  chart.set_clock_mode(Chart::ClockMode::manual);
  chart.set_sample_capacity(250000);
  for (int i = 0; i < 200000; ++i) chart.append_sample(t0 + i * 100us, i == 123456 ? 50 : i % 2);
  chart.advance_display_time(t0 + 20s);
  ui.update(t0);
  CHECK(chart.sample_count() == 200000 && ui.draw_list().primitives().size() < 1600);
  float highest = 1000;
  for (const auto& shape : ui.draw_list().primitives())
    if (shape.kind == Primitive::line && shape.fill == Theme::dusk().blue) highest = std::min({highest, shape.a[1], shape.a[3]});
  CHECK(near(highest, 50, 0.6)); // The spike touches the top of the plot.
}

void idle_scheduling() {
  Ui ui;
  ui.set_viewport(420, 200);
  auto& chart = ui.add<Chart>(options());
  ui.update(ReadingClock::now());
  CHECK(ui.next_wakeup() == TimePoint::max()); // Nothing to scroll.
  chart.append_sample(ReadingClock::now(), 1);
  const auto now = ReadingClock::now();
  CHECK(ui.update(now) && ui.next_wakeup() >= now + 39ms && ui.next_wakeup() <= now + 100ms);
  chart.set_window(24h);
  const auto later = ReadingClock::now() + 1s;
  ui.update(later);
  CHECK(ui.next_wakeup() > later + 60s); // A day moves by a pixel every few minutes.
}

// Corrections neither turn a continuous angle round nor detach its forecast.
void corrected_angles() {
  for (const bool batch : {false, true}) {
    Chart chart(options(Chart::Scale::continuous_degrees));
    chart.set_window(1s);
    chart.set_clock_mode(Chart::ClockMode::manual);
    const auto add = [&](Wall time, double value) {
      const Chart::Observation item{time, Reading<double>::measured(value)};
      CHECK(batch ? chart.append_observations({&item, 1}) : chart.append_observation(time, value));
    };
    add(w0, 170);
    add(w0 + 1s, -170);
    add(w0 + 2s, -150);
    chart.advance_display_time(w0 + 2s);
    CHECK(value_at(chart, w0 + 1s) == 190.0 && value_at(chart, w0 + 2s) == 210.0);
    add(w0 + 1s, -170); // The first sample left in the window.
    CHECK(value_at(chart, w0 + 1s) == 190.0 && value_at(chart, w0 + 2s) == 210.0);
    add(w0 + 1s, 175);
    CHECK(value_at(chart, w0 + 1s) == 175.0 && value_at(chart, w0 + 2s) == 210.0);

    Chart forecast(options(Chart::Scale::continuous_degrees));
    forecast.set_clock_mode(Chart::ClockMode::manual);
    const auto update = [&](Wall time, double value) {
      const Chart::Observation item{time, Reading<double>::measured(value)};
      CHECK(batch ? forecast.append_observations({&item, 1}) : forecast.append_observation(time, value));
    };
    update(w0, 0);
    update(w0 + 1s, 170);
    CHECK(forecast.set_predictions({w0 + 1s, w0 + 1h}, {{w0 + 2s, -170}, {w0 + 3s, -165}}));
    forecast.advance_display_time(w0 + 1s);
    CHECK(value_at(forecast, w0 + 2s) == 190.0);
    update(w0 + 1s, -160);
    CHECK(value_at(forecast, w0 + 2s) == -170.0 && value_at(forecast, w0 + 3s) == -165.0);
  }
}

std::size_t traces(const Ui& ui, Color color) {
  return static_cast<std::size_t>(std::ranges::count_if(ui.draw_list().primitives(), [&](const Primitive& shape) {
    return shape.kind == Primitive::line && shape.fill == color;
  }));
}

// A view between two samples shows the line that joins them.
void view_between_samples() {
  Ui ui;
  ui.set_viewport(420, 200);
  auto& chart = ui.add<Chart>(options());
  chart.set_clock_mode(Chart::ClockMode::manual);
  chart.append_sample(t0, 0);
  chart.append_sample(t0 + 20s, 20);
  chart.advance_display_time(t0 + 20s);
  CHECK(chart.zoom_view(4));
  ui.update(t0);
  CHECK(traces(ui, Theme::dusk().blue) == 1);
  float low = 0, high = 0;
  for (const auto& shape : ui.draw_list().primitives())
    if (shape.kind == Primitive::line && shape.fill == Theme::dusk().blue) std::tie(low, high) = std::pair(shape.a[1], shape.a[3]);
  CHECK(near(low, 153, 0.1) && near(high, 50, 0.1)); // From 7.5 to 12.5, across the whole plot.
  chart.clear();
  chart.append_sample(t0, 0);
  chart.append_sample(t0 + 10s, std::nullopt);
  chart.append_sample(t0 + 20s, 20);
  chart.advance_display_time(t0 + 20s);
  chart.zoom_view(4);
  ui.update(t0 + 1s);
  CHECK(traces(ui, Theme::dusk().blue) == 0);
}

// Everything that moves by itself asks for its next frame.
void scheduled_changes() {
  auto wall = w0;
  auto now = ReadingClock::now();
  const auto make = [&](Ui& ui) -> Chart& {
    ui.set_viewport(420, 200);
    auto& chart = ui.add<Chart>(options());
    chart.set_window(1h);
    chart.set_future_window(1h);
    chart.set_clock_sources({[&] { return now; }, [&] { return wall; }});
    return chart;
  };
  {
    Ui ui;
    auto& chart = make(ui); // Its first prediction comes into view after an hour.
    CHECK(chart.set_predictions({w0, w0 + 4h}, {{w0 + 2h, 1}, {w0 + 3h, 2}}));
    ui.update(now);
    CHECK(ui.next_wakeup() > now + 59min && ui.next_wakeup() < now + 61min);
    wall += ui.next_wakeup() - now;
    now = ui.next_wakeup();
    CHECK(ui.update(now) && ui.next_wakeup() < now + 1min);
    wall = w0;
  }
  {
    Ui ui;
    auto& chart = make(ui); // The present moves through a view that stays.
    chart.append_observation(w0 - 1h, 1);
    chart.append_observation(w0 - 30min, 1);
    CHECK(chart.set_predictions({w0, w0 + 4h}, {{w0, 1}, {w0 + 3h, 2}}));
    chart.set_return_to_live_after(0s);
    CHECK(chart.zoom_view(4) && !chart.following_clock());
    ui.update(now);
    CHECK(ui.next_wakeup() < now + 1min);
    // Nothing moves in a view of the past with absolute times.
    CHECK(chart.pan_view(-1));
    CHECK(ui.update(now) && ui.next_wakeup() > now + 10min);
  }
  {
    Ui ui;
    ui.set_viewport(420, 200);
    auto& chart = ui.add<Chart>(options()); // The labels count the seconds since.
    for (int i = 0; i <= 20; ++i) chart.append_sample(ReadingClock::now() - 20s + i * 1s, i);
    chart.set_return_to_live_after(0s);
    CHECK(chart.zoom_view(2));
    const auto time = ReadingClock::now();
    ui.update(time);
    CHECK(ui.next_wakeup() > time && ui.next_wakeup() <= time + 1s);
  }
  {
    Ui ui;
    auto& chart = make(ui);
    chart.set_clock_mode(Chart::ClockMode::manual);
    chart.append_observation(w0, 1);
    chart.advance_display_time(w0);
    chart.set_return_to_live_after(48h);
    CHECK(chart.zoom_view(2));
    ui.update(now);
    CHECK(ui.next_wakeup() > now + 47h);
  }
}

// After the clock is set back, the value on display is as old as itself.
void staleness_of_the_displayed_sample() {
  Ui ui;
  ui.set_viewport(420, 200);
  auto& chart = ui.add<Chart>(options());
  const auto now = ReadingClock::now();
  auto wall = w0 + 20s;
  chart.set_clock_sources({{}, [&] { return wall; }});
  chart.set_stale_timeout(5s);
  chart.append_observation(w0, Reading<double>{1.0, now - 20s, DataQuality::valid});
  chart.append_observation(w0 + 20s, Reading<double>{2.0, now, DataQuality::valid});
  ui.update(now);
  CHECK(chart.readout() == "2.0 u");
  wall = w0 + 10s;
  chart.invalidate();
  ui.update(now);
  CHECK(chart.readout() == "1.0 u STALE");
}

} // namespace

int main() {
  ordered_samples();
  late_observations();
  unwraps_angles();
  forecasts();
  replay_clock();
  touch();
  dense_history();
  idle_scheduling();
  corrected_angles();
  view_between_samples();
  scheduled_changes();
  staleness_of_the_displayed_sample();
  return test::result();
}
