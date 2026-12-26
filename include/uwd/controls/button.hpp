#pragma once

#include "uwd/controls/control.hpp"

namespace uwd {

// Set on_tap to what it does. on_long_press works too, and then replaces the tap.
class Button : public Control {
public:
  enum class Style : std::uint8_t { plain, primary, danger, flat };
  explicit Button(Label text = {}, Style style = Style::plain) : text_(std::move(text)), style_(style) {}

  void set_text(Label text);
  void set_style(Style style);

protected:
  void draw(Frame& frame) override;

private:
  Label text_;
  Style style_;
};

} // namespace uwd
