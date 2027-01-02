// Copyright (c) 2026 Mikhail Grushinskiy

#pragma once

#include "uwd/text.hpp"

#include <cstddef>
#include <cstdint>
#include <initializer_list>
#include <optional>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace uwd {

// The languages of the BBN chartplotter, named by their ISO 639-1 codes.
enum class Language : std::uint8_t {
  en, es, fr, ru, de, pt, it, nl, nb, sv, fi, ja, ko, pl, uk, tr, ar, el, zh, fa, sr, cs, ro, hu
};
inline constexpr std::size_t language_count = 24;

std::string_view language_code(Language language);
// Accepts codes and locale names such as "pt-BR", "zh_CN.UTF-8" and "no". Empty for any other language.
std::optional<Language> find_language(std::string_view locale);
constexpr bool right_to_left(Language language) { return language == Language::ar || language == Language::fa; }

// The texts that the instruments show. Their translations are in src/text, in messages_basic.inc and
// messages_marine.inc.
enum class Message : std::uint8_t {
  // Basic, in messages_basic.inc

  // Data quality
  estimated_short,
  stale,
  invalid,
  confidence,
  // A value beyond the scale
  limit,
  low,
  high,
  // Weather
  air_temperature,
  air_pressure,
  relative_humidity,
  wind_speed,
  illuminance,
  solar_radiation,
  // Moon and sun
  moon_phase,
  new_moon,
  waxing_crescent,
  first_quarter,
  waxing_gibbous,
  full_moon,
  waning_gibbous,
  last_quarter,
  waning_crescent,
  illuminated,
  sunrise_and_sunset,
  sunrise,
  sunset,
  polar_day,
  polar_night,
  local_time,
  sun_readout,
  // Directions
  compass,
  true_north,
  magnetic_north,
  north,
  east,
  south,
  west,
  direction_status,
  // Time and power
  clock,
  electrical,
  inverter,
  ac_load,
  dc_load,
  battery,
  solar_power,
  // Charts
  history_of,
  forecast_of,
  now,
  no_data,
  measured,
  estimated,
  forecast,
  forecast_interpolated,
  no_forecast,
  measured_and_forecast,
  forecast_expired,
  forecast_not_yet_valid,
  // Dates. {0} is the month and {1} the day.
  month_and_day,
  january,
  february,
  march,
  april,
  may,
  june,
  july,
  august,
  september,
  october,
  november,
  december,

  // Marine, in messages_marine.inc

  // Water
  depth,
  sea_temperature,
  below_transducer,
  below_keel,
  below_waterline,
  reference_unspecified,
  // Tide and current
  tide_elevation,
  tide_datum,
  high_tide,
  low_tide,
  current,
  current_speed,
  current_set,
  set_true,
  set_magnetic,
  current_readout,
  current_maximum,
  current_minimum,
  slack_water,
  // The boat
  port,
  starboard,
  bow,
  stern,
  rudder,
  heel,
  tank_levels,
  no_tanks,
  fuel,
  fresh_water,
  grey_water,
  black_water,
  engine_rpm,
  rpm,
  oil_pressure,
  engine_temperature,
  shore_power,
  power_readout,
  // Wind
  apparent_wind,
  // Motion
  artificial_horizon,
  attitude,
  roll,
  pitch,
  heave,
  sway,
  surge,
  yaw_continuous,
  attitude_readout,
  rate_of_turn,
  turning_port,
  turning_starboard,
  steady,
  // Waves
  wave_direction,
  relative_bearing,
  from_bow,
  from_starboard_bow,
  from_starboard_beam,
  from_starboard_quarter,
  from_stern,
  from_port_quarter,
  from_port_beam,
  from_port_bow,
};
inline constexpr std::size_t message_count = static_cast<std::size_t>(Message::from_port_bow) + 1;

std::string_view translate(Message message, Language language);
// Puts values in the places marked {0}, {1} and so on.
Text translate(Message message, Language language, std::initializer_list<std::string_view> values);
// A short date such as "Jun 24", for a month from 1 to 12.
Text short_date(Language language, int month, int day);

// The application's own text, or a message that follows the language.
class Label {
public:
  Label() = default;
  Label(std::string text) : text_(std::move(text)) {}
  Label(std::string_view text) : text_(text) {}
  Label(const char* text) : text_(text) {}
  Label(Message message) : message_(message) {}
  // A message with one place, filled with another label's text.
  Label(Message frame, Label value) : Label(std::move(value)) { frames_.push_back(frame); }

  bool empty() const { return frames_.empty() && !message_ && text_.empty(); }
  // Cut at the capacity of a Text.
  Text in(Language language) const;

private:
  std::string text_;
  std::optional<Message> message_;
  std::vector<Message> frames_; // From the inside out.
};

} // namespace uwd
