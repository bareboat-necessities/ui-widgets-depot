// Copyright (c) 2026 Mikhail Grushinskiy

#pragma once

#include "uwd/widget.hpp"

#include <string>

namespace uwd {

// A single reading with its title, unit and quality. Values are in display units.
class NumericDisplay : public Widget {
public:
  explicit NumericDisplay(Label title = {}, std::string unit = {}, int decimals = 1);

  void set_reading(Reading<double> reading) { replace_reading(reading_, finite_reading(reading)); }
  void set_value(std::optional<double> value) { set_reading(Reading<double>::measured(value)); }
  const Reading<double>& reading() const { return reading_; }
  void set_title(Label title);
  void set_unit(std::string unit);
  void set_decimals(int decimals);
  void set_accent(Ink accent) { accent_ = accent; invalidate(); }
  void set_card_visible(bool visible) { card_ = visible; invalidate(); }
  Point design_size() const override { return {180, 100}; }

protected:
  void draw(Frame& frame) final;
  // Called only for finite values. The unit and quality are added by the base.
  virtual Text format_value(double value) const;

private:
  Reading<double> reading_;
  Label title_;
  std::string unit_;
  int decimals_;
  Ink accent_ = &Theme::text;
  bool card_ = true;
};

// A whole-degree course or heading, rounded through north (359.6 -> 000).
class BearingDisplay final : public NumericDisplay {
public:
  explicit BearingDisplay(Label title, std::string unit = "°")
      : NumericDisplay(std::move(title), std::move(unit), 0) {}

protected:
  Text format_value(double value) const override;
};

} // namespace uwd
