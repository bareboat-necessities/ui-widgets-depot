// Copyright (c) 2026 Mikhail Grushinskiy

#pragma once

#include "uwd/widget.hpp"

#include <optional>
#include <string>
#include <vector>

namespace uwd {

class CircularGauge : public Widget {
public:
  struct Zone {
    double from_value = 0;
    double to_value = 0;
    Ink color = &Theme::blue;
  };

  // Bearings are degrees clockwise from the top. Other lengths are shares of the dial radius.
  struct Style {
    float start_bearing = -135;
    float end_bearing = 135;
    int major_ticks = 9;
    int minor_ticks = 4;
    int decimals = 0;
    float ring_width = 0.10f;
    float zone_width = 0.055f;
    float value_arc_width = 0; // Above zero, an arc fills from the start of the scale to the value.
    float major_tick_length = 0.12f;
    float minor_tick_length = 0.07f;
    float label_radius = 0.66f;
    float title_offset = -0.24f; // Down from the centre.
    float unit_offset = 0.20f;
    float value_offset = 0.42f;
    float value_width = 1; // The widest the readout may be.
    float needle_length = 0.72f;
    float hub_radius = 0.08f;
    Ink accent = &Theme::needle; // The needle and value arc.
    bool show_unclamped_readout = false;
  };

  CircularGauge() = default;

  void set_range(double low, double high);
  void set_value(double value) { set_reading(Reading<double>::measured(value)); }
  void set_reading(Reading<double> reading);
  void clear_value() { set_reading({}); }
  const Reading<double>& reading() const { return reading_; }
  bool over_range() const;
  // The readout's value: the raw reading, or its position on the scale.
  std::optional<double> displayed_value() const;
  double value() const { return value_; }

  void set_title(Label title);
  void set_unit(std::string unit);
  void set_major_labels(std::vector<std::string> labels);
  void set_zones(std::vector<Zone> zones);
  void set_style(const Style& style);
  const Style& style() const { return style_; }
  void set_card_visible(bool visible);

  Point design_size() const override { return {250, 250}; }

protected:
  void draw(Frame& frame) override;

  virtual Text format_major_label(int index, double value) const;
  virtual Text format_value(double value) const;
  virtual Text readout_text(const Frame& frame, DataQuality quality) const;
  virtual DataQuality readout_quality(const Frame& frame) const { return frame.quality(reading_); }
  virtual bool accepts_value(double value) const { return std::isfinite(value); }
  float bearing(double value) const;
  const std::vector<std::string>& major_labels() const { return major_labels_; }

private:
  void draw_scale(Frame& frame) const;

  double low_ = 0, high_ = 100, value_ = 0;
  Reading<double> reading_;
  Label title_;
  std::string unit_;
  std::vector<std::string> major_labels_;
  std::vector<Zone> zones_;
  Style style_;
  bool card_ = true;
};

// The background shared by all instruments.
void draw_card(Frame& frame, Rect bounds);

} // namespace uwd
