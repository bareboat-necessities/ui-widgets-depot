// Copyright (c) 2026 Mikhail Grushinskiy

#pragma once

#include "uwd/circular_gauge.hpp"

#include <chrono>
#include <optional>
#include <string>
#include <vector>

namespace uwd {

// Draws in design units on a card. The design is scaled to fit and centred, or
// widened or heightened to fill the card.
class MarineGauge : public Widget {
public:
  Point design_size() const final { return size_; }

protected:
  MarineGauge(float width, float height, bool fills = false) : size_{width, height}, fills_(fills) {}
  void set_design_height(float height);
  Fit fit() const;
  // The drawing area in design units, at least the design size.
  Point canvas() const;
  void draw(Frame& frame) final;
  virtual void draw_content(Frame& frame) = 0;

private:
  Point size_;
  bool fills_;
};

enum class HeadingReference : std::uint8_t { true_north, magnetic_north };

class CompassGauge final : public MarineGauge {
public:
  CompassGauge() : MarineGauge(320, 250) {}
  // Degrees clockwise from the selected north.
  void set_heading_deg(std::optional<double> heading, HeadingReference reference = HeadingReference::true_north) {
    set_heading_reading(Reading<double>::measured(heading), reference);
  }
  void set_heading_reading(Reading<double> heading, HeadingReference reference = HeadingReference::true_north);

private:
  void draw_content(Frame& frame) override;
  Reading<double> heading_;
  HeadingReference reference_ = HeadingReference::true_north;
};

class MarineAngleGauge : public MarineGauge {
public:
  // Negative is port, positive is starboard.
  void set_angle_deg(std::optional<double> angle) { set_angle_reading(Reading<double>::measured(angle)); }
  void set_angle_reading(Reading<double> angle);
  // Half the width of the scale, above 0 and up to 180 degrees.
  void set_limit_deg(double limit);

protected:
  enum class Kind : std::uint8_t { rudder, heel };
  explicit MarineAngleGauge(Kind kind) : MarineGauge(320, 250), kind_(kind) {}

private:
  void draw_content(Frame& frame) override;
  Kind kind_;
  Reading<double> angle_;
  double limit_ = 45;
};

class RudderGauge final : public MarineAngleGauge {
public:
  RudderGauge() : MarineAngleGauge(Kind::rudder) {}
};

class HeelGauge final : public MarineAngleGauge {
public:
  HeelGauge() : MarineAngleGauge(Kind::heel) {}
};

struct TankLevel {
  Label name;
  std::optional<double> percent;
  Ink color = &Theme::blue;
};

class TankLevelsGauge final : public MarineGauge {
public:
  struct TankReading {
    Label name;
    Reading<double> percent;
    Ink color = &Theme::blue;
  };
  TankLevelsGauge() : MarineGauge(320, 250) {}
  // Levels are 0 to 100 percent.
  void set_tanks(const std::vector<TankLevel>& tanks);
  void set_tank_readings(std::vector<TankReading> tanks);
  // Updates one tank in place, without rebuilding the list.
  void set_level(std::size_t tank, Reading<double> percent);

private:
  void draw_content(Frame& frame) override;
  std::vector<TankReading> tanks_;
};

class EngineGauge final : public CircularGauge {
public:
  enum class Instrument : std::uint8_t { rpm, oil_pressure, temperature };
  explicit EngineGauge(Instrument instrument);
  // RPM, psi or degrees Celsius.
  void set_reading(std::optional<double> reading) { CircularGauge::set_reading(Reading<double>::measured(reading)); }
  using CircularGauge::set_reading;

protected:
  Text format_major_label(int index, double value) const override;
  Text readout_text(const Frame& frame, DataQuality quality) const override;
  bool accepts_value(double value) const override;

private:
  Instrument instrument_;
};

class ClockGauge final : public MarineGauge {
public:
  ClockGauge() : MarineGauge(320, 250) {}
  // Time of day in the application's time zone and an optional date label.
  void set_time(std::optional<std::chrono::seconds> since_midnight, std::string_view date = {}) {
    set_time_reading(Reading<std::chrono::seconds>::measured(since_midnight), date);
  }
  void set_time_reading(Reading<std::chrono::seconds> since_midnight, std::string_view date = {});

private:
  void draw_content(Frame& frame) override;
  Reading<std::chrono::seconds> time_;
  Text date_;
};

struct PowerFeeds {
  std::optional<double> shore_w, solar_w, ac_load_w, dc_load_w;
  std::optional<double> battery_percent;
  std::optional<double> battery_w;  // Positive while discharging.
  std::optional<double> inverter_w; // Positive when supplying AC from DC.
};

struct PowerReadings {
  Reading<double> shore_w, solar_w, ac_load_w, dc_load_w;
  Reading<double> battery_percent, battery_w, inverter_w;
};

class PowerFeedsGauge final : public MarineGauge {
public:
  PowerFeedsGauge() : MarineGauge(320, 250) {}
  void set_feeds(const PowerFeeds& feeds);
  void set_feed_readings(const PowerReadings& feeds);

private:
  void draw_content(Frame& frame) override;
  PowerReadings feeds_;
};

} // namespace uwd
