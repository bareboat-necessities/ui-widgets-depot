// Copyright (c) 2026 Mikhail Grushinskiy

#pragma once

#include "uwd/time_series_chart.hpp"

namespace uwd {

struct AttitudeReading {
  std::optional<double> roll_deg;  // Positive when starboard goes down.
  std::optional<double> pitch_deg; // Positive when the bow goes up.
  std::optional<double> heave_m;   // Positive upward.
};

struct AttitudeMeasurements {
  Reading<double> roll_deg, pitch_deg, heave_m;
};

struct HorizonScale {
  double roll_limit_deg = 60;
  double roll_tick_deg = 10;
  double pitch_spacing_deg = 5;
  double pitch_units_per_degree = 2.3; // The dial's radius is 82 units.
  double heave_limit_m = 1;
};

class ArtificialHorizonGauge final : public MarineGauge {
public:
  ArtificialHorizonGauge() : MarineGauge(320, 270) {}
  void set_attitude(const AttitudeReading& reading);
  void set_attitude_readings(AttitudeMeasurements reading);
  // Returns false and changes nothing when a field is out of range.
  bool set_scale(const HorizonScale& scale);
  const HorizonScale& scale() const { return scale_; }

private:
  void draw_content(Frame& frame) override;
  void draw_world(Frame& frame) const;
  AttitudeMeasurements reading_;
  HorizonScale scale_;
};

class WaveDirectionGauge final : public MarineGauge {
public:
  WaveDirectionGauge() : MarineGauge(320, 270) {}
  // Bearing the waves come from, clockwise from the bow. Confidence is 0 to 100 percent.
  void set_direction_deg(std::optional<double> from_deg, std::optional<double> confidence_percent = std::nullopt) {
    set_direction_readings(Reading<double>::measured(from_deg), Reading<double>::measured(confidence_percent));
  }
  void set_direction_readings(Reading<double> from_deg, Reading<double> confidence = {});

private:
  void draw_content(Frame& frame) override;
  Reading<double> from_, confidence_;
};

class RateOfTurnGauge final : public MarineGauge {
public:
  RateOfTurnGauge() : MarineGauge(320, 270) {}
  // Degrees per minute, positive for starboard turns.
  void set_rate_deg_per_min(std::optional<double> rate) { set_rate_reading(Reading<double>::measured(rate)); }
  void set_rate_reading(Reading<double> rate) { replace_reading(rate_, finite_reading(rate)); }
  void set_limit_deg_per_min(double limit);

private:
  void draw_content(Frame& frame) override;
  Reading<double> rate_;
  double limit_ = 60;
};

class MotionChart final : public TimeSeriesChart {
public:
  enum class Motion : std::uint8_t { heave, yaw, sway, surge };
  explicit MotionChart(Motion motion);
};

} // namespace uwd
