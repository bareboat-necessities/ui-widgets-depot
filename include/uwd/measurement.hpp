// Copyright (c) 2026 Mikhail Grushinskiy

#pragma once

#include "uwd/geometry.hpp"
#include "uwd/language.hpp"
#include "uwd/text.hpp"

#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <optional>
#include <utility>

namespace uwd {

using ReadingClock = std::chrono::steady_clock;
using TimePoint = ReadingClock::time_point;
using Duration = ReadingClock::duration;

enum class DataQuality : std::uint8_t { valid, estimated, stale, unavailable, invalid };

inline DataQuality checked_quality(DataQuality quality) {
  return quality <= DataQuality::invalid ? quality : DataQuality::invalid;
}

inline TimePoint add_delay(TimePoint time, Duration delay) {
  return time > TimePoint::max() - delay ? TimePoint::max() : time + delay;
}

template<class T>
struct Reading {
  std::optional<T> value;
  TimePoint timestamp{}; // Reception or acquisition time on the steady clock.
  DataQuality quality = DataQuality::unavailable;

  static Reading measured(std::optional<T> value) {
    return {value, ReadingClock::now(), value ? DataQuality::valid : DataQuality::unavailable};
  }

  DataQuality quality_at(TimePoint now, Duration timeout) const {
    const auto status = checked_quality(quality);
    if (status == DataQuality::invalid || status == DataQuality::unavailable) return status;
    if (!value) return DataQuality::unavailable;
    return timeout > Duration::zero() && now >= add_delay(timestamp, timeout) ? DataQuality::stale : status;
  }
};

template<class T, class Predicate>
Reading<T> validate_reading(Reading<T> reading, Predicate valid) {
  reading.quality = checked_quality(reading.quality);
  if (reading.quality == DataQuality::invalid || reading.quality == DataQuality::unavailable) {
    reading.value.reset();
  } else if (!reading.value) {
    reading.quality = DataQuality::unavailable;
  } else if (!valid(*reading.value)) {
    reading.value.reset();
    reading.quality = DataQuality::invalid;
  }
  return reading;
}

inline Reading<double> finite_reading(Reading<double> reading) {
  return validate_reading(reading, [](double value) { return std::isfinite(value); });
}

// Clockwise from north or the bow, in [0, 360).
inline std::optional<double> normalize_bearing(double degrees) {
  if (!std::isfinite(degrees)) return std::nullopt;
  double result = std::fmod(degrees, 360.0);
  if (result < 0) result += 360.0;
  return result == 0 || result == 360.0 ? 0.0 : result;
}

// Negative to port, positive to starboard, in (-180, 180].
inline std::optional<double> normalize_relative(double degrees) {
  const auto bearing = normalize_bearing(degrees);
  if (!bearing) return std::nullopt;
  return *bearing > 180.0 ? *bearing - 360.0 : *bearing;
}

inline Reading<double> bearing_reading(Reading<double> reading) {
  reading = finite_reading(reading);
  if (reading.value) reading.value = normalize_bearing(*reading.value);
  return reading;
}

inline Reading<double> percent_reading(Reading<double> reading) {
  return validate_reading(reading, [](double value) { return value >= 0 && value <= 100; });
}

inline Reading<double> nonnegative_reading(Reading<double> reading) {
  return validate_reading(reading, [](double value) { return std::isfinite(value) && value >= 0; });
}

inline bool has_indicator(DataQuality quality) {
  return quality == DataQuality::valid || quality == DataQuality::estimated;
}

inline bool valid_range(double low, double high) {
  return std::isfinite(low) && std::isfinite(high) && low < high;
}

inline double scale_fraction(double value, double low, double high) {
  if (!valid_range(low, high) || !std::isfinite(value)) return 0.0;
  value = std::clamp(value, low, high);
  if (std::isfinite(high - low)) return (value - low) / (high - low);
  return (value / 2 - low / 2) / (high / 2 - low / 2);
}

// Frame has shorter forms of these that use the language of the widgets.
std::string_view quality_text(DataQuality quality, Language language = Language::en);
// " EST" or " STALE" after a value that carries a caveat.
Text status_suffix(DataQuality quality, Language language = Language::en);
Text reading_text(const Reading<double>& reading, DataQuality quality, int decimals, std::string_view unit,
                  Language language = Language::en);

} // namespace uwd
