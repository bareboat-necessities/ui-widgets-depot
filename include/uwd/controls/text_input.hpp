// Copyright (c) 2026 Mikhail Grushinskiy

#pragma once

#include "uwd/controls/control.hpp"

#include <cstddef>
#include <optional>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace uwd {

// One line that the user edits: the common part of TextInput and NumberInput.
// Tap to place the caret, drag to select and hold to select everything.
class LineInput : public Control {
public:
  std::optional<TextRequest> text_request() const override;

protected:
  explicit LineInput(InputKind kind) : kind_(kind) {}

  void draw(Frame& frame) override;
  bool on_gesture(const Gesture& gesture) override;
  void activate() override {} // The keyboard opens because the field gets the focus.

  // The user changed the text. The field may be gone after its callbacks.
  virtual void edited() {}
  // Enter was pressed or the focus left. Returns whether Enter was used.
  virtual bool submitted(bool /*by_enter*/) { return false; }
  // What a change would make of the text. Returns whether it may.
  virtual bool allows(std::string_view /*text*/) const { return true; }
  // The part that holds the text, within the bounds.
  virtual Rect text_area() const;

  InputKind kind() const { return kind_; }
  const std::string& content() const { return text_; }
  void set_content(std::string_view text);
  void select_all();
  void draw_text(Frame& frame, Align align, const Text& placeholder);

private:
  struct Cell { // A character as drawn, from left to right.
    std::uint32_t offset;
    bool right_to_left;
    float left, right;
  };
  template<class Advance>
  void find_cells(std::vector<Cell>& cells, Language language, Advance advance_of) const;
  void lay_out(const Frame& frame);
  static float caret_x(const std::vector<Cell>& cells, std::size_t offset);
  std::size_t offset_at(float x) const;
  std::pair<std::size_t, std::size_t> selection() const;
  bool replace_selection(std::string_view text); // Returns whether the text changed.
  void move_caret(std::size_t offset, bool extend);
  bool key(const Gesture& gesture);
  std::size_t before(std::size_t offset) const;
  std::size_t after(std::size_t offset) const;

  InputKind kind_;
  std::string text_;
  std::size_t caret_ = 0, anchor_ = 0; // Bytes. The selection lies between them.
  std::vector<Cell> cells_;
  float origin_ = 0; // Of the cells on screen.
  float scroll_ = 0;
  TimePoint blink_from_{}; // Zero to start over with the next frame.
};

class TextInput : public LineInput {
public:
  explicit TextInput(std::string_view text = {}, InputKind kind = InputKind::text) : LineInput(kind) { set_content(text); }

  std::string_view text() const { return content(); }
  void set_text(std::string_view text) { set_content(text); } // Does not call on_change.
  void set_placeholder(Label text);                           // Shown while the field is empty.
  void set_max_length(std::size_t characters);                // For what the user types.
  std::function<void(std::string_view)> on_change;
  // Enter. Without this a Form goes to its next field.
  std::function<void()> on_submit;

protected:
  void draw(Frame& frame) override;
  void edited() override;
  bool submitted(bool by_enter) override;
  bool allows(std::string_view text) const override;

private:
  Label placeholder_;
  std::size_t max_length_ = 1000;
};

// A number to type, or to change with a button at either side. Hold a button to repeat it.
class NumberInput : public LineInput {
public:
  struct Options {
    double value = 0;
    double low = 0, high = 100, step = 1;
    int decimals = 0; // Up to 6.
    std::string unit = {};
  };
  NumberInput() : NumberInput(Options{}) {}
  explicit NumberInput(Options options);

  double value() const { return options_.value; }
  void set_value(double value); // Clamps it. Does not call on_change.
  void set_range(double low, double high);
  // After a step, or once the typed number is complete.
  std::function<void(double)> on_change;
  // None after a tap on a button at the side, which needs no keyboard.
  std::optional<TextRequest> text_request() const override;

protected:
  void draw(Frame& frame) override;
  bool on_gesture(const Gesture& gesture) override;
  void activate() override;
  bool accepts(Point position) const override { return part_at(position) == part_; }
  bool submitted(bool by_enter) override;
  bool allows(std::string_view text) const override;
  Rect text_area() const override;

private:
  enum class Part : std::uint8_t { field, less, more };
  Part part_at(Point position) const;
  double clamped(double value) const;
  Text value_text() const;
  double typed_value() const;
  void change(double value);
  void step(int steps);

  Options options_;
  Part part_ = Part::field; // Touched last.
  bool fresh_ = false;      // This tap begins to edit.
};

} // namespace uwd
