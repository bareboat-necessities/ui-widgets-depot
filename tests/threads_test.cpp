// Copyright (c) 2026 Mikhail Grushinskiy

// One thread owns a widget tree, but several trees may live on threads of their
// own. They share the font, themes and the counter of frames.

#include "test.hpp"
#include "uwd/software_renderer.hpp"
#include "uwd/uwd.hpp"

#include <algorithm>
#include <barrier>
#include <cstdint>
#include <memory>
#include <mutex>
#include <string>
#include <thread>
#include <vector>

using namespace uwd;
using namespace std::chrono_literals;

namespace {

constexpr int thread_count = 4, frame_count = 60;

struct Result {
  std::vector<std::uint8_t> pixels;
  std::vector<std::uint64_t> revisions;
  bool typed = false;
};

// A dashboard with a form, driven for some seconds.
Result run(Language language, const std::shared_ptr<const Theme>& theme) {
  Ui ui;
  ui.set_language(language);
  ui.set_viewport(320, 480);
  auto& tabs = ui.add<Tabs>();
  auto& grid = tabs.add_tab<Grid>("Dashboard");
  grid.set_theme(theme);
  auto& compass = grid.add<CompassGauge>();
  auto& chart = grid.add<MotionChart>(MotionChart::Motion::heave);
  auto& form = tabs.add_tab<Form>("Form");
  auto& name = form.add_field<TextInput>("Name");
  form.add_field<Dropdown>("Type", std::vector<Label>{"Sloop", "Ketch"});
  ui.add<Keyboard>();
  Result result;
  auto now = TimePoint{} + 1000s;
  for (int frame = 0; frame < frame_count; ++frame) {
    compass.set_heading_deg(frame);
    chart.append_sample(now, frame % 7);
    if (frame == frame_count / 2) tabs.set_tab(1);
    if (frame == frame_count - 5) ui.focus(&name), ui.text("سلام 7");
    if (ui.update(now += 50ms)) result.revisions.push_back(ui.draw_list().revision());
  }
  result.typed = name.text() == "سلام 7";
  result.pixels.resize(320 * 480 * 4);
  render_software(ui.draw_list(), default_font(), {result.pixels.data(), 320, 480, 320 * 4});
  return result;
}

void trees_on_several_threads() {
  const auto theme = std::make_shared<const Theme>(Theme::night());
  std::vector<Result> results(thread_count);
  std::barrier start(thread_count);
  {
    std::vector<std::thread> threads;
    for (auto& result : results)
      threads.emplace_back([&] {
        start.arrive_and_wait(); // Together also for the first use of the font.
        result = run(Language::ar, theme);
      });
    for (auto& thread : threads) thread.join();
  }
  std::vector<std::uint64_t> revisions;
  for (const auto& result : results) {
    CHECK(result.typed && result.pixels == results.front().pixels);
    revisions.insert(revisions.end(), result.revisions.begin(), result.revisions.end());
  }
  // No renderer takes a frame of one tree for that of another.
  std::ranges::sort(revisions);
  CHECK(!revisions.empty() && std::ranges::adjacent_find(revisions) == revisions.end());
  CHECK(theme.use_count() == 1);
}

// A thread that reads sensors hands its data over, as the README asks for.
void readings_from_another_thread() {
  std::mutex mutex;
  std::vector<double> queue;
  Ui ui;
  ui.set_viewport(320, 240);
  auto& compass = ui.add<CompassGauge>();
  std::thread sensor([&] {
    for (int i = 1; i <= 200; ++i) {
      const std::scoped_lock lock(mutex);
      queue.push_back(i);
    }
  });
  double last = 0;
  for (auto now = TimePoint{} + 1000s; last < 200; now += 16ms) {
    std::vector<double> batch;
    {
      const std::scoped_lock lock(mutex);
      batch.swap(queue);
    }
    if (batch.empty()) std::this_thread::yield();
    for (const double heading : batch) compass.set_heading_deg(last = heading);
    ui.update(now);
  }
  sensor.join();
  CHECK(compass.readout().find("200") != std::string_view::npos);
}

// A finished frame can be drawn by several threads at once.
void one_frame_on_several_threads() {
  Ui ui;
  ui.set_viewport(200, 200);
  ui.add<CompassGauge>().set_heading_deg(45);
  ui.update(TimePoint{} + 1000s);
  const auto draw = [&] {
    std::vector<std::uint8_t> pixels(200 * 200 * 4);
    render_software(ui.draw_list(), default_font(), {pixels.data(), 200, 200, 200 * 4});
    return pixels;
  };
  const auto expected = draw();
  std::vector<std::vector<std::uint8_t>> copies(thread_count);
  {
    std::vector<std::thread> threads;
    for (auto& copy : copies) threads.emplace_back([&] { copy = draw(); });
    for (auto& thread : threads) thread.join();
  }
  for (const auto& copy : copies) CHECK(copy == expected);
}

} // namespace

int main() {
  trees_on_several_threads(); // First, while nothing shared exists.
  readings_from_another_thread();
  one_frame_on_several_threads();
  return test::result();
}
