// Copyright (c) 2026 Mikhail Grushinskiy

#pragma once

#include "uwd/circular_gauge.hpp"

namespace uwd {

// Apparent wind angle from the bow, port negative and starboard positive,
// with the speed as its readout.
class WindAngleGauge final : public CircularGauge {
public:
  WindAngleGauge();
  void set_angle_deg(double degrees) { set_angle_reading(Reading<double>::measured(degrees)); }
  void set_angle_reading(Reading<double> degrees);
  void set_speed_kn(double knots) { set_speed_reading(Reading<double>::measured(knots)); }
  void set_speed_reading(Reading<double> knots);
  const Reading<double>& speed_reading() const { return speed_; }

protected:
  Text format_major_label(int index, double value) const override;
  Text readout_text(const Frame& frame, DataQuality quality) const override;
  DataQuality readout_quality(const Frame& frame) const override { return frame.quality(speed_); }

private:
  Reading<double> speed_;
};

class WindSpeedGauge final : public CircularGauge {
public:
  WindSpeedGauge();
  void set_speed_kn(double knots) { set_value(knots); }

protected:
  bool accepts_value(double value) const override { return std::isfinite(value) && value >= 0; }
};

// Both dials on one panel. They sit side by side, or one above the other in a tall area.
class WindInstrumentPanel final : public Container {
public:
  WindInstrumentPanel();
  void set_wind(double angle_deg, double speed_kn);
  void set_wind_readings(Reading<double> angle, Reading<double> speed);
  // These apply to the panel and both dials.
  void set_stale_timeout(Duration timeout);
  void set_refresh_interval(Duration interval);
  WindAngleGauge& angle_gauge() { return angle_; }
  WindSpeedGauge& speed_gauge() { return speed_; }
  Point design_size() const override { return {460, 250}; }

protected:
  void draw(Frame& frame) override;
  void arrange() override;

private:
  WindAngleGauge& angle_;
  WindSpeedGauge& speed_;
};

} // namespace uwd
