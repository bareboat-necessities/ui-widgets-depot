// Copyright (c) 2026 Mikhail Grushinskiy

#pragma once

#include "uwd/marine_gauges.hpp"

#include <chrono>
#include <cstdint>
#include <functional>
#include <optional>
#include <span>
#include <string>
#include <variant>
#include <vector>

namespace uwd {
namespace detail {

// A growing ring. Its storage doubles up to the limit the owner enforces.
template<class T>
class Ring {
public:
  std::size_t size() const { return size_; }
  bool empty() const { return size_ == 0; }
  T& operator[](std::size_t i) { return items_[slot(i)]; }
  const T& operator[](std::size_t i) const { return items_[slot(i)]; }
  const T& front() const { return (*this)[0]; }
  T& back() { return (*this)[size_ - 1]; }
  const T& back() const { return (*this)[size_ - 1]; }
  void push_back(const T& item, std::size_t limit) {
    if (size_ == items_.size()) reserve(std::max<std::size_t>(size_ + 1, std::min(std::max<std::size_t>(32, size_ * 2), limit)));
    items_[slot(size_)] = item;
    ++size_;
  }
  void insert(std::size_t at, const T& item, std::size_t limit) {
    push_back(item, limit);
    for (std::size_t i = size_ - 1; i > at; --i) (*this)[i] = (*this)[i - 1];
    (*this)[at] = item;
  }
  void pop_front() {
    first_ = slot(1);
    --size_;
  }
  void clear() { *this = {}; }
  void assign(std::vector<T> items) {
    size_ = items.size();
    first_ = 0;
    items_ = std::move(items);
  }
  // The first index in [0, end) for which the predicate no longer holds.
  template<class Predicate>
  std::size_t partition(std::size_t end, Predicate before) const {
    std::size_t low = 0;
    while (low < end) {
      const auto middle = low + (end - low) / 2;
      if (before((*this)[middle])) low = middle + 1;
      else end = middle;
    }
    return low;
  }

private:
  std::size_t slot(std::size_t i) const { return i < items_.size() - first_ ? first_ + i : first_ + i - items_.size(); }
  void reserve(std::size_t capacity) {
    std::vector<T> larger(capacity);
    for (std::size_t i = 0; i < size_; ++i) larger[i] = (*this)[i];
    items_ = std::move(larger);
    first_ = 0;
  }
  std::vector<T> items_;
  std::size_t first_ = 0, size_ = 0;
};

} // namespace detail

// History and forecast of one value. A chart binds to the steady clock with
// append_sample() and set_forecast(), or to UTC with append_observation() and
// set_predictions(), until clear().
class TimeSeriesChart : public MarineGauge {
public:
  using WallTime = std::chrono::time_point<std::chrono::system_clock, std::chrono::nanoseconds>;
  using Seconds = std::chrono::duration<double>;
  enum class Scale : std::uint8_t { automatic, symmetric_zero, continuous_degrees, bearing_degrees };
  enum class ClockMode : std::uint8_t { live, manual, replay };
  struct ClockSources {
    std::function<TimePoint()> monotonic;
    std::function<WallTime()> absolute;
  };

  struct Options {
    Label title;
    std::string unit;
    double minimum_half_range = 0.1;
    int decimals = 2;
    Scale scale = Scale::automatic;
    Ink accent = &Theme::blue;
    bool increasing_downward = false;
    Label forecast_title = {}; // Replaces the title once a forecast is set.
  };

  explicit TimeSeriesChart(Options options);

  // Samples on the steady clock arrive in order. UTC observations may arrive
  // late within the retention time. An equal timestamp replaces its reading,
  // and a missing value breaks the line. These return false when rejected.
  bool append_sample(TimePoint time, std::optional<double> value);
  bool append_observation(WallTime time, std::optional<double> value) {
    return append_observation(time, Reading<double>::measured(value));
  }
  bool append_observation(WallTime time, Reading<double> reading);
  struct Observation {
    WallTime time;
    Reading<double> reading;
  };
  // Merges a batch in any order. The last entry for a timestamp wins.
  bool append_observations(std::span<const Observation> observations);
  void clear();

