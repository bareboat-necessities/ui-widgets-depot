// Copyright (c) 2026 Mikhail Grushinskiy

#include "demo.hpp"

#include <cmath>
#include <numbers>

using namespace std::chrono_literals;
using namespace uwd;

namespace {

constexpr auto motion_step = 50ms;
constexpr auto environment_step = 10s;

double tide_at(double hours) { return 1.35 * std::cos(2 * std::numbers::pi * (hours - 3.1) / 12.42) + 0.1; }
double wind_at(double s) { return 14 + 5 * std::sin(s * 0.0021) + 2.2 * std::sin(s * 0.013) + 0.6 * std::sin(s * 0.05); }
double pressure_at(double s) { return 1013.2 - 1.4 * std::sin(s * 0.0011 + 0.6) + 0.05 * std::sin(s * 0.02); }
double depth_at(double s) { return 12.4 + 3.1 * std::sin(s * 0.0024) + 0.7 * std::sin(s * 0.017); }
double heave_at(double t) { return 0.36 * std::sin(1.25 * t) + 0.13 * std::cos(2.1 * t); }

} // namespace

template<class T, class... Args>
T& Demo::add(Grid& page, int span, Args&&... args) {
  auto& widget = page.add<T>(std::forward<Args>(args)...);
  if (span > 1) page.set_span(widget, span);
  widget.on_long_press = [this] { next_theme(); };
  return widget;
}

Demo::Demo(Ui& ui, TimePoint now, WallTime wall)
    : ui_(ui), start_(now), next_motion_(now - 20s), next_environment_(now - 1h), now_(now), wall_(wall), controls_(ui) {
  pages_ = &ui.add<Pages>();
  add_wind(pages_->add<Grid>());
  add_vessel(pages_->add<Grid>());
  add_motion(pages_->add<Grid>());
  add_weather(pages_->add<Grid>());
  add_water(pages_->add<Grid>());
  tabs_ = &controls_.build(*pages_);
  update(now);
}

void Demo::next_theme() {
  // From the current one, which the application may have chosen.
  const auto background = ui_.theme().background;
  auto theme = background == Theme::dusk().background ? Theme::day()
      : background == Theme::day().background ? Theme::night() : Theme::dusk();
  theme.font_scale = ui_.theme().font_scale;
  ui_.set_theme(theme);
  controls_.show_theme();
}

void Demo::add_wind(Grid& page) {
  wind_ = &add<WindInstrumentPanel>(page, 2);
  wind_->set_stale_timeout(2s);
  compass_ = &add<CompassGauge>(page, 1);
  wind_history_ = &add<EnvironmentalChart>(page, 2, EnvironmentalMetric::wind_speed);
  waves_ = &add<WaveDirectionGauge>(page, 1);
}

void Demo::add_vessel(Grid& page) {
  using Instrument = EngineGauge::Instrument;
  rpm_ = &add<EngineGauge>(page, 1, Instrument::rpm);
  oil_ = &add<EngineGauge>(page, 1, Instrument::oil_pressure);
  coolant_ = &add<EngineGauge>(page, 1, Instrument::temperature);
  rudder_ = &add<RudderGauge>(page, 1);
  heel_ = &add<HeelGauge>(page, 1);
  tanks_ = &add<TankLevelsGauge>(page, 1);
  power_ = &add<PowerFeedsGauge>(page, 1);
  clock_ = &add<ClockGauge>(page, 1);
  tanks_->set_tanks({{Message::fuel, 72, &Theme::amber}, {Message::fresh_water, 58},
                    {Message::grey_water, 34, &Theme::muted}, {Message::black_water, 12, &Theme::muted}});
}

void Demo::add_motion(Grid& page) {
  using Motion = MotionChart::Motion;
  horizon_ = &add<ArtificialHorizonGauge>(page, 1);
  turn_ = &add<RateOfTurnGauge>(page, 1);
  turn_->set_limit_deg_per_min(90);
  heave_ = &add<MotionChart>(page, 1, Motion::heave);
  yaw_ = &add<MotionChart>(page, 1, Motion::yaw);
  sway_ = &add<MotionChart>(page, 1, Motion::sway);
  surge_ = &add<MotionChart>(page, 1, Motion::surge);
  for (auto* chart : {heave_, yaw_, sway_, surge_}) {
    chart->set_history_retention(2min);
    chart->set_interaction_enabled(true);
  }
}

void Demo::add_weather(Grid& page) {
  using Metric = EnvironmentalMetric;
  air_ = &add<EnvironmentalGauge>(page, 1, Metric::air_temperature);
  humidity_ = &add<EnvironmentalGauge>(page, 1, Metric::humidity);
  light_ = &add<EnvironmentalGauge>(page, 1, Metric::illuminance);
  solar_ = &add<EnvironmentalGauge>(page, 1, Metric::solar_radiation);
  pressure_ = &add<EnvironmentalChart>(page, 2, Metric::pressure);
  add<MoonPhaseGauge>(page, 1).set_phase(0.31);
  sun_ = &add<SolarEventsGauge>(page, 1);
}

