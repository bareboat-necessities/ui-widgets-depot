// Copyright (c) 2026 Mikhail Grushinskiy

#pragma once

#include "uwd/widget.hpp"

#include <array>
#include <cstddef>
#include <optional>
#include <string>
#include <vector>

namespace uwd {

// An on-screen keyboard for touchscreens whose system has none, such as a
// Raspberry Pi. Add one to the Ui. It appears at the bottom while a text field
// has the focus, and everything that fills the viewport makes room for it.
class Keyboard : public Widget {
public:
  // Three rows of letters, or up to four, in lower and upper case. QWERTY by default.
  struct Letters {
    std::vector<std::string> lower, upper;
  };
  Keyboard();
  explicit Keyboard(Letters letters);
  void set_letters(Letters letters);
  // Turn it off while a real keyboard is in use.
  void set_automatic(bool automatic);

protected:
  void draw(Frame& frame) override;
  bool on_gesture(const Gesture& gesture) override;
  void arrange() override { lay_out(); }
  Widget* hit(Point position) override;
  float docked_height(Rect area) const override;

private:
  enum class Layer : std::uint8_t { lower, upper, symbols, number };
  enum class Action : std::uint8_t { type, shift, symbols, letters, backspace, enter, hide };
  struct Cap {
    Action action;
    std::string text; // Typed, or written on the key.
    Rect area;
  };
  std::optional<InputKind> wanted() const;
  void set_layer(Layer layer);
  void lay_out();
  void press(std::size_t cap);

  Letters letters_;
  std::vector<Cap> caps_;
  std::optional<std::size_t> pressed_;
  Layer layer_ = Layer::lower;
  InputKind kind_ = InputKind::text;
  bool automatic_ = true;
};

} // namespace uwd