  void set_window(Seconds duration);
  void set_future_window(Seconds duration);
  // Zero, the default, keeps as much history as the window shows.
  void set_history_retention(Seconds duration);
  void set_sample_capacity(std::size_t capacity); // 2 to 250,000. Each sample takes 16 bytes.
  bool set_vertical_range(double low, double high); // In display units.
  void clear_vertical_range();
  void set_axis_reference(Label reference);

  // Live follows the clock. Manual holds the time given last. Replay seeks and runs at any rate.
  void set_clock_mode(ClockMode mode);
  ClockMode clock_mode() const { return clock_mode_; }
  void set_clock_sources(ClockSources sources);
  bool advance_display_time(TimePoint now) { return advance(Domain::monotonic, ticks(now)); }
  bool advance_display_time(WallTime now) { return advance(Domain::absolute, ticks(now)); }
  bool seek(TimePoint time) { return seek(Domain::monotonic, ticks(time)); }
  bool seek(WallTime time) { return seek(Domain::absolute, ticks(time)); }
  bool resume_replay(double rate = 1.0);
  void pause_replay();
  bool replay_running() const { return replay_running_; }
  std::optional<TimePoint> monotonic_display_time() const;
  std::optional<WallTime> absolute_display_time() const;

  struct TimedValue {
    TimePoint time;
    std::optional<double> value;
  };
  bool set_forecast(TimePoint now, Seconds horizon, const std::vector<TimedValue>& values);

  struct Prediction {
    WallTime valid_at;
    std::optional<double> value;
  };
  struct ForecastIssue {
    WallTime generated_at;
    WallTime expires_at;
    std::optional<WallTime> available_at = {}; // When it could first be used, if later than its generation.
  };
  enum class EventKind : std::uint8_t { high_tide, low_tide, current_maximum, current_minimum, slack_water };
  struct ForecastEvent {
    WallTime valid_at;
    double value;
    EventKind kind;
  };
  // The newest issue available at the display time is shown, until it expires.
  // A repeated generation and availability replaces that issue.
  bool set_predictions(const ForecastIssue& issue, const std::vector<Prediction>& values,
                       const std::vector<ForecastEvent>& events = {});
  struct ForecastRetention {
    Seconds duration = std::chrono::hours(48);
    std::size_t max_issues = 8;
    std::size_t sample_budget = 20000; // Predictions and events of all issues together.
  };
  bool set_forecast_retention(ForecastRetention retention);
  void clear_forecast();
  bool has_active_forecast() const;
  std::size_t forecast_issue_count() const { return forecasts_.size(); }
  std::size_t sample_count() const { return samples_.size(); }

  struct Inspection {
    std::variant<TimePoint, WallTime> time;
    double value; // In display units.
    bool predicted;
    bool interpolated;
    DataQuality quality;
  };
  std::optional<Inspection> inspect_at(TimePoint time) const;
  std::optional<Inspection> inspect_at(WallTime time) const;

  // Tap to inspect, drag to pan or move the cursor, pinch or scroll to zoom, double tap to reset.
  void set_interaction_enabled(bool enabled);
  // How long an inspected view stays before it follows the clock again. Zero keeps it.
  void set_return_to_live_after(Seconds delay);
  bool zoom_view(double factor, double anchor_fraction = 0.5);
  bool pan_view(double fraction);
  void reset_view();
  bool following_clock() const;

protected:
  bool on_gesture(const Gesture& gesture) override;
  // Rejects a value by returning nothing.
  virtual std::optional<double> prepare_value(double value) const { return value; }
  // From the stored unit to the displayed one.
  virtual double display_value(double value) const { return value; }
  void set_display_units(std::string unit);

private:
  enum class Domain : std::uint8_t { unset, monotonic, absolute };
  using Ticks = std::int64_t; // Nanoseconds since the epoch of the chart's clock.
  struct Sample {
    Ticks time = 0;
    float value = 0; // NaN when missing.
    std::int16_t turns = 0; // Whole turns of a continuous angle.
    DataQuality quality = DataQuality::valid;
  };
  static_assert(sizeof(Sample) == 16);
  struct Forecast {
    Ticks generated, available, expires;
    std::vector<Sample> samples;
    std::vector<ForecastEvent> events;
    bool has_content = false;
  };
  struct View {
    double first, last; // Seconds from the display time.
    double span() const { return last - first; }
  };
  struct Plot;
  template<class Time>
  static Ticks ticks(Time time) {
    return std::chrono::duration_cast<std::chrono::nanoseconds>(time.time_since_epoch()).count();
  }

