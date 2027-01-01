// Copyright (c) 2026 Mikhail Grushinskiy

#pragma once

#include "controls_demo.hpp"
#include "uwd/uwd.hpp"

// Five pages of simulated instruments and one of controls, shared by the showcase and the snapshot tool.
class Demo {
public:
  using WallTime = uwd::TimeSeriesChart::WallTime;

  // Fills the charts with history that ends at these times.
  Demo(uwd::Ui& ui, uwd::TimePoint now, WallTime wall);
  // Feeds every instrument with the simulation's state at this time.
  void update(uwd::TimePoint now);
  uwd::Pages& pages() { return *pages_; }
  uwd::Tabs& tabs() { return *tabs_; } // On the last page.
  // Dusk, day and night in turn. A long press on any instrument does the same.
  void next_theme();

  static constexpr auto interval = std::chrono::milliseconds(50);

private:
  void add_wind(uwd::Grid& page);
  void add_vessel(uwd::Grid& page);
  void add_motion(uwd::Grid& page);
  void add_weather(uwd::Grid& page);
  void add_water(uwd::Grid& page);
  template<class T, class... Args>
  T& add(uwd::Grid& page, int span, Args&&... args);
  void sample_motion(uwd::TimePoint time);
  void sample_environment(uwd::TimePoint time);

  uwd::Ui& ui_;
  uwd::TimePoint start_, next_motion_, next_environment_, now_;
  WallTime wall_;

  uwd::Pages* pages_{};
  ControlsDemo controls_;
  uwd::Tabs* tabs_{};
  uwd::WindInstrumentPanel* wind_{};
  uwd::WaveDirectionGauge* waves_{};
  uwd::CompassGauge* compass_{};
  uwd::RudderGauge* rudder_{};
  uwd::HeelGauge* heel_{};
  uwd::EngineGauge *rpm_{}, *oil_{}, *coolant_{};
  uwd::TankLevelsGauge* tanks_{};
  uwd::PowerFeedsGauge* power_{};
  uwd::ClockGauge* clock_{};
  uwd::ArtificialHorizonGauge* horizon_{};
  uwd::RateOfTurnGauge* turn_{};
  uwd::MotionChart *heave_{}, *yaw_{}, *sway_{}, *surge_{};
  uwd::EnvironmentalGauge *air_{}, *humidity_{}, *light_{}, *solar_{};
  uwd::EnvironmentalGauge *depth_{}, *sea_{}, *tide_{};
  uwd::EnvironmentalChart *wind_history_{}, *pressure_{}, *depth_history_{}, *tide_history_{};
  uwd::CurrentGauge* current_{};
  uwd::SolarEventsGauge* sun_{};
};
