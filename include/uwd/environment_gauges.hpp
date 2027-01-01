// Copyright (c) 2026 Mikhail Grushinskiy

#pragma once

#include "uwd/time_series_chart.hpp"

namespace uwd {

enum class EnvironmentalMetric : std::uint8_t {
  air_temperature, pressure, humidity, wind_speed, illuminance, solar_radiation,
  depth, sea_temperature, tide_elevation, current_speed, current_direction
};

// Native units are °C, hPa, percent, kn, lx, W/m², m and degrees.
enum class EnvironmentalUnit : std::uint8_t {
  native, fahrenheit, meters_per_second, kilometers_per_hour, feet, kilopascals, inches_of_mercury
};

enum class DepthReference : std::uint8_t { unspecified, transducer, keel, waterline };

// Empty for an incompatible unit or an impossible value.
std::optional<double> convert_environmental_value(EnvironmentalMetric metric, EnvironmentalUnit unit, double native_value);

class EnvironmentalGauge final : public MarineGauge {
public:
  explicit EnvironmentalGauge(EnvironmentalMetric metric) : MarineGauge(260, 160, true), metric_(metric) {}
  void set_reading(std::optional<double> reading) { set_measurement(Reading<double>::measured(reading)); }
  void set_measurement(Reading<double> reading);
  bool set_display_unit(EnvironmentalUnit unit);
  void set_depth_reference(DepthReference reference);
  void set_tide_datum(std::string_view datum);

private:
  void draw_content(Frame& frame) override;
  EnvironmentalMetric metric_;
  EnvironmentalUnit unit_ = EnvironmentalUnit::native;
  Reading<double> reading_;
  Label reference_;
};

class EnvironmentalChart final : public TimeSeriesChart {
public:
  explicit EnvironmentalChart(EnvironmentalMetric metric);
  // Clears a fixed vertical range, which was in the previous unit.
  bool set_display_unit(EnvironmentalUnit unit);
  void set_depth_reference(DepthReference reference);
  void set_tide_datum(std::string_view datum);
  void set_direction_reference(HeadingReference reference);

protected:
  std::optional<double> prepare_value(double value) const override;
  double display_value(double value) const override;

private:
  EnvironmentalMetric metric_;
  EnvironmentalUnit unit_ = EnvironmentalUnit::native;
};

class MoonPhaseGauge final : public MarineGauge {
public:
  MoonPhaseGauge() : MarineGauge(320, 220) {}
  // Share of a lunation since new moon, from 0 up to but not including 1.
  void set_phase(std::optional<double> phase) { set_phase_reading(Reading<double>::measured(phase)); }
  void set_phase_reading(Reading<double> phase);

private:
  void draw_content(Frame& frame) override;
  Reading<double> phase_;
};

class SolarEventsGauge final : public MarineGauge {
public:
  using LocalTime = std::chrono::seconds; // Since midnight.
  enum class Daylight : std::uint8_t { events, polar_day, polar_night };

  SolarEventsGauge() : MarineGauge(320, 220) {}
  void set_events(std::optional<LocalTime> sunrise, std::optional<LocalTime> sunset, std::string_view date = {},
                  Daylight daylight = Daylight::events) {
    set_event_readings(Reading<LocalTime>::measured(sunrise), Reading<LocalTime>::measured(sunset), date, daylight);
  }
  void set_event_readings(Reading<LocalTime> sunrise, Reading<LocalTime> sunset, std::string_view date = {},
                          Daylight daylight = Daylight::events);

private:
  void draw_content(Frame& frame) override;
  Reading<LocalTime> sunrise_, sunset_;
  Text date_;
  Daylight daylight_ = Daylight::events;
};

class CurrentGauge final : public MarineGauge {
public:
  CurrentGauge() : MarineGauge(320, 220) {}
  // Knots, and the bearing the water flows toward.
  void set_current(std::optional<double> speed_kn, std::optional<double> set_deg,
                   HeadingReference reference = HeadingReference::true_north) {
    set_current_readings(Reading<double>::measured(speed_kn), Reading<double>::measured(set_deg), reference);
  }
  void set_current_readings(Reading<double> speed_kn, Reading<double> set_deg,
                            HeadingReference reference = HeadingReference::true_north);
  bool set_speed_unit(EnvironmentalUnit unit);

private:
  void draw_content(Frame& frame) override;
  Reading<double> speed_, set_;
  EnvironmentalUnit unit_ = EnvironmentalUnit::native;
  HeadingReference reference_ = HeadingReference::true_north;
};

} // namespace uwd