  Sample make_sample(Ticks time, std::optional<double> value, const Sample* previous, DataQuality quality) const;
  void unwrap(Sample& sample, const Sample* previous) const;
  void unwrap_from(std::size_t index);
  void unwrap_forecasts(Ticks changed);
  std::optional<double> plotted(const Sample& sample) const;
  std::optional<double> interpolate(const Sample& a, const Sample& b, double fraction) const;
  bool accepts(Domain domain) const { return domain_ == Domain::unset || domain_ == domain; }
  bool append(Domain domain, Ticks time, Reading<double> reading);
  void trim();
  double retention() const { return retention_ > Seconds::zero() ? retention_.count() : window_.count(); }
  bool advance(Domain domain, Ticks now);
  bool seek(Domain domain, Ticks time);
  Ticks monotonic_now() const;
  Ticks display_now(Domain domain) const;
  Ticks display_now() const { return display_now(domain_); }
  const Sample* sample_before(Ticks time) const;
  void store_forecast(Domain domain, Forecast forecast);
  void prune_forecasts(Ticks now);
  const Forecast* forecast_at(Ticks now) const;
  static bool active(const Forecast* forecast, Ticks now);
  std::optional<Inspection> inspect(Ticks time, Ticks now) const;
  std::variant<TimePoint, WallTime> stamp(Ticks time) const;

  double full_span() const { return window_.count() + future_window_.count(); }
  View viewport(Ticks now) const;
  Ticks clamp_view_start(Ticks first, Ticks now) const;
  void touch_view();
  std::optional<double> fraction_at(Point position) const;
  void move_cursor(std::optional<double> fraction);

  void draw_content(Frame& frame) final;
  void draw_axis(Frame& frame, const Plot& plot, const Forecast* forecast, bool forecast_active) const;
  template<class Samples>
  void draw_trace(Frame& frame, const Plot& plot, const Samples& samples, std::size_t begin, std::size_t end,
                  Color color, bool dashed, std::optional<std::pair<double, double>> entry,
                  std::optional<std::pair<double, double>> exit) const;
  void draw_events(Frame& frame, const Plot& plot, const Forecast& forecast) const;
  void schedule(Frame& frame, const Plot& plot, const Forecast* forecast, bool visible) const;
  TimePoint received(const Sample& sample) const;
  Text time_label(const Frame& frame, Ticks now, double offset, bool precise) const;

  Options options_;
  Label reference_;
  Seconds window_{20}, future_window_{}, retention_{};
  std::size_t capacity_ = 12000;
  detail::Ring<Sample> samples_;
  TimePoint received_{}; // Of the newest sample.
  std::vector<Forecast> forecasts_; // Ordered by generation, then availability.
  ForecastRetention forecast_retention_;
  std::optional<std::pair<double, double>> fixed_range_;

  Domain domain_ = Domain::unset;
  ClockMode clock_mode_ = ClockMode::live;
  bool manual_set_ = false;
  bool replay_running_ = false;
  bool interactive_ = false;
  bool scrubbing_ = false;
  Ticks cursor_ = 0; // Display time of the manual and replay modes.
  Ticks replay_origin_ = 0;
  double replay_rate_ = 1;
  ClockSources sources_;

  std::optional<Ticks> view_start_;
  double view_scale_ = 1;
  Seconds return_delay_{30};
  std::optional<TimePoint> return_at_;
  std::optional<double> cursor_fraction_;
};

} // namespace uwd
