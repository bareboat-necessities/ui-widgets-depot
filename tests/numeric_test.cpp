// Copyright (c) 2026 Mikhail Grushinskiy

#include "test.hpp"
#include "uwd/uwd.hpp"

#include <limits>

using namespace uwd;
using namespace std::chrono_literals;

int main() {
  Ui ui;
  ui.set_viewport(320, 120);
  auto& depth = ui.add<NumericDisplay>("Depth", "m");
  auto& course = ui.add<BearingDisplay>("COG", "°T");
  depth.set_bounds({0, 0, 160, 120});
  course.set_bounds({160, 0, 160, 120});
  const auto now = TimePoint{} + 1s;
  depth.set_stale_timeout(2s);
  course.set_value(359.6);
  CHECK(ui.update(now));
  CHECK(depth.readout() == "Depth —");
  CHECK(course.readout() == "COG 000 °T");
  depth.set_reading({0., now, DataQuality::valid});
  course.set_value(-1);
  CHECK(ui.update(now));
  CHECK(depth.readout() == "Depth 0.0 m");
  CHECK(course.readout() == "COG 359 °T");
  CHECK(!ui.update(now + 1s));
  CHECK(ui.update(now + 2s));
  CHECK(depth.readout() == Text("Depth 0.0 m").add(status_suffix(DataQuality::stale)).view());
  depth.set_title("Keel");
  depth.set_decimals(2);
  depth.set_reading({-1.5, now + 3s, DataQuality::estimated});
  course.set_value(std::numeric_limits<double>::infinity());
  CHECK(ui.update(now + 3s));
  CHECK(depth.readout() == Text("Keel −1.50 m").add(status_suffix(DataQuality::estimated)).view());
  CHECK(!course.reading().value && course.reading().quality == DataQuality::invalid);
  CHECK(course.readout() == Text("COG ").add(quality_text(DataQuality::invalid)).view());
  course.set_value(721);
  depth.set_value({});
  CHECK(ui.update(now + 4s));
  CHECK(course.readout() == "COG 001 °T");
  CHECK(depth.readout() == "Keel —");
  return test::result();
}
