// Copyright (c) 2026 Mikhail Grushinskiy

#include "uwd/time_series_chart.hpp"

#include <algorithm>
#include <cmath>
#include <ctime>
#include <iterator>
#include <limits>
#include <numeric>
#include <tuple>

namespace uwd {
namespace {

using Chart = TimeSeriesChart;
using Seconds = Chart::Seconds;
using Ticks = std::int64_t;

constexpr std::size_t max_samples = 250000;
constexpr Ticks latest_tick = std::numeric_limits<Ticks>::max();
constexpr Ticks earliest_tick = std::numeric_limits<Ticks>::min();

// Margins around the trace, in design units.
constexpr float left = 65, top = 43, right_margin = 22, bottom_margin = 40;

double elapsed(Ticks later, Ticks earlier) {
  const bool overflows = (earlier < 0 && later > latest_tick + earlier) || (earlier > 0 && later < earliest_tick + earlier);
  return overflows ? (static_cast<double>(later) - static_cast<double>(earlier)) * 1e-9
                   : static_cast<double>(later - earlier) * 1e-9;
}

Ticks shifted(Ticks time, double seconds) {
  const double delta = seconds * 1e9;
  if (std::isnan(delta)) return time;
  if (static_cast<double>(time) + delta >= 9.2e18) return latest_tick;
  if (static_cast<double>(time) + delta <= -9.2e18) return earliest_tick;
  // Two steps, because the shift alone may exceed the range of the ticks.
  const auto half = static_cast<Ticks>(delta / 2);
  return time + half + static_cast<Ticks>(delta - static_cast<double>(half));
}

TimePoint after(TimePoint now, double seconds) {
  // A day ahead is as good as never, and any later input schedules again.
  return now + std::chrono::duration_cast<Duration>(Seconds(std::clamp(seconds, 0.001, 86400.0)));
}

bool valid_duration(Seconds duration) { return duration > Seconds::zero() && std::isfinite(duration.count()); }

Text relative_label(double seconds) {
  const auto rounded = [](double value) { return number(value, std::abs(value - std::round(value)) < 0.05 ? 0 : 1); };
  if (seconds >= 86400) return rounded(seconds / 86400).add(" d");
  if (seconds >= 3600) return rounded(seconds / 3600).add(" h");
  if (seconds >= 60) return rounded(seconds / 60).add(" min");
  return (seconds < 1 ? number(seconds, 2) : seconds < 10 ? rounded(seconds) : number(seconds)).add(" s");
}

Text local_label(Language language, Ticks time, bool day, bool precise) {
  const auto seconds = static_cast<std::time_t>(time / 1000000000 - (time % 1000000000 < 0 ? 1 : 0));
  std::tm local{};
#ifdef _WIN32
  if (localtime_s(&local, &seconds) != 0) return "—";
#else
  if (!localtime_r(&seconds, &local)) return "—";
#endif
  Text text;
  if (day || precise) text.add(short_date(language, local.tm_mon + 1, local.tm_mday)).add(" ");
  text.add_padded(local.tm_hour, 2).add(":").add_padded(local.tm_min, 2);
  if (precise) text.add(":").add_padded(local.tm_sec, 2);
  return text;
}

std::optional<Message> event_text(Chart::EventKind kind) {
  switch (kind) {
    case Chart::EventKind::high_tide: return Message::high_tide;
    case Chart::EventKind::low_tide: return Message::low_tide;
    case Chart::EventKind::current_maximum: return Message::current_maximum;
    case Chart::EventKind::current_minimum: return Message::current_minimum;
    case Chart::EventKind::slack_water: return Message::slack_water;
  }
  return std::nullopt;
}

} // namespace

struct TimeSeriesChart::Plot {
  Ticks now;
  View view;
  double low, high;
  bool downward;
  float right, bottom;

