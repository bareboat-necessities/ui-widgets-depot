#pragma once

#include "uwd/controls/control.hpp"

#include <cstddef>
#include <memory>
#include <optional>
#include <vector>

namespace uwd {

// One option that is on or off.
class Checkbox : public Control {
public:
  explicit Checkbox(Label text = {}, bool checked = false) : text_(std::move(text)), checked_(checked) {}

  bool checked() const { return checked_; }
  void set_checked(bool checked); // Does not call on_change.
  void set_text(Label text);
  std::function<void(bool)> on_change;

protected:
  void draw(Frame& frame) override;
  void activate() override;
  const Label& label() const { return text_; }

private:
  Label text_;
  bool checked_;
};

// The same with the look of a switch, for settings that take effect at once.
class Switch : public Checkbox {
public:
  using Checkbox::Checkbox;

protected:
  void draw(Frame& frame) override;
};

// All options at once, to choose one of them or any number.
class ChoiceList : public Control {
public:
  enum class Mode : std::uint8_t { one, any };
  explicit ChoiceList(std::vector<Label> options = {}, Mode mode = Mode::one);

  void set_options(std::vector<Label> options); // Selects none.
  void set_columns(int columns);
  std::size_t size() const { return options_.size(); }
  bool selected(std::size_t option) const { return option < chosen_.size() && chosen_[option]; }
  // The first selected option.
  std::optional<std::size_t> selection() const;
  // Does not call on_change. Selecting in Mode::one replaces the selection.
  void select(std::size_t option, bool selected = true);
  // The option that the user touched, and whether it is selected now.
  std::function<void(std::size_t, bool)> on_change;

  Point design_size() const override;

protected:
  void draw(Frame& frame) override;
  bool on_gesture(const Gesture& gesture) override;
  void activate() override;
  bool accepts(Point position) const override { return option_at(position) == current_; }

private:
  int rows() const;
  Rect cell(std::size_t option) const;
  std::optional<std::size_t> option_at(Point position) const;

  std::vector<Label> options_;
  std::vector<bool> chosen_;
  Mode mode_;
  int columns_ = 1;
  std::optional<std::size_t> current_; // Pressed last, or reached with the arrow keys.
};

// Shows the selected option and opens a Menu with all of them.
class Dropdown : public Control {
public:
  explicit Dropdown(std::vector<Label> options = {}, std::optional<std::size_t> selection = std::nullopt);
  ~Dropdown() override;

  void set_options(std::vector<Label> options); // Selects none.
  void set_placeholder(Label text);             // Shown while none is selected.
  std::optional<std::size_t> selection() const { return selection_; }
  void select(std::optional<std::size_t> option); // Does not call on_change.
  std::function<void(std::size_t)> on_change;

protected:
  void draw(Frame& frame) override;
  bool on_gesture(const Gesture& gesture) override;
  void activate() override;

private:
  void choose(std::size_t option);
  void close_menu();
  std::vector<Label> options_;
  Label placeholder_;
  std::optional<std::size_t> selection_;
  std::shared_ptr<Dropdown*> self_ = std::make_shared<Dropdown*>(this); // Null for an open menu once this is gone.
};

} // namespace uwd
