// Copyright (c) 2026 Mikhail Grushinskiy

#include "uwd/controls/form.hpp"

#include "controls/style.hpp"
#include "uwd/controls/text_input.hpp"
#include "uwd/ui.hpp"

#include <algorithm>
#include <vector>

namespace uwd {

class Form::Field : public Container {
public:
  Field(Label label, std::unique_ptr<Widget> widget) : label_(std::move(label)) {
    set_touch_enabled(false);
    adopt(std::move(widget));
  }

  // Null once the application has removed it.
  Widget* widget() const { return children().empty() ? nullptr : children().front().get(); }

  bool failed() const { return !error_.empty(); }
  void set_error(Label error) {
    const bool resized = error.empty() != error_.empty();
    error_ = std::move(error);
    invalidate();
    if (!resized) return;
    arrange();
    relayout();
  }

  Validator validator;

  Point design_size() const override { return {widget() ? widget()->design_size().x : 0, design_height(320)}; }
  float design_height(float width) const override {
    const float content = widget() ? widget()->design_height(field_width(width)) : 0;
    return (above(width) ? label_height : 0) + content + (error_.empty() ? 0 : error_height);
  }

protected:
  void arrange() override {
    set_visible(widget() && widget()->visible()); // The label goes with its field.
    if (!widget()) return;
    const auto area = bounds();
    const float width = field_width(area.width), top = above(area.width) ? label_height : 0;
    place(*widget(), {area.right() - width, area.y + top, width, std::max(0.0f, area.height - top - (error_.empty() ? 0 : error_height))});
  }

  void draw(Frame& frame) override {
    Container::draw(frame);
    if (!widget()) return;
    const auto& theme = frame.theme;
    const auto area = bounds(), field = widget()->bounds();
    const auto label = label_.in(frame.language());
    if (above(area.width))
      frame.paint.text(label, {area.x + 2, area.y + label_height / 2}, 15, theme.muted, Align::left, false, area.width);
    else // On the line of the field's first row.
      frame.paint.text(label, {area.x + 4, field.y + std::min(field.height, Control::touch_height) / 2}, detail::text_size, theme.text,
                       Align::left, false, std::max(1.0f, field.x - area.x - 16));
    const auto error = error_.in(frame.language());
    if (!error.empty())
      frame.paint.text(error, {field.x + 2, field.bottom() + error_height / 2}, 14, theme.red, Align::left, false, field.width);
    frame.readout(error.empty() ? label : Text(label).add(": ").add(error));
  }

private:
  static constexpr float label_height = 26, error_height = 24;
  bool above(float width) const { return !label_.empty() && width < wide; }
  float field_width(float width) const { return label_.empty() || above(width) ? width : width * 0.62f; }

  Label label_, error_;
};

void Form::adopt_field(Label label, std::unique_ptr<Widget> widget) { adopt(std::make_unique<Field>(std::move(label), std::move(widget))); }

Form::Field* Form::find(const Widget& field) const {
  for (const auto& child : children())
    if (auto* row = dynamic_cast<Field*>(child.get()); row && row->widget() == &field) return row;
  return nullptr;
}

void Form::set_validator(const Widget& field, Validator validator) {
  if (auto* row = find(field)) row->validator = std::move(validator);
}

void Form::set_error(const Widget& field, Label error) {
  if (auto* row = find(field)) row->set_error(std::move(error));
}

bool Form::validate() {
  // A validator may remove fields and even the form.
  const WidgetPointer self(this);
  std::vector<WidgetPointer> rows;
  for (const auto& child : children())
    if (dynamic_cast<Field*>(child.get())) rows.emplace_back(child.get());
  const auto shown = [this](const WidgetPointer& pointer) {
    auto* row = static_cast<Field*>(pointer.get());
    return row && row->parent() == this && row->visible() ? row : nullptr;
  };
  for (const auto& pointer : rows) {
    auto* row = shown(pointer);
    if (!row) continue;
    const auto validator = row->validator;
    auto error = validator ? validator() : Label();
    if (!self.get()) return false;
    row = shown(pointer);
    if (row) row->set_error(std::move(error));
  }
  for (const auto& pointer : rows) {
    const auto* row = shown(pointer);
    if (!row || !row->failed()) continue;
    auto* field = row->widget();
    reveal(field->bounds());
    if (auto* root = ui(); root && field->focusable()) root->focus(field);
    return false;
  }
  return true;
}

bool Form::submit() {
  const WidgetPointer self(this);
  if (auto* root = ui()) root->focus(nullptr);
  if (!self.get() || !validate()) return false; // The callbacks of the field being edited may remove the form.
  if (const auto callback = on_submit) callback();
  return true;
}

bool Form::on_gesture(const Gesture& gesture) {
  if (gesture.kind != Gesture::Kind::key || gesture.key != Key::enter) return ScrollView::on_gesture(gesture);
  auto* root = ui();
  if (!root) return false;
  bool passed = false;
  for (const auto& child : children()) {
    const auto* row = dynamic_cast<const Field*>(child.get());
    auto* input = row && row->visible() ? dynamic_cast<LineInput*>(row->widget()) : nullptr;
    if (!input) continue;
    if (passed && input->enabled()) return root->focus(input), true;
    passed |= input == root->focused();
  }
  if (passed) submit();
  return passed;
}

} // namespace uwd