void Demo::add_water(Grid& page) {
  using Metric = EnvironmentalMetric;
  depth_ = &add<EnvironmentalGauge>(page, 1, Metric::depth);
  depth_->set_depth_reference(DepthReference::keel);
  sea_ = &add<EnvironmentalGauge>(page, 1, Metric::sea_temperature);
  tide_ = &add<EnvironmentalGauge>(page, 1, Metric::tide_elevation);
  tide_->set_tide_datum("MLLW");
  current_ = &add<CurrentGauge>(page, 1);
  depth_history_ = &add<EnvironmentalChart>(page, 2, Metric::depth);
  depth_history_->set_depth_reference(DepthReference::keel);
  tide_history_ = &add<EnvironmentalChart>(page, 2, Metric::tide_elevation);
  tide_history_->set_tide_datum("MLLW");
  for (auto* chart : {wind_history_, pressure_, depth_history_, tide_history_}) {
    chart->set_interaction_enabled(true);
    // Simulated time, so that snapshots of the same moment are identical.
    chart->set_clock_sources({{}, [this] { return wall_ + (now_ - start_); }});
  }

  using Chart = TimeSeriesChart;
  std::vector<Chart::Observation> observations;
  for (int minute = -120; minute <= 0; minute += 6)
    observations.push_back({wall_ + minute * 1min, Reading<double>::measured(tide_at(minute / 60.0))});
  tide_history_->append_observations(observations);
  std::vector<Chart::Prediction> predictions;
  for (int minute = 0; minute <= 24 * 60; minute += 10) predictions.push_back({wall_ + minute * 1min, tide_at(minute / 60.0)});
  std::vector<Chart::ForecastEvent> events;
  for (int half = 0; half < 4; ++half) {
    const double hours = 3.1 + 6.21 * half;
    events.push_back({wall_ + std::chrono::duration_cast<std::chrono::nanoseconds>(std::chrono::duration<double, std::ratio<3600>>(hours)),
                      tide_at(hours), half % 2 == 0 ? Chart::EventKind::high_tide : Chart::EventKind::low_tide});
  }
  tide_history_->set_predictions({wall_, wall_ + 24h}, predictions, events);
}

void Demo::sample_motion(TimePoint time) {
  const double t = std::chrono::duration<double>(time - start_).count();
  heave_->append_sample(time, heave_at(t));
  yaw_->append_sample(time, 1.2 + 5.4 * std::sin(0.20 * t));
  sway_->append_sample(time, 0.26 * std::sin(1.25 * t + 0.6) + 0.06 * std::cos(3.0 * t));
  surge_->append_sample(time, 0.31 * std::cos(1.25 * t) + 0.11 * std::sin(0.82 * t));
}

void Demo::sample_environment(TimePoint time) {
  const double t = std::chrono::duration<double>(time - start_).count();
  const auto wall = wall_ + (time - start_);
  wind_history_->append_observation(wall, wind_at(t));
  pressure_->append_observation(wall, pressure_at(t));
  depth_history_->append_observation(wall, depth_at(t));
}

void Demo::update(TimePoint now) {
  now_ = now;
  for (; next_motion_ <= now; next_motion_ += motion_step) sample_motion(next_motion_);
  for (; next_environment_ <= now; next_environment_ += environment_step) sample_environment(next_environment_);

  const double t = std::chrono::duration<double>(now - start_).count();
  wind_->set_wind(38 + 9 * std::sin(t * 0.35) + 3 * std::sin(t * 1.2), wind_at(t));
  compass_->set_heading_deg(47 + 4 * std::sin(t * 0.2));
  waves_->set_direction_deg(54 + 18 * std::sin(0.14 * t), 92 + 4 * std::cos(0.12 * t));

  rpm_->set_reading(2150 + 60 * std::sin(t * 0.4));
  oil_->set_reading(54 + 1.5 * std::sin(t * 0.3));
  coolant_->set_reading(82 + std::sin(t * 0.05));
  rudder_->set_angle_deg(-6 + 5 * std::sin(t * 0.5));
  heel_->set_angle_deg(14 + 4 * std::sin(t * 0.85));
  power_->set_feeds({.shore_w = 0, .solar_w = 412 + 20 * std::sin(t * 0.1), .ac_load_w = 260, .dc_load_w = 145,
                     .battery_percent = 78, .battery_w = 18, .inverter_w = 280});
  const auto date = short_date(ui_.language(), 6, 24);
  clock_->set_time((std::chrono::hours(10) + std::chrono::minutes(9) + std::chrono::seconds(static_cast<long long>(t))) % std::chrono::hours(24),
                   date);
  sun_->set_events(5h + 47min, 20h + 29min, date);

  horizon_->set_attitude({9 * std::sin(0.85 * t + 0.9), 5.2 * std::cos(1.25 * t), heave_at(t)});
  turn_->set_rate_deg_per_min(64.8 * std::cos(0.20 * t));

  air_->set_reading(21.4 + 0.3 * std::sin(t * 0.03));
  humidity_->set_reading(63 + std::sin(t * 0.02));
  light_->set_reading(48200 + 900 * std::sin(t * 0.05));
  solar_->set_reading(612 + 14 * std::sin(t * 0.05));

  depth_->set_reading(depth_at(t));
  sea_->set_reading(17.8);
  tide_->set_reading(tide_at(t / 3600));
  current_->set_current(1.42 + 0.05 * std::sin(t * 0.1), 212 + 3 * std::sin(t * 0.07));
}
