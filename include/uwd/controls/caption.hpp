// Copyright (c) 2026 Mikhail Grushinskiy

#pragma once

#include "uwd/theme.hpp"
#include "uwd/widget.hpp"

namespace uwd {

// One line of text. It shrinks when it is wider than its bounds, and lets touches through.
class Caption : public Widget {
public:
  explicit Caption(Label text = {}, float size = 17) : text_(std::move(text)), size_(size) { set_touch_enabled(false); }

  void set_text(Label text);
  void set_size(float size);
  void set_align(Align align);
  void set_bold(bool bold);
  void set_ink(Ink ink);

  Point design_size() const override { return {160, size_ * 1.6f}; }

protected:
  void draw(Frame& frame) override;

private:
  Label text_;
  float size_;
  Align align_ = Align::left;
  bool bold_ = false;
  Ink ink_ = &Theme::text;
};

} // namespace uwd
