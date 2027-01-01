// Copyright (c) 2026 Mikhail Grushinskiy

// Numbers, text, fonts, readings and units.

#include "test.hpp"
#include "uwd/uwd.hpp"

#include <limits>
#include <string>

using namespace uwd;
using namespace std::chrono_literals;

namespace {

constexpr double maximum = std::numeric_limits<double>::max();
constexpr double infinity = std::numeric_limits<double>::infinity();
constexpr double nan = std::numeric_limits<double>::quiet_NaN();

bool near(float a, float b, float tolerance = 1e-4f) { return std::abs(a - b) <= tolerance; }

void angles_and_scales() {
  CHECK(!normalize_bearing(nan) && !normalize_bearing(infinity) && !normalize_relative(-infinity));
  CHECK(normalize_bearing(-720) == 0 && normalize_bearing(1441) == 1);
  CHECK(normalize_bearing(-15) == 345 && normalize_relative(345) == -15);
  CHECK(normalize_relative(-180) == 180 && normalize_relative(540) == 180);
  CHECK(normalize_relative(-181) == 179 && normalize_relative(181) == -179);
  CHECK(normalize_bearing(maximum) && !std::signbit(*normalize_bearing(-0.0)));
  CHECK(valid_range(-maximum, maximum) && !valid_range(5, 5) && !valid_range(5, 4));
  CHECK(!valid_range(0, infinity) && !valid_range(nan, 0));
  CHECK(scale_fraction(0, -maximum, maximum) == 0.5);
  CHECK(scale_fraction(-maximum, -maximum, maximum) == 0 && scale_fraction(maximum, -maximum, maximum) == 1);
  constexpr double smallest = std::numeric_limits<double>::denorm_min();
  CHECK(scale_fraction(0, 0, smallest) == 0 && scale_fraction(smallest, 0, smallest) == 1);
  CHECK(scale_fraction(10, 11, 15) == 0 && scale_fraction(100, 11, 15) == 1);

  const auto north = polar({}, 10, 0), starboard = polar({}, 10, 90), port = polar({}, 10, -90);
  CHECK(near(north.x, 0) && near(north.y, -10) && near(starboard.x, 10) && near(port.x, -10));
  const auto fit = fit_box({10, 20, 600, 200}, 420, 200);
  CHECK(near(fit.scale, 1) && near(fit.origin.x, 100) && near(fit.to_design({100, 70}).y, 50));
  CHECK(fit_box({0, 0, std::numeric_limits<float>::quiet_NaN(), 200}, 420, 200).scale == 0);
  CHECK(rgb(0x123456) == Color{0x12, 0x34, 0x56, 255} && rgb(0).with_opacity(0.5f).a == 128);
  CHECK(rgb(0).with_opacity(2).a == 255 && rgb(0).with_opacity(-1).a == 0);
}

void text() {
  CHECK(number(-0.00005, 2).view() == "0.00" && number(-1.5, 1).view() == "−1.5");
  CHECK(number(-0.5).view() == "0" && number(-0.0000005, 6).view().front() == '0' && number(-0.51).view() == "−1");
  CHECK(number(-2.5e7).view() == "−2.50e+07" && Text().add_padded(std::numeric_limits<int>::min(), 3).view() == "−2147483648");
  CHECK(number(nan).view() == "—" && number(infinity).view() == "—");
  CHECK(number(999999).view() == "999999" && number(maximum).view().find("e+308") != std::string_view::npos);
  CHECK(number(1.25, 100).view() == "1.250000");
  CHECK(Text().add_padded(7, 3).view() == "007" && Text().add_padded(1234, 3).view() == "1234");
  // Never cuts a character in half.
  Text full(std::string(Text::capacity - 1, 'x'));
  full.add("°");
  CHECK(full.view().size() == Text::capacity - 1);
  full.add("y").add("z");
  CHECK(full.view().size() == Text::capacity && full.view().back() == 'y');

  const auto decode = [](std::string_view bytes) {
    const auto code = next_character(bytes);
    CHECK(bytes.empty());
    return code;
  };
  CHECK(decode("A") == U'A' && decode("°") == U'°' && decode("−") == U'−' && decode("\xf0\x9f\x98\x80") == U'\U0001F600');
  for (std::string_view bad : {"\x80", "\xff", "\xc0\xaf", "\xe2\x88", "\xed\xa0\x80", "\xf4\x90\x80\x80"}) {
    bool replaced = false;
    int characters = 0;
    for (auto rest = bad; !rest.empty(); ++characters) replaced |= next_character(rest) == U'\ufffd';
    CHECK(replaced && characters <= 4);
  }
}

void font() {
  const auto& atlas = default_font();
  for (const auto* face : {&atlas.regular, &atlas.bold}) {
    char32_t previous = 0;
    for (const auto& glyph : face->glyphs) {
      CHECK(glyph.code > previous && glyph.u + glyph.width <= atlas.width && glyph.v + glyph.height <= atlas.height);
      previous = glyph.code;
    }
    // Digits are equally wide, so readouts do not jitter.
    for (char32_t digit = U'0'; digit <= U'9'; ++digit) CHECK(face->find(digit).advance == face->find(U'0').advance);
    for (char32_t used : U"°−·—²±±²ABCxyz%/|")
      if (used != 0) CHECK(face->find(used).code == used);
    CHECK(face->find(U'\U0001F600').code == U'?');
  }
  CHECK(near(text_width(atlas, atlas.regular, "00", 20), 2 * text_width(atlas, atlas.regular, "0", 20)));
}

void readings() {
  const auto now = TimePoint{} + 4s;
  const Reading<double> zero{0, now, DataQuality::valid};
  CHECK(zero.quality_at(now + 999ms, 1s) == DataQuality::valid && zero.quality_at(now + 1s, 1s) == DataQuality::stale);
  CHECK(zero.quality_at(TimePoint::max(), 0ms) == DataQuality::valid);
  CHECK(Reading<double>{}.quality_at(now, 1s) == DataQuality::unavailable);
  CHECK(finite_reading({nan, now, DataQuality::valid}).quality == DataQuality::invalid);
  CHECK(!finite_reading({-infinity, now, DataQuality::estimated}).value);
  CHECK(finite_reading({5, now, static_cast<DataQuality>(100)}).quality == DataQuality::invalid);
  CHECK(!percent_reading({101, now, DataQuality::valid}).value && !nonnegative_reading({-1, now, DataQuality::valid}).value);
  CHECK(Reading<double>{7, now, DataQuality::estimated}.quality_at(now, 1s) == DataQuality::estimated);
}

void units() {
  using Metric = EnvironmentalMetric;
  using Unit = EnvironmentalUnit;
  const auto close = [](std::optional<double> value, double expected) { return value && std::abs(*value - expected) < 1e-9; };
  CHECK(close(convert_environmental_value(Metric::air_temperature, Unit::fahrenheit, 0), 32));
  CHECK(close(convert_environmental_value(Metric::sea_temperature, Unit::fahrenheit, -40), -40));
  CHECK(close(convert_environmental_value(Metric::pressure, Unit::kilopascals, 1010), 101));
  CHECK(close(convert_environmental_value(Metric::depth, Unit::feet, 0.3048), 1));
  CHECK(close(convert_environmental_value(Metric::wind_speed, Unit::kilometers_per_hour, 1), 1.852));
  CHECK(close(convert_environmental_value(Metric::wind_speed, Unit::meters_per_second, 3600.0 / 1852), 1));
  CHECK(close(convert_environmental_value(Metric::current_direction, Unit::native, -1), 359));
  CHECK(!convert_environmental_value(Metric::humidity, Unit::feet, 15));
  CHECK(!convert_environmental_value(Metric::tide_elevation, Unit::feet, maximum));
  CHECK(!convert_environmental_value(Metric::pressure, Unit::native, 0));
  CHECK(!convert_environmental_value(Metric::air_temperature, Unit::native, -274));
}

} // namespace

int main() {
  angles_and_scales();
  text();
  font();
  readings();
  units();
  return test::result();
}