  float x(double offset) const {
    return std::lerp(left, right, static_cast<float>(std::clamp((offset - view.first) / view.span(), 0.0, 1.0)));
  }
  float y(double value) const {
    const auto fraction = static_cast<float>(scale_fraction(value, low, high));
    return std::lerp(top + 7, bottom - 7, downward ? fraction : 1 - fraction);
  }
};

TimeSeriesChart::TimeSeriesChart(Options options) : MarineGauge(420, 200, true), options_(std::move(options)) {
  if (!std::isfinite(options_.minimum_half_range) || options_.minimum_half_range <= 0) options_.minimum_half_range = 0.1;
  options_.decimals = std::clamp(options_.decimals, 0, 6);
}

// Samples

std::optional<double> TimeSeriesChart::plotted(const Sample& sample) const {
  if (!has_indicator(sample.quality) || std::isnan(sample.value)) return std::nullopt;
  const double value = display_value(static_cast<double>(sample.value) + 360.0 * sample.turns);
  return std::isfinite(value) ? std::optional(value) : std::nullopt;
}

TimeSeriesChart::Sample TimeSeriesChart::make_sample(Ticks time, std::optional<double> value, const Sample* previous,
                                                     DataQuality quality) const {
  quality = checked_quality(quality);
  auto stored = value && std::isfinite(*value) ? prepare_value(*value) : std::nullopt;
  if (stored && options_.scale == Scale::bearing_degrees) stored = normalize_bearing(*stored);
  if (stored && options_.scale == Scale::continuous_degrees) stored = normalize_relative(*stored);
  Sample sample;
  sample.time = time;
  sample.value = static_cast<float>(stored.value_or(std::numeric_limits<double>::quiet_NaN()));
  if (!std::isfinite(sample.value)) {
    sample.value = std::numeric_limits<float>::quiet_NaN();
    if (has_indicator(quality)) quality = value ? DataQuality::invalid : DataQuality::unavailable;
  }
  if (options_.scale == Scale::bearing_degrees && sample.value >= 360) sample.value = 0; // Rounded up.
  sample.quality = quality;
  unwrap(sample, previous);
  return sample;
}

// Takes the shorter way round from the previous sample of an uninterrupted run.
void TimeSeriesChart::unwrap(Sample& sample, const Sample* previous) const {
  if (options_.scale != Scale::continuous_degrees) return;
  sample.turns = 0;
  const auto measured = [](const Sample& s) { return !std::isnan(s.value) && has_indicator(s.quality); };
  if (!previous || !measured(*previous) || !measured(sample)) return;
  const double step = static_cast<double>(sample.value) - static_cast<double>(previous->value);
  // A step of exactly half a turn counts as clockwise.
  const int turns = previous->turns + (step > 180 ? -1 : step <= -180 ? 1 : 0);
  sample.turns = static_cast<std::int16_t>(std::clamp(turns, -32767, 32767));
}

void TimeSeriesChart::unwrap_from(std::size_t index) {
  if (options_.scale != Scale::continuous_degrees) return;
  for (auto i = std::max<std::size_t>(index, 1); i < samples_.size(); ++i) unwrap(samples_[i], &samples_[i - 1]);
}

// Forecasts continue from the history before them, which a correction may turn.
void TimeSeriesChart::unwrap_forecasts(Ticks changed) {
  if (options_.scale != Scale::continuous_degrees) return;
  for (auto& issue : forecasts_) {
    const Sample* previous = changed <= issue.generated ? sample_before(issue.generated) : nullptr;
    if (!previous) continue;
    for (auto& sample : issue.samples) {
      unwrap(sample, previous);
      previous = &sample;
    }
  }
}

bool TimeSeriesChart::append_sample(TimePoint time, std::optional<double> value) {
  return append(Domain::monotonic, ticks(time), Reading<double>::measured(value));
}

bool TimeSeriesChart::append_observation(WallTime time, Reading<double> reading) {
  return append(Domain::absolute, ticks(time), reading);
}

bool TimeSeriesChart::append(Domain domain, Ticks time, Reading<double> reading) {
  if (!accepts(domain)) return false;
  const auto count = samples_.size();
  if (count > 0 && time < samples_.back().time) {
    const bool full = count == capacity_ && time < samples_.front().time;
    if (domain != Domain::absolute || full || elapsed(samples_.back().time, time) > retention()) return false;
  } else {
    received_ = reading.timestamp;
  }
  const auto at = samples_.partition(count, [&](const Sample& sample) { return sample.time < time; });
  const bool replaces = at < count && samples_[at].time == time;
  // The oldest sample keeps the turns it had before its predecessors were dropped.
  const auto sample = make_sample(time, reading.value, at > 0 ? &samples_[at - 1] : replaces ? &samples_[0] : nullptr, reading.quality);
  if (replaces) samples_[at] = sample;
  else samples_.insert(at, sample, capacity_ + 1);
  unwrap_from(at + 1);
  unwrap_forecasts(time);
  domain_ = domain;
  trim();
  data_changed();
  return true;
}

bool TimeSeriesChart::append_observations(std::span<const Observation> observations) {
  if (!accepts(Domain::absolute)) return false;
  if (observations.empty()) return true;
  std::vector<Sample> incoming;
  incoming.reserve(observations.size());
  auto newest = ticks(observations.front().time);
  auto received = observations.front().reading.timestamp;
  for (const auto& entry : observations) {
    incoming.push_back(make_sample(ticks(entry.time), entry.reading.value, nullptr, entry.reading.quality));
    if (incoming.back().time >= newest) {
      newest = incoming.back().time;
      received = entry.reading.timestamp;
    }
  }
  if (samples_.empty() || newest >= samples_.back().time) received_ = received;
  const auto earlier = [](const Sample& a, const Sample& b) { return a.time < b.time; };
  std::stable_sort(incoming.begin(), incoming.end(), earlier);

  std::vector<Sample> merged;
  merged.reserve(samples_.size() + incoming.size());
  std::size_t old = 0;
  for (const auto& sample : incoming) {
    while (old < samples_.size() && samples_[old].time < sample.time) merged.push_back(samples_[old++]);
    if (old < samples_.size() && samples_[old].time == sample.time) ++old;
    if (!merged.empty() && merged.back().time == sample.time) merged.back() = sample;
    else merged.push_back(sample);
  }
  while (old < samples_.size()) merged.push_back(samples_[old++]);
  // Keep the turns of a continuous angle, then drop what retention excludes.
  if (!samples_.empty() && merged.front().time == samples_.front().time) unwrap(merged.front(), &samples_.front());
  samples_.assign(std::move(merged));
  unwrap_from(1);
  unwrap_forecasts(incoming.front().time);
  trim();
  std::vector<Sample> kept(samples_.size());
  for (std::size_t i = 0; i < kept.size(); ++i) kept[i] = samples_[i];
  samples_.assign(std::move(kept));
  domain_ = Domain::absolute;
  data_changed();
  return true;
}

void TimeSeriesChart::trim() {
  while (samples_.size() > capacity_ ||
         (!samples_.empty() && elapsed(samples_.back().time, samples_.front().time) > retention()))
    samples_.pop_front();
}

void TimeSeriesChart::clear() {
  samples_.clear();
  forecasts_.clear();
  manual_set_ = replay_running_ = false;
  domain_ = Domain::unset;
  reset_view();
  data_changed();
}

// Settings

void TimeSeriesChart::set_window(Seconds duration) {
  if (!valid_duration(duration)) return;
  window_ = duration;
  trim();
  invalidate();
}

void TimeSeriesChart::set_future_window(Seconds duration) {
  if (duration != Seconds::zero() && !valid_duration(duration)) return;
  future_window_ = duration;
  invalidate();
}

void TimeSeriesChart::set_history_retention(Seconds duration) {
  if (duration != Seconds::zero() && !valid_duration(duration)) return;
  retention_ = duration;
  trim();
  invalidate();
}

void TimeSeriesChart::set_sample_capacity(std::size_t capacity) {
  capacity_ = std::clamp<std::size_t>(capacity, 2, max_samples);
  trim();
  invalidate();
}

bool TimeSeriesChart::set_vertical_range(double low, double high) {
  if (!valid_range(low, high) || options_.scale == Scale::bearing_degrees) return false;
  fixed_range_ = {low, high};
  invalidate();
  return true;
}

void TimeSeriesChart::clear_vertical_range() {
  fixed_range_.reset();
  invalidate();
}

void TimeSeriesChart::set_axis_reference(Label reference) {
  reference_ = std::move(reference);
  invalidate();
}

void TimeSeriesChart::set_display_units(std::string unit) {
  options_.unit = std::move(unit);
  invalidate();
}

// Clocks

Ticks TimeSeriesChart::monotonic_now() const {
  return ticks(sources_.monotonic ? sources_.monotonic() : ReadingClock::now());
}

Ticks TimeSeriesChart::display_now(Domain domain) const {
  if (clock_mode_ != ClockMode::live)
    return replay_running_ ? shifted(cursor_, std::max(0.0, elapsed(monotonic_now(), replay_origin_)) * replay_rate_) : cursor_;
  if (domain == Domain::absolute) return sources_.absolute ? ticks(sources_.absolute()) : ticks(std::chrono::system_clock::now());
  return monotonic_now();
}

void TimeSeriesChart::set_clock_sources(ClockSources sources) {
  if (replay_running_) cursor_ = display_now();
  sources_ = std::move(sources);
  if (replay_running_) replay_origin_ = monotonic_now();
  invalidate();
}

void TimeSeriesChart::set_clock_mode(ClockMode mode) {
  if (mode > ClockMode::replay || mode == clock_mode_) return;
  cursor_ = domain_ == Domain::unset ? 0 : display_now();
  clock_mode_ = mode;
  manual_set_ = replay_running_ = false;
  reset_view();
  invalidate();
}

bool TimeSeriesChart::advance(Domain domain, Ticks now) {
  if (!accepts(domain) || (clock_mode_ == ClockMode::manual && manual_set_ && now < cursor_)) return false;
  if (clock_mode_ == ClockMode::manual && manual_set_ && now == cursor_) return true;
  domain_ = domain;
  clock_mode_ = ClockMode::manual;
  manual_set_ = true;
  replay_running_ = false;
  cursor_ = now;
  data_changed();
  return true;
}

bool TimeSeriesChart::seek(Domain domain, Ticks time) {
  if (clock_mode_ != ClockMode::replay || !accepts(domain)) return false;
  domain_ = domain;
  cursor_ = time;
  if (replay_running_) replay_origin_ = monotonic_now();
  reset_view();
  invalidate();
  return true;
}

bool TimeSeriesChart::resume_replay(double rate) {
  if (clock_mode_ != ClockMode::replay || domain_ == Domain::unset || !(rate > 0 && rate <= 1000)) return false;
  cursor_ = display_now();
  replay_origin_ = monotonic_now();
  replay_rate_ = rate;
  replay_running_ = true;
  invalidate();
  return true;
}

void TimeSeriesChart::pause_replay() {
  if (!replay_running_) return;
  cursor_ = display_now();
  replay_running_ = false;
  invalidate();
}

std::variant<TimePoint, TimeSeriesChart::WallTime> TimeSeriesChart::stamp(Ticks time) const {
  const std::chrono::nanoseconds since(time);
  if (domain_ == Domain::absolute) return WallTime(since);
  return TimePoint(std::chrono::duration_cast<Duration>(since));
}

std::optional<TimePoint> TimeSeriesChart::monotonic_display_time() const {
  return domain_ == Domain::monotonic ? std::optional(std::get<TimePoint>(stamp(display_now()))) : std::nullopt;
}

std::optional<TimeSeriesChart::WallTime> TimeSeriesChart::absolute_display_time() const {
  return domain_ == Domain::absolute ? std::optional(std::get<WallTime>(stamp(display_now()))) : std::nullopt;
}

// Forecasts

const TimeSeriesChart::Sample* TimeSeriesChart::sample_before(Ticks time) const {
  const auto end = samples_.partition(samples_.size(), [&](const Sample& sample) { return sample.time <= time; });
  return end > 0 ? &samples_[end - 1] : nullptr;
}

bool TimeSeriesChart::set_forecast(TimePoint now, Seconds horizon, const std::vector<TimedValue>& values) {
  if (!accepts(Domain::monotonic) || !valid_duration(horizon) || values.size() > forecast_retention_.sample_budget) return false;
  const auto start = ticks(now);
  Forecast forecast{start, start, latest_tick, {}, {}};
  forecast.samples.reserve(values.size());
  const Sample* previous = sample_before(start);
  auto last = start;
  for (const auto& value : values) {
    const auto time = ticks(value.time);
    if (time < last || (time == last && !forecast.samples.empty())) return false;
    last = time;
    if (elapsed(time, start) > horizon.count()) continue;
    forecast.samples.push_back(make_sample(time, value.value, previous, DataQuality::estimated));
    previous = &forecast.samples.back();
  }
  store_forecast(Domain::monotonic, std::move(forecast));
  future_window_ = horizon;
  return true;
}

bool TimeSeriesChart::set_predictions(const ForecastIssue& issue, const std::vector<Prediction>& values,
                                      const std::vector<ForecastEvent>& events) {
  if (!accepts(Domain::absolute) || issue.generated_at >= issue.expires_at ||
      values.size() + events.size() > forecast_retention_.sample_budget) return false;
  const auto generated = ticks(issue.generated_at);
  Forecast forecast{generated, std::max(generated, ticks(issue.available_at.value_or(issue.generated_at))),
                    ticks(issue.expires_at), {}, {}};
  forecast.samples.reserve(values.size());
  const Sample* previous = sample_before(generated);
  for (const auto& value : values) {
    const auto time = ticks(value.valid_at);
    if (time < generated || (!forecast.samples.empty() && time <= forecast.samples.back().time)) return false;
    forecast.samples.push_back(make_sample(time, value.value, previous, DataQuality::estimated));
    previous = &forecast.samples.back();
  }
  for (const auto& event : events)
    if (values.empty() || event.valid_at < values.front().valid_at || event.valid_at > values.back().valid_at ||
        !std::isfinite(event.value) || !prepare_value(event.value) || !event_text(event.kind)) return false;
  forecast.events = events;
  std::ranges::stable_sort(forecast.events, {}, &ForecastEvent::valid_at);
  const double horizon = forecast.samples.empty() ? 0 : elapsed(forecast.samples.back().time, generated);
  store_forecast(Domain::absolute, std::move(forecast));
  if (future_window_ == Seconds::zero()) future_window_ = Seconds(horizon);
  return true;
}

void TimeSeriesChart::store_forecast(Domain domain, Forecast forecast) {
  forecast.has_content = !forecast.events.empty() ||
      std::ranges::any_of(forecast.samples, [&](const Sample& sample) { return plotted(sample).has_value(); });
  const auto key = [](const Forecast& issue) { return std::pair(issue.generated, issue.available); };
  const auto at = std::ranges::lower_bound(forecasts_, key(forecast), {}, key);
  if (at != forecasts_.end() && key(*at) == key(forecast)) *at = std::move(forecast);
  else forecasts_.insert(at, std::move(forecast));
  domain_ = domain;
  prune_forecasts(display_now());
  invalidate();
}

// Drops superseded issues by age, then the oldest ones until the rest fit the budget.
void TimeSeriesChart::prune_forecasts(Ticks now) {
  const auto* current = forecast_at(now);
  if (current) {
    const auto keep = std::pair(current->generated, current->available);
    auto newest = current->available;
    for (const auto& issue : forecasts_)
      if (issue.available <= now) newest = std::max(newest, issue.available);
    std::erase_if(forecasts_, [&](const Forecast& issue) {
      return std::pair(issue.generated, issue.available) != keep && issue.available <= now &&
          elapsed(newest, issue.available) > forecast_retention_.duration.count();
    });
  }
  std::size_t entries = 0;
  for (const auto& issue : forecasts_) entries += issue.samples.size() + issue.events.size();
  auto keep = forecasts_.begin();
  while (keep != forecasts_.end() && (static_cast<std::size_t>(forecasts_.end() - keep) > forecast_retention_.max_issues ||
                                      entries > forecast_retention_.sample_budget)) {
    entries -= keep->samples.size() + keep->events.size();
    ++keep;
  }
  forecasts_.erase(forecasts_.begin(), keep);
}

bool TimeSeriesChart::set_forecast_retention(ForecastRetention retention) {
  if (!valid_duration(retention.duration) || retention.max_issues == 0 || retention.max_issues > 512 ||
      retention.sample_budget == 0 || retention.sample_budget > max_samples) return false;
  forecast_retention_ = retention;
  prune_forecasts(display_now());
  invalidate();
  return true;
}

void TimeSeriesChart::clear_forecast() {
  forecasts_.clear();
  invalidate();
}

const TimeSeriesChart::Forecast* TimeSeriesChart::forecast_at(Ticks now) const {
  const auto issue = std::find_if(forecasts_.rbegin(), forecasts_.rend(),
                                  [&](const Forecast& candidate) { return candidate.available <= now; });
  return issue == forecasts_.rend() ? nullptr : &*issue;
}

bool TimeSeriesChart::active(const Forecast* forecast, Ticks now) {
  return forecast && forecast->has_content && now < forecast->expires && now <= forecast->samples.back().time;
}

bool TimeSeriesChart::has_active_forecast() const {
  const auto now = display_now();
  return active(forecast_at(now), now);
}

// Inspection

std::optional<double> TimeSeriesChart::interpolate(const Sample& a, const Sample& b, double fraction) const {
  const auto first = plotted(a), last = plotted(b);
  if (!first || !last) return std::nullopt;
  if (options_.scale == Scale::bearing_degrees)
    return normalize_bearing(*first + *normalize_relative(*last - *first) * fraction);
  return std::lerp(*first, *last, fraction);
}

std::optional<TimeSeriesChart::Inspection> TimeSeriesChart::inspect_at(TimePoint time) const {
  return domain_ == Domain::monotonic ? inspect(ticks(time), display_now()) : std::nullopt;
}

std::optional<TimeSeriesChart::Inspection> TimeSeriesChart::inspect_at(WallTime time) const {
  return domain_ == Domain::absolute ? inspect(ticks(time), display_now()) : std::nullopt;
}

std::optional<TimeSeriesChart::Inspection> TimeSeriesChart::inspect(Ticks time, Ticks now) const {
  if (time <= now) {
    const auto end = samples_.partition(samples_.size(), [&](const Sample& sample) { return sample.time <= now; });
    auto next = samples_.partition(end, [&](const Sample& sample) { return sample.time < time; });
    if (next == end) return std::nullopt;
    if (samples_[next].time != time) {
      // Between two connected samples, the nearer one.
      if (next == 0 || !plotted(samples_[next]) || !plotted(samples_[next - 1])) return std::nullopt;
      if (elapsed(time, samples_[next - 1].time) <= elapsed(samples_[next].time, time)) --next;
    }
    const auto value = plotted(samples_[next]);
    if (!value) return std::nullopt;
    return Inspection{stamp(samples_[next].time), *value, false, false, samples_[next].quality};
  }
  const auto* issue = forecast_at(now);
  if (!active(issue, now)) return std::nullopt;
  const auto next = std::ranges::lower_bound(issue->samples, time, {}, &Sample::time);
  if (next == issue->samples.end()) return std::nullopt;
  const bool between = next->time != time;
  if (between && next == issue->samples.begin()) return std::nullopt;
  const auto value = between
      ? interpolate(*std::prev(next), *next, elapsed(time, std::prev(next)->time) / elapsed(next->time, std::prev(next)->time))
      : plotted(*next);
  if (!value) return std::nullopt;
  return Inspection{stamp(time), *value, true, between, DataQuality::estimated};
}

// View and gestures

bool TimeSeriesChart::following_clock() const {
  return (!view_start_ && view_scale_ == 1) || (return_at_ && ReadingClock::now() >= *return_at_);
}

TimeSeriesChart::View TimeSeriesChart::viewport(Ticks now) const {
  if (following_clock()) return {-window_.count(), future_window_.count()};
  const double first = view_start_ ? elapsed(clamp_view_start(*view_start_, now), now) : -window_.count() * view_scale_;
  return {first, first + full_span() * view_scale_};
}

Ticks TimeSeriesChart::clamp_view_start(Ticks first, Ticks now) const {
  const auto usual = shifted(now, -window_.count() * view_scale_);
  auto earliest = usual, latest = usual;
  if (!samples_.empty()) {
    earliest = std::min(earliest, samples_.front().time);
    latest = std::max(latest, std::min(now, samples_.back().time));
  }
  if (const auto* issue = forecast_at(now); active(issue, now))
    latest = std::max(latest, std::min(issue->samples.back().time, shifted(now, future_window_.count())));
  return std::clamp(first, earliest, std::max(usual, shifted(latest, -full_span() * view_scale_)));
}

void TimeSeriesChart::touch_view() {
  return_at_.reset();
  // Delays beyond a few decades would overflow the clock.
  if (return_delay_ > Seconds::zero())
    return_at_ = ReadingClock::now() + std::chrono::duration_cast<Duration>(std::min(return_delay_, Seconds(1e9)));
  invalidate();
}

void TimeSeriesChart::set_return_to_live_after(Seconds delay) {
  if (!std::isfinite(delay.count()) || delay < Seconds::zero()) return;
  if (following_clock()) reset_view();
  return_delay_ = delay;
  if (view_start_) touch_view();
}

bool TimeSeriesChart::zoom_view(double factor, double anchor_fraction) {
  if (!std::isfinite(factor) || factor <= 0 || !std::isfinite(anchor_fraction)) return false;
  if (following_clock()) reset_view();
  const double scale = std::clamp(view_scale_ / factor, 1.0 / 64, 1.0);
  if (scale == view_scale_) return false;
  const auto now = display_now();
  const auto view = viewport(now);
  const double offset = view.first + view.span() * std::clamp(anchor_fraction, 0.0, 1.0) * (1 - scale / view_scale_);
  view_scale_ = scale;
  view_start_ = clamp_view_start(shifted(now, offset), now);
  touch_view();
  return true;
}

bool TimeSeriesChart::pan_view(double fraction) {
  if (!std::isfinite(fraction) || fraction == 0) return false;
  if (following_clock()) reset_view();
  const auto now = display_now();
  const auto view = viewport(now);
  const auto before = clamp_view_start(shifted(now, view.first), now);
  const auto start = clamp_view_start(shifted(now, view.first + view.span() * std::clamp(fraction, -1.0, 1.0)), now);
  if (start == before) return false;
  view_start_ = start;
  touch_view();
  return true;
}

void TimeSeriesChart::reset_view() {
  if (!view_start_ && view_scale_ == 1 && !cursor_fraction_) return;
  view_start_.reset();
  view_scale_ = 1;
  return_at_.reset();
  cursor_fraction_.reset();
  invalidate();
}

std::optional<double> TimeSeriesChart::fraction_at(Point position) const {
  const auto placement = fit();
  if (!(placement.scale > 0)) return std::nullopt;
  const auto point = placement.to_design(position);
  const float right = canvas().x - right_margin, bottom = canvas().y - bottom_margin;
  if (point.x < left || point.x > right || point.y < top || point.y > bottom) return std::nullopt;
  return (point.x - left) / (right - left);
}

void TimeSeriesChart::move_cursor(std::optional<double> fraction) {
  if (return_at_ && ReadingClock::now() >= *return_at_) reset_view();
  if (cursor_fraction_ == fraction) return;
  cursor_fraction_ = fraction;
  invalidate();
}

void TimeSeriesChart::set_interaction_enabled(bool enabled) {
  if (interactive_ && !enabled) reset_view();
  interactive_ = enabled;
}

bool TimeSeriesChart::on_gesture(const Gesture& gesture) {
  using Kind = Gesture::Kind;
  if (!interactive_) return MarineGauge::on_gesture(gesture);
  switch (gesture.kind) {
    case Kind::tap: {
      const auto fraction = fraction_at(gesture.position);
      if (!fraction) return MarineGauge::on_gesture(gesture);
      move_cursor(fraction);
      touch_view();
      return true;
    }
    case Kind::double_tap:
      reset_view();
      return true;
    case Kind::hover: move_cursor(fraction_at(gesture.position)); return true;
    case Kind::leave: move_cursor({}); return true;
    case Kind::drag_begin:
    case Kind::drag: {
      if (gesture.kind == Kind::drag_begin && !fraction_at(gesture.start)) return false;
      const float width = (canvas().x - right_margin - left) * fit().scale;
      const bool panned = (gesture.kind == Kind::drag_begin || !scrubbing_) && pan_view(-gesture.delta.x / width);
      // With nothing hidden to pan to, the finger moves the cursor instead.
      if (gesture.kind == Kind::drag_begin) scrubbing_ = !panned && view_scale_ == 1;
      if (const auto fraction = fraction_at({gesture.position.x, gesture.start.y}); scrubbing_ && fraction) {
        move_cursor(fraction);
        touch_view();
      }
      return true;
    }
    case Kind::drag_end: return true;
    case Kind::pinch: zoom_view(gesture.scale, fraction_at(gesture.position).value_or(0.5)); return true;
    case Kind::wheel:
      if (gesture.delta.y != 0) zoom_view(std::exp(0.24 * gesture.delta.y), fraction_at(gesture.position).value_or(0.5));
      else pan_view(gesture.delta.x * 0.12);
      return true;
    case Kind::key:
      switch (gesture.key) {
        case Key::home:
        case Key::escape: reset_view(); return true;
        case Key::plus: zoom_view(1.5); return true;
        case Key::minus: zoom_view(1 / 1.5); return true;
        case Key::left:
        case Key::right:
          move_cursor(std::clamp(cursor_fraction_.value_or(0.5) + (gesture.key == Key::left ? -0.025 : 0.025), 0.0, 1.0));
          touch_view();
          return true;
        default: return false;
      }
    default: return MarineGauge::on_gesture(gesture);
  }
}

// Drawing

// When a sample arrived, for its staleness. Only the newest one's reception
// is stored. An older one is on display after the clock was set back, and
// arrived about as much earlier as it was measured earlier.
TimePoint TimeSeriesChart::received(const Sample& sample) const {
  const auto lag = std::chrono::duration_cast<Duration>(Seconds(std::min(elapsed(samples_.back().time, sample.time), 1e9)));
  return received_ < TimePoint::min() + lag ? TimePoint::min() : received_ - lag;
}

Text TimeSeriesChart::time_label(const Frame& frame, Ticks now, double offset, bool precise) const {
  if (domain_ == Domain::absolute && (future_window_ > Seconds::zero() || precise))
    return local_label(frame.language(), shifted(now, offset), full_span() * view_scale_ >= 86400, precise);
  if (offset == 0) return frame.tr(Message::now);
  return Text(offset < 0 ? "−" : "+").add(relative_label(std::abs(offset)));
}

// Draws at most the first, lowest, highest and last sample of each pixel
// column, so a long history costs no more than a short one.
template<class Samples>
void TimeSeriesChart::draw_trace(Frame& frame, const Plot& plot, const Samples& samples, std::size_t begin,
                                 std::size_t end, Color color, bool dashed,
                                 std::optional<std::pair<double, double>> entry,
                                 std::optional<std::pair<double, double>> exit) const {
  auto& p = frame.paint;
  const bool bearings = options_.scale == Scale::bearing_degrees;
  const float columns_per_unit = std::max(p.transform().scale, 0.01f);
  struct Vertex {
    float x;
    double value;
  };
  Vertex last{};
  std::size_t run = 0;
  float dash = 0;

  const auto stroke = [&](Point from, Point to) {
    if (!dashed) return p.line(from, to, 1.7f, color);
    constexpr float on = 5, period = 9;
    const float length = std::hypot(to.x - from.x, to.y - from.y);
    for (float at = 0; at < length;) {
      const float phase = std::fmod(dash, period);
      const float step = std::min(length - at, std::max(0.01f, phase < on ? on - phase : period - phase));
      if (phase < on) {
        const auto along = [&](float d) { return Point{std::lerp(from.x, to.x, d / length), std::lerp(from.y, to.y, d / length)}; };
        p.line(along(at), along(at + step), 1.7f, color);
      }
      at += step;
      dash += step;
    }
  };
  const auto emit = [&](Vertex next) {
    if (run > 0) {
      const Point from{last.x, plot.y(last.value)}, to{next.x, plot.y(next.value)};
      const double change = next.value - last.value;
      if (bearings && std::abs(change) > 180) {
        // Leave through north and enter on the other side.
        const double way = *normalize_relative(change), edge = way > 0 ? 360 : 0;
        const float x = std::lerp(last.x, next.x, static_cast<float>((edge - last.value) / way));
        stroke(from, {x, plot.y(edge)});
        stroke({x, plot.y(360 - edge)}, to);
      } else {
        stroke(from, to);
      }
    }
    last = next;
    ++run;
  };
  const auto finish = [&] {
    if (run == 1) p.disc({last.x, plot.y(last.value)}, 2.1f, color);
    run = 0;
  };

  struct {
    float column = 0;
    std::size_t count = 0;
    Vertex first{}, low{}, high{}, last{};
    bool low_first = false;
  } bucket;
  const auto flush = [&] {
    if (bucket.count == 0) return;
    emit(bucket.first);
    const auto distinct = [&](const Vertex& v) { return v.value != bucket.first.value && v.value != bucket.last.value; };
    const auto& a = bucket.low_first ? bucket.low : bucket.high;
    const auto& b = bucket.low_first ? bucket.high : bucket.low;
    if (distinct(a)) emit(a);
    if (distinct(b)) emit(b);
    if (bucket.count > 1) emit(bucket.last);
    bucket.count = 0;
  };
  const auto consume = [&](Vertex v) {
    const float column = std::floor(v.x * columns_per_unit);
    const bool crosses = bearings && bucket.count > 0 && std::abs(v.value - bucket.last.value) > 180;
    if (bucket.count > 0 && (column != bucket.column || crosses)) flush();
    if (bucket.count == 0) {
      bucket.column = column;
      bucket.first = bucket.low = bucket.high = v;
    } else if (v.value < bucket.low.value) {
      bucket.low = v;
      bucket.low_first = false;
    } else if (v.value > bucket.high.value) {
      bucket.high = v;
      bucket.low_first = true;
    }
    bucket.last = v;
    ++bucket.count;
  };

  if (entry) consume({plot.x(entry->first), entry->second});
  for (auto i = begin; i < end; ++i) {
    const auto value = plotted(samples[i]);
    if (value) {
      consume({plot.x(elapsed(samples[i].time, plot.now)), *value});
    } else {
      flush();
      finish();
    }
  }
  if (exit) consume({plot.x(exit->first), exit->second});
  flush();
  finish();
}

void TimeSeriesChart::draw_axis(Frame& frame, const Plot& plot, const Forecast* forecast, bool forecast_active) const {
  auto& p = frame.paint;
  const auto& s = frame.theme;
  const float right = plot.right, bottom = plot.bottom, middle = (left + right) / 2;
  const bool with_future = future_window_ > Seconds::zero();
  const float now_x = plot.x(0);
  const auto reference = reference_.in(frame.language());
  if (with_future && plot.view.last > 0)
    p.box({now_x, top, right - now_x, bottom - top}, 0, s.forecast.with_opacity(s.forecast_opacity));
  for (int i = 0; i < 3; ++i) {
    const double value = i == 0 ? plot.high : i == 1 ? std::midpoint(plot.low, plot.high) : plot.low;
    const float y = plot.y(value);
    p.line({left, y}, {right, y}, value == 0 ? 1.4f : 1.0f, value == 0 ? s.tick : s.border);
    p.text(number(value, options_.decimals).add(options_.unit), {left - 7, y}, 10.5f, s.muted, Align::right, false, 54);
  }
  p.text(time_label(frame, plot.now, plot.view.first, false), {left, bottom + 16}, 10.5f, s.muted, Align::left);
  p.text(time_label(frame, plot.now, plot.view.last, false), {right, bottom + 16}, 10.5f, s.muted, Align::right);
  if (!with_future) {
    p.text(time_label(frame, plot.now, std::midpoint(plot.view.first, plot.view.last), false), {middle, bottom + 16}, 10.5f, s.muted);
    p.text(reference, {middle, bottom + 31}, 9.5f, s.muted, Align::center, false, right - left);
    return;
  }
  if (plot.view.first <= 0 && plot.view.last >= 0) {
    p.line({now_x, top}, {now_x, bottom}, 1.3f, s.tick);
    // Between the times at both ends of the axis.
    const auto now = frame.tr(Message::now);
    const float half = p.measure(now, 8, true) / 2;
    p.text(now, {std::clamp(now_x, left + half, right - half), bottom + 6}, 8, s.text, Align::center, true);
  }
  auto legend = Message::no_forecast;
  if (forecast_active) legend = Message::measured_and_forecast;
  else if (forecast && forecast->has_content) legend = Message::forecast_expired;
  else if (!forecast && !forecasts_.empty()) legend = Message::forecast_not_yet_valid;
  p.text(Text(reference).add(reference.empty() ? "" : " · ").add(frame.tr(legend)), {middle, bottom + 31}, 9.5f, s.muted, Align::center,
         false, right - left);
}

void TimeSeriesChart::draw_events(Frame& frame, const Plot& plot, const Forecast& forecast) const {
  auto& p = frame.paint;
  const auto& s = frame.theme;
  const float right = plot.right;
  float last_peak = left - 100, last_trough = left - 100;
  for (const auto& event : forecast.events) {
    const auto time = ticks(event.valid_at);
    const double offset = elapsed(time, plot.now);
    if (offset < std::max(0.0, plot.view.first) || offset > plot.view.last) continue;
    const auto near = std::ranges::lower_bound(forecast.samples, time, {}, &Sample::time);
    const auto value = plotted(make_sample(time, event.value, near != forecast.samples.end() ? &*near : nullptr, DataQuality::estimated));
    if (!value) continue;
    const float x = plot.x(offset), y = plot.y(*value);
    p.disc({x, y}, 2.7f, s.amber);
    const bool peak = event.kind == EventKind::high_tide || event.kind == EventKind::current_maximum;
    float& previous = peak ? last_peak : last_trough;
    if (x - previous < 52) continue;
    p.text(frame.tr(*event_text(event.kind)), {std::clamp(x, left + 24, right - 24), y < top + 17 ? y + 10 : y - 9}, 9, s.text,
           Align::center, true, 45);
    previous = x;
  }
}

void TimeSeriesChart::schedule(Frame& frame, const Plot& plot, const Forecast* forecast, bool visible) const {
  if (return_at_ && ReadingClock::now() < *return_at_) frame.wake_at(*return_at_);
  if (clock_mode_ == ClockMode::manual || (clock_mode_ == ClockMode::replay && !replay_running_)) return;
  const double rate = replay_running_ ? replay_rate_ : 1;
  const bool with_future = future_window_ > Seconds::zero(), following = following_clock();
  const auto wake_after = [&](double seconds) { frame.wake_at(after(frame.now, seconds / rate)); };
  const auto boundary = [&](Ticks time) {
    if (time > plot.now && time != latest_tick) wake_after(elapsed(time, plot.now) + 1e-6);
  };
  // Something comes into a view that moves with the clock.
  const auto enters = [&](Ticks time) {
    const double wait = elapsed(time, plot.now) - plot.view.last;
    if (following && wait > 0) wake_after(wait + 1e-6);
    return wait > 0;
  };
  if (with_future) {
    for (const auto& issue : forecasts_) boundary(issue.available);
    if (active(forecast, plot.now)) {
      boundary(forecast->expires);
      boundary(forecast->samples.back().time);
      if (!visible) {
        for (const auto& sample : forecast->samples)
          if (enters(sample.time)) break;
        for (const auto& event : forecast->events)
          if (enters(ticks(event.valid_at))) break;
      }
    }
  }
  // Observations may be ahead of this computer's clock.
  const auto measured = samples_.partition(samples_.size(), [&](const Sample& sample) { return sample.time <= plot.now; });
  if (measured < samples_.size()) boundary(samples_[measured].time);
  if (!visible) return;
  // One design unit of travel at a time, and at most 25 frames a second.
  const double pixel = plot.view.span() / static_cast<double>((plot.right - left) * std::max(1.0f, frame.paint.transform().scale));
  if (following || (with_future && plot.view.first <= 0 && plot.view.last >= 0)) wake_after(std::max(0.04 * rate, pixel));
  else if (with_future && plot.view.first > 0) wake_after(plot.view.first); // The present comes into view.
  // Times relative to the present change even while the view stays.
  if (!following && (domain_ != Domain::absolute || !with_future)) wake_after(std::max(0.1 * rate, pixel));
}

void TimeSeriesChart::draw_content(Frame& frame) {
  auto& p = frame.paint;
  const auto& s = frame.theme;
  const Color accent = options_.accent.in(s);
  const auto now = display_now();
  const auto view = viewport(now);
  const auto* forecast = forecast_at(now);
  const bool forecasting = active(forecast, now) && future_window_ > Seconds::zero() && view.last > 0;

  const auto measured = samples_.partition(samples_.size(), [&](const Sample& sample) { return sample.time <= now; });
  const auto end = samples_.partition(measured, [&](const Sample& sample) { return elapsed(sample.time, now) <= view.last; });
  const auto begin = samples_.partition(end, [&](const Sample& sample) { return elapsed(sample.time, now) < view.first; });
  const auto* latest = begin < end ? &samples_[end - 1] : nullptr;
  const auto value = latest ? plotted(*latest) : std::nullopt;
  auto status = latest ? latest->quality : DataQuality::unavailable;
  if (value && clock_mode_ == ClockMode::live && following_clock())
    status = frame.quality(Reading<double>{value, received(*latest), status});
  Text readout(value ? "" : frame.quality_text(status));
  if (value) readout.add_number(*value, options_.decimals).add(options_.unit).add(frame.status_suffix(status));
  if (value && fixed_range_ && (*value < fixed_range_->first || *value > fixed_range_->second))
    readout.add(" ").add(frame.tr(Message::limit));

  // Fit the axis to everything visible.
  const bool centred = options_.scale == Scale::symmetric_zero;
  const float right = canvas().x - right_margin, bottom = canvas().y - bottom_margin;
  Plot plot{now, view, 0, 0, options_.increasing_downward, right, bottom};
  bool any = false;
  const auto include = [&](std::optional<double> point) {
    if (!point) return false;
    if (!any && !centred) plot.low = plot.high = *point;
    plot.low = std::min(plot.low, *point);
    plot.high = std::max(plot.high, *point);
    return any = true;
  };
  // Cuts the segment before a sample that crosses an edge of the view.
  using Cut = std::optional<std::pair<double, double>>;
  const auto cut = [&](const auto& points, std::size_t count, std::size_t next, double offset) -> Cut {
    if (next == 0 || next >= count) return std::nullopt;
    const double from = elapsed(points[next - 1].time, now), to = elapsed(points[next].time, now);
    if (offset <= from || offset >= to) return std::nullopt;
    const auto at = interpolate(points[next - 1], points[next], (offset - from) / (to - from));
    include(at);
    return at ? Cut(std::pair(offset, *at)) : std::nullopt;
  };
  const auto arrival = cut(samples_, measured, begin, view.first), departure = cut(samples_, measured, end, view.last);
  for (auto i = begin; i < end; ++i) include(plotted(samples_[i]));
  std::size_t first = 0, last = 0;
  Cut entry, exit;
  if (forecasting) {
    const auto& points = forecast->samples;
    const double leading = std::max(0.0, view.first);
    first = static_cast<std::size_t>(std::ranges::partition_point(points, [&](const Sample& sample) {
      return elapsed(sample.time, now) < leading;
    }) - points.begin());
    last = static_cast<std::size_t>(std::ranges::partition_point(points, [&](const Sample& sample) {
      return elapsed(sample.time, now) <= view.last;
    }) - points.begin());
    entry = cut(points, points.size(), first, leading);
    exit = cut(points, points.size(), last, view.last);
    for (auto i = first; i < last; ++i) include(plotted(points[i]));
    if (!any)
      for (const auto& event : forecast->events)
        if (const double offset = elapsed(ticks(event.valid_at), now); offset >= leading && offset <= view.last)
          include(display_value(event.value));
  }
  if (options_.scale == Scale::bearing_degrees) {
    plot.low = 0;
    plot.high = 360;
  } else if (fixed_range_) {
    std::tie(plot.low, plot.high) = *fixed_range_;
  } else {
    const double centre = centred ? 0 : std::midpoint(plot.low, plot.high);
    const double extent = std::max({options_.minimum_half_range, centre - plot.low, plot.high - centre});
    plot.low = centre - extent;
    plot.high = centre + extent;
  }
  schedule(frame, plot, forecast, any);

  const bool renamed = !forecasts_.empty() && !options_.forecast_title.empty();
  p.text((renamed ? options_.forecast_title : options_.title).in(frame.language()), {16, 22}, 14, s.text, Align::left, true, 232);
  p.text(readout, {canvas().x - 16, 22}, 17, status == DataQuality::valid ? accent : quality_color(s, status), Align::right, true, 140);
  p.box({left, top, right - left, bottom - top}, 4, s.face.with_opacity(0.42f));
  for (int i = 0; i <= 4; ++i) {
    const float x = std::lerp(left, right, static_cast<float>(i) / 4);
    p.line({x, top}, {x, bottom}, 1, s.border);
  }
  draw_axis(frame, plot, forecast, active(forecast, now));
  if (!any) {
    p.text(frame.tr(Message::no_data), {(left + right) / 2, (top + bottom) / 2}, 12, s.muted, Align::center, true, right - left);
    frame.readout(readout);
    return;
  }

  draw_trace(frame, plot, samples_, begin, end, accent, false, arrival, departure);
  if (value && has_indicator(status)) p.disc({plot.x(elapsed(latest->time, now)), plot.y(*value)}, 3, accent);
  if (forecasting) {
    draw_trace(frame, plot, forecast->samples, first, last, s.forecast, true, entry, exit);
    draw_events(frame, plot, *forecast);
  }
  if (cursor_fraction_ && !(return_at_ && ReadingClock::now() >= *return_at_)) {
    const double offset = view.first + *cursor_fraction_ * view.span();
    p.line({plot.x(offset), top}, {plot.x(offset), bottom}, 1, s.muted);
    if (const auto item = inspect(shifted(now, offset), now)) {
      const auto time = std::visit([](auto at) { return ticks(at); }, item->time);
      const auto source = item->predicted ? (item->interpolated ? Message::forecast_interpolated : Message::forecast)
          : item->quality == DataQuality::estimated ? Message::estimated : Message::measured;
      readout = Text(frame.tr(source)).add(" · ").add(domain_ == Domain::absolute ? time_label(frame, time, 0, true)
          : time_label(frame, now, elapsed(time, now), false));
      readout.add(" · ").add_number(item->value, options_.decimals).add(options_.unit);
      const double at = elapsed(time, now);
      if (at >= view.first && at <= view.last) // The nearest sample may lie outside.
        p.disc({plot.x(at), plot.y(item->value)}, 3.5f, item->predicted ? s.forecast : accent, s.text, 1);
      p.box({left + 4, top + 3, right - left - 8, 18}, 4, s.panel.with_opacity(0.94f));
      p.text(readout, {(left + right) / 2, top + 12}, 10, s.text, Align::center, true, right - left - 14);
    }
  }
  frame.readout(readout);
}

} // namespace uwd
