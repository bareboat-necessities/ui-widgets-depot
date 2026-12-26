#pragma once

#include "uwd/controls/control.hpp"
#include "uwd/layout/scroll_view.hpp"

#include <memory>

namespace uwd {

// Labelled fields under each other, with labels beside the fields on a wide
// screen and above them on a phone. Other widgets, such as buttons, take the
// whole width. Fields are any widgets, and their values stay with them:
//
//   auto& form = ui.add<Form>();
//   auto& name = form.add_field<TextInput>("Name");
//   auto& draft = form.add_field<NumberInput>("Draft", NumberInput::Options{.value = 1.8, .decimals = 1, .unit = "m"});
//   form.set_validator(name, [&] { return Label(name.text().empty() ? "Enter a name" : ""); });
//   form.add<Button>("Save", Button::Style::primary).on_tap = [&] { form.submit(); };
//   form.on_submit = [&] { save(name.text(), draft.value()); };
class Form : public ScrollView {
public:
  // An error to show under the field, or an empty label when its value will do.
  using Validator = std::function<Label()>;

  template<class T, class... Args>
  T& add_field(Label label, Args&&... args) {
    auto field = std::make_unique<T>(std::forward<Args>(args)...);
    auto& reference = *field;
    adopt_field(std::move(label), std::move(field));
    return reference;
  }
  void set_validator(const Widget& field, Validator validator);
  // Shows an error under a field until the next validation, or removes it with an empty label.
  void set_error(const Widget& field, Label error);

  // Shows every error and moves the focus to the first. Returns whether there is none.
  bool validate();
  // Completes the field being edited and validates. Without errors it calls on_submit.
  // Enter goes from one text field to the next and submits after the last.
  bool submit();
  std::function<void()> on_submit;

  static constexpr float wide = 480; // Labels go beside the fields from this width.

protected:
  bool on_gesture(const Gesture& gesture) override;

private:
  class Field;
  void adopt_field(Label label, std::unique_ptr<Widget> widget);
  Field* find(const Widget& field) const;
  std::shared_ptr<const bool> alive_ = std::make_shared<const bool>(true); // Ends with the form.
};

} // namespace uwd
