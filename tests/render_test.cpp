// Copyright (c) 2026 Mikhail Grushinskiy

// The software renderer against shapes with known coverage, and every instrument without data.

#include "test.hpp"
#include "uwd/software_renderer.hpp"
#include "uwd/uwd.hpp"

#include <algorithm>
#include <array>
#include <functional>
#include <limits>
#include <memory>
#include <string_view>

using namespace uwd;
using namespace std::chrono_literals;

namespace {

constexpr Color white = rgb(0xffffff), red = rgb(0xff0000), blue = rgb(0x0000ff);

struct Canvas {
  static constexpr int size = 100;
  std::vector<std::uint8_t> pixels = std::vector<std::uint8_t>(size * size * 4);

  explicit Canvas(const std::function<void(Painter&)>& paint) {
    DrawList list;
    list.begin(size, size);
    Painter painter(list, default_font());
    paint(painter);
    render_software(list, default_font(), {pixels.data(), size, size, size * 4});
  }
  Color at(int x, int y) const {
    const auto* p = &pixels[static_cast<std::size_t>(y * size + x) * 4];
    return {p[0], p[1], p[2], p[3]};
  }
  double area() const { // Sum of coverage.
    double sum = 0;
    for (std::size_t i = 3; i < pixels.size(); i += 4) sum += pixels[i];
    return sum / 255;
  }
};

bool near(double a, double b, double tolerance) { return std::abs(a - b) <= tolerance; }

void icons() {
  for (int i = 1; i < static_cast<int>(Icon::count); ++i) {
    const auto icon = static_cast<Icon>(i);
    Canvas small([&](Painter& p) { p.icon(icon, {0, 0, 24, 24}, red); });
    Canvas large([&](Painter& p) {
      p.push({10, 20}, 2);
      p.icon(icon, {0, 0, 40, 24}, red);
    });
    CHECK(small.area() > 1);
    CHECK(near(large.area(), 4 * small.area(), small.area() + 4));
    for (int y = 0; y < Canvas::size; ++y)
      for (int x = 0; x < Canvas::size; ++x) {
        const Color c = large.at(x, y);
        if (c.a) CHECK(c.r == c.a && c.g == 0 && c.b == 0 && x >= 26 && x < 74 && y >= 20 && y < 68);
      }
  }
  Canvas blank([](Painter& p) {
    p.icon(Icon::none, {0, 0, 48, 48}, white);
    p.icon(Icon::count, {0, 0, 48, 48}, white);
    p.icon(Icon::depth, {}, white);
  });
  CHECK(blank.area() == 0);

  Ui ui;
  ui.set_viewport(160, 48);
  auto& button = ui.add<Button>();
  button.set_bounds({0, 0, 160, 48});
  button.set_icon(Icon::depth);
  const auto icon_center = [&]() {
    ui.update(TimePoint{});
    for (const auto& shape : ui.draw_list().primitives())
      if (shape.kind == Primitive::glyph && shape.b[2] - shape.b[0] == 64)
        return (shape.a[0] + shape.a[2]) / 2;
    return -1.0f;
  };
  for (const auto& theme : {Theme::day(), Theme::dusk(), Theme::night()}) {
    ui.set_theme(theme);
    CHECK(near(icon_center(), 80, 0.01));
    for (const auto& shape : ui.draw_list().primitives())
      if (shape.kind == Primitive::glyph) CHECK(shape.fill == theme.text);
  }
  static_assert(Icon::mob == Icon::alarm_pob);
  button.set_text("Depth");
  CHECK(near(icon_center(), 20, 0.01));
  ui.set_language(Language::ar);
  CHECK(near(icon_center(), 140, 0.01));
  button.set_icon(Icon::none);
  CHECK(icon_center() == -1);
}

void shapes() {
  constexpr double pi = std::numbers::pi;
  const Canvas box([](Painter& p) { p.box({10, 20, 30, 40}, 0, red); });
  CHECK(near(box.area(), 1200, 0.01) && box.at(10, 20) == red && box.at(39, 59) == red && box.at(9, 20).a == 0 && box.at(40, 59).a == 0);
  const Canvas half([](Painter& p) { p.box({10.5f, 20, 30, 40}, 0, white); });
  CHECK(near(half.area(), 1200, 6) && near(half.at(10, 30).a, 128, 1));
  const Canvas bordered([](Painter& p) { p.box({10, 10, 40, 40}, 8, red, blue, 3); });
  CHECK(bordered.at(11, 30) == blue && bordered.at(30, 30) == red && bordered.at(10, 10).a == 0);
  const Canvas level([](Painter& p) { p.box_level({10, 10, 40, 80}, 0, red, 0.255f); });
  CHECK(near(level.area(), 40 * 80 * 0.255, 1) && level.at(30, 68).a == 0 && level.at(30, 70) == red && near(level.at(30, 69).a, 102, 1));
  CHECK(Canvas([](Painter& p) { p.box_level({10, 10, 40, 80}, 9, red, 0); }).area() == 0);
  CHECK(near(Canvas([](Painter& p) { p.disc({50, 50}, 20, white); }).area(), pi * 400, 3));
  const Canvas ring([](Painter& p) { p.ring({50, 50}, 20, 4, white); });
  CHECK(near(ring.area(), pi * (22 * 22 - 18 * 18), 5) && ring.at(50, 50).a == 0);
  CHECK(near(Canvas([](Painter& p) { p.line({20, 30}, {70, 80}, 6, white); }).area(), 50 * std::sqrt(2) * 6 + pi * 9, 8));
  // Thinner than a pixel is fainter, not broken.
  CHECK(near(Canvas([](Painter& p) { p.line({20, 30.5f}, {70, 30.5f}, 0.5f, white); }).area(), 25, 1.5));

  for (const float sweep : {30.0f, 90.0f, 200.0f, 300.0f}) {
    const Canvas butt([&](Painter& p) { p.arc({50, 50}, 30, 8, 45, 45 + sweep, white, false); });
    const double body = pi * (34 * 34 - 26 * 26) * sweep / 360;
    CHECK(near(butt.area(), body, 8));
    const Canvas round([&](Painter& p) { p.arc({50, 50}, 30, 8, 45, 45 + sweep, white, true); });
    CHECK(near(round.area(), body + pi * 16, 8));
    const auto inside = polar({50, 50}, 30, 45 + sweep / 2), outside = polar({50, 50}, 30, 45 + sweep + (360 - sweep) / 2);
    CHECK(round.at(static_cast<int>(inside.x), static_cast<int>(inside.y)).a == 255);
    CHECK(butt.at(static_cast<int>(outside.x), static_cast<int>(outside.y)).a == 0);
  }
  for (bool turned : {false, true}) {
    const Canvas triangle([&](Painter& p) {
      if (turned) p.triangle({20, 80}, {80, 80}, {50, 20}, white);
      else p.triangle({50, 20}, {80, 80}, {20, 80}, white);
    });
    CHECK(near(triangle.area(), 1800, 10));
  }

  const Canvas horizon([](Painter& p) { p.horizon({50, 50}, 40, 10, 180, blue, red); }); // Ground below, 10 lower.
  CHECK(horizon.at(50, 55) == blue && horizon.at(50, 65) == red && horizon.at(5, 5).a == 0);
  const auto lit = [](float phase) {
    const Canvas moon([&](Painter& p) { p.moon({50, 50}, 40, phase, white, rgb(0)); });
    double sum = 0;
    for (std::size_t i = 0; i < moon.pixels.size(); i += 4) sum += moon.pixels[i];
    return std::pair(sum / 255 / (pi * 1600), moon.at(87, 50).r > moon.at(12, 50).r);
  };
  for (const float phase : {0.1f, 0.25f, 0.4f, 0.6f, 0.75f, 0.9f}) {
    const auto [share, right] = lit(phase);
    CHECK(near(share, (1 - std::cos(2 * pi * phase)) / 2, 0.01) && right == (phase < 0.5f));
  }
  CHECK(near(lit(0.5f).first, 1, 0.01));
}

void blending_and_clipping() {
  const Canvas blend([](Painter& p) {
    p.box({0, 0, 100, 100}, 0, blue);
    p.box({0, 0, 50, 100}, 0, red.with_opacity(0.5f));
  });
  CHECK(near(blend.at(20, 20).r, 128, 1) && near(blend.at(20, 20).b, 127, 1) && blend.at(20, 20).a == 255);
  const Canvas clipped([](Painter& p) {
    const Painter::Clip outer(p, {10, 10, 50, 50});
    {
      const Painter::Clip inner(p, {40, 40, 50, 50});
      p.box({0, 0, 100, 100}, 0, red);
    }
    p.box({10, 10, 5, 90}, 0, blue);
  });
  CHECK(near(clipped.area(), 20 * 20 + 5 * 50, 0.01) && clipped.at(39, 39).a == 0 && clipped.at(12, 59) == blue);
  // Impossible coordinates are dropped.
  const float nan = std::numeric_limits<float>::quiet_NaN(), huge = std::numeric_limits<float>::infinity();
  CHECK(Canvas([&](Painter& p) {
    p.line({nan, 0}, {50, 50}, 3, red);
    p.disc({huge, 5}, 5, red);
    p.box({0, 0, nan, 10}, 0, red);
    p.box({200, 200, 50, 50}, 0, red);
  }).area() == 0);
}

void text() {
  DrawList list;
  list.begin(100, 100);
  Painter p(list, default_font());
  // Shrinks to fit. A glyph's quad reaches a little beyond its ink.
  p.text("88888", {50, 50}, 40, white, Align::center, true, 60);
  const auto& glyphs = list.primitives();
  CHECK(glyphs.size() == 5 && glyphs.front().a[0] > 17 && glyphs.back().a[2] < 83);
  const Canvas canvas([](Painter& painter) { painter.text("H", {50, 50}, 60, white); });
  int top = 100, bottom = 0;
  for (int y = 0; y < 100; ++y)
    for (int x = 0; x < 100; ++x)
      if (canvas.at(x, y).a > 128) top = std::min(top, y), bottom = std::max(bottom, y);
  CHECK(near((top + bottom) / 2.0, 49.5, 1) && near(bottom - top, 60 * default_font().regular.cap_height, 2));
}

// Without data an instrument says so and draws no indicator. At odd sizes it still draws within its bounds.
void instruments_without_data() {
  using Metric = EnvironmentalMetric;
  Ui ui;
  auto& grid = ui.add<Grid>();
  auto& tanks = grid.add<TankLevelsGauge>();
  tanks.set_tanks({{"Fuel", std::nullopt}});
  std::vector<Widget*> widgets{
      &grid.add<WindAngleGauge>(), &grid.add<WindSpeedGauge>(), &grid.add<WindInstrumentPanel>(), &grid.add<CompassGauge>(),
      &grid.add<RudderGauge>(), &grid.add<HeelGauge>(), &tanks,
      &grid.add<EngineGauge>(EngineGauge::Instrument::rpm), &grid.add<ClockGauge>(), &grid.add<PowerFeedsGauge>(),
      &grid.add<ArtificialHorizonGauge>(), &grid.add<WaveDirectionGauge>(), &grid.add<RateOfTurnGauge>(),
      &grid.add<MotionChart>(MotionChart::Motion::yaw), &grid.add<EnvironmentalGauge>(Metric::pressure),
      &grid.add<EnvironmentalChart>(Metric::current_direction), &grid.add<MoonPhaseGauge>(), &grid.add<SolarEventsGauge>(),
      &grid.add<CurrentGauge>()};
  for (const Point size : {Point{1280, 800}, Point{90, 1000}, Point{3, 3}, Point{0, 0}}) {
    ui.set_viewport(size.x, size.y, 1.5f);
    ui.update(TimePoint{} + 1s);
    const auto& list = ui.draw_list();
    std::vector<std::uint8_t> pixels(static_cast<std::size_t>(list.width() * list.height()) * 4 + 4);
    render_software(list, default_font(), {pixels.data(), list.width(), list.height(), static_cast<std::size_t>(list.width()) * 4});
  }
  for (auto* widget : widgets) {
    const auto text = widget->readout();
    if (text.find("—") == std::string_view::npos) std::fprintf(stderr, "readout: %.*s\n", static_cast<int>(text.size()), text.data());
    CHECK(text.find("—") != std::string_view::npos);
  }
}

std::size_t glyphs(Widget& widget) {
  Ui ui;
  ui.adopt(std::unique_ptr<Widget>(&widget));
  ui.set_viewport(250, 250);
  ui.update(ReadingClock::now());
  const auto count = std::ranges::count(ui.draw_list().primitives(), Primitive::glyph, &Primitive::kind);
  static_cast<void>(ui.remove(widget).release()); // The caller owns it.
  return static_cast<std::size_t>(count);
}

void dial_labels() {
  // Both ends of a full circle are the same place, which has room for one label.
  CircularGauge gauge;
  CircularGauge::Style style;
  style.start_bearing = 0;
  style.end_bearing = 360;
  style.major_ticks = 5;
  gauge.set_style(style);
  gauge.set_major_labels({"A", "B", "C", "D", "EEEE"});
  const auto closed = glyphs(gauge);
  gauge.set_major_labels({"A", "B", "C", "D", " "});
  CHECK(glyphs(gauge) == closed);
  gauge.set_major_labels({"", "B", "C", "D", "EEEE"});
  CHECK(glyphs(gauge) == closed + 3);

  // An uncertain direction says so even when the speed in the middle is certain.
  WindAngleGauge wind;
  const auto now = ReadingClock::now();
  wind.set_speed_reading({14.0, now, DataQuality::valid});
  wind.set_angle_reading({38.0, now, DataQuality::valid});
  const auto certain = glyphs(wind);
  wind.set_angle_reading({38.0, now, DataQuality::estimated});
  CHECK(glyphs(wind) == certain + std::string_view("DIRECTIONEST").size());
}

} // namespace

int main() {
  icons();
  shapes();
  blending_and_clipping();
  text();
  instruments_without_data();
  dial_labels();
  return test::result();
}
