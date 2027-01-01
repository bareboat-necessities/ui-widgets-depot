// Copyright (c) 2026 Mikhail Grushinskiy

#include "uwd/controls/choices.hpp"

#include "controls/style.hpp"
#include "uwd/controls/menu.hpp"
#include "uwd/ui.hpp"

#include <algorithm>

namespace uwd {
namespace {

constexpr float box_size = 24;

struct Inks {
  Color text, accent, surface, border, mark;
};

Inks inks(const Theme& theme, bool enabled, bool pressed, bool hovered) {
  Inks result{theme.text, theme.blue, detail::touched(theme, theme.face, pressed, hovered), theme.tick, detail::on_color(theme)};
  if (!enabled)
    for (auto* color : {&result.text, &result.accent, &result.border, &result.mark}) *color = color->with_opacity(detail::disabled_opacity);
  return result;
}

void draw_box(Painter& paint, Point middle, const Inks& ink, bool checked, bool round) {
  const float half = box_size / 2, radius = round ? half : 5.0f;
  paint.box({middle.x - half, middle.y - half, box_size, box_size}, radius, checked ? ink.accent : ink.surface,
            checked ? ink.accent : ink.border, 2);
  if (!checked) return;
  if (round) paint.disc(middle, 5, ink.mark);
  else detail::check_mark(paint, middle, 18, ink.mark);
}

void draw_label(Frame& frame, std::string_view text, float x, Rect area, Color color) {
  frame.paint.text(text, {x, area.y + area.height / 2}, detail::text_size, color, Align::left, false,
                   std::max(1.0f, area.right() - x));
}

} // namespace

// Checkbox and switch

void Checkbox::set_checked(bool checked) {
  if (checked == checked_) return;
  checked_ = checked;
  invalidate();
}

void Checkbox::set_text(Label text) {
  text_ = std::move(text);
  invalidate();
}

void Checkbox::activate() {
  set_checked(!checked_);
  if (const auto callback = on_change) callback(checked_);
}

void Checkbox::draw(Frame& frame) {
  const auto text = text_.in(frame.language());
  const auto ink = inks(frame.theme, enabled(), pressed(), hovered());
  frame.readout(Text(checked_ ? "✓ " : "").add(text));
  const auto area = bounds();
  draw_box(frame.paint, {area.x + 4 + box_size / 2, area.y + area.height / 2}, ink, checked_, false);
  draw_label(frame, text, area.x + box_size + 16, area, ink.text);
  draw_focus(frame, area, detail::corner);
}

void Switch::draw(Frame& frame) {
  constexpr float width = 48, height = 28;
  const auto text = label().in(frame.language());
  const auto ink = inks(frame.theme, enabled(), pressed(), hovered());
  frame.readout(Text(checked() ? "✓ " : "").add(text));
  const auto area = bounds();
  const Rect track{area.x + 4, area.y + (area.height - height) / 2, width, height};
  frame.paint.box(track, height / 2, checked() ? ink.accent : ink.surface, checked() ? ink.accent : ink.border, 2);
  frame.paint.disc({checked() ? track.right() - height / 2 : track.x + height / 2, track.y + height / 2}, height / 2 - 5,
                   checked() ? ink.mark : ink.border);
  draw_label(frame, text, track.right() + 12, area, ink.text);
  draw_focus(frame, area, detail::corner);
}

// List

ChoiceList::ChoiceList(std::vector<Label> options, Mode mode)
    : options_(std::move(options)), chosen_(options_.size()), mode_(mode) {}

void ChoiceList::set_options(std::vector<Label> options) {
  options_ = std::move(options);
  chosen_.assign(options_.size(), false);
  current_.reset();
  if (has_focus() && !pressed() && !options_.empty()) current_ = 0; // For the keyboard.
  invalidate();
  relayout();
}

void ChoiceList::set_columns(int columns) {
  columns_ = std::max(1, columns);
  invalidate();
  relayout();
}

int ChoiceList::rows() const { return (static_cast<int>(options_.size()) + columns_ - 1) / columns_; }

Point ChoiceList::design_size() const {
  return {160.0f * static_cast<float>(columns_), touch_height * static_cast<float>(std::max(1, rows()))};
}

std::optional<std::size_t> ChoiceList::selection() const {
  const auto at = std::ranges::find(chosen_, true);
  return at == chosen_.end() ? std::nullopt : std::optional(static_cast<std::size_t>(at - chosen_.begin()));
}

void ChoiceList::select(std::size_t option, bool selected) {
  if (option >= chosen_.size()) return;
  if (selected && mode_ == Mode::one) chosen_.assign(chosen_.size(), false);
  chosen_[option] = selected;
  invalidate();
}

Rect ChoiceList::cell(std::size_t option) const {
  const auto column = static_cast<int>(option) % columns_, row = static_cast<int>(option) / columns_;
  const float width = bounds().width / static_cast<float>(columns_), height = bounds().height / static_cast<float>(std::max(1, rows()));
  return {bounds().x + width * static_cast<float>(column), bounds().y + height * static_cast<float>(row), width, height};
}

std::optional<std::size_t> ChoiceList::option_at(Point position) const {
  for (std::size_t i = 0; i < options_.size(); ++i)
    if (cell(i).contains(position)) return i;
  return std::nullopt;
}

bool ChoiceList::on_gesture(const Gesture& gesture) {
  if (gesture.kind == Gesture::Kind::press) current_ = option_at(gesture.position);
  if (gesture.kind == Gesture::Kind::focus && !current_ && !options_.empty()) current_ = selection().value_or(0);
  if (gesture.kind == Gesture::Kind::key && enabled() && !options_.empty()) {
    const auto step = static_cast<std::size_t>(columns_), at = current_.value_or(0);
    auto next = at;
    if (gesture.key == Key::up) next = at >= step ? at - step : at;
    if (gesture.key == Key::down) next = at + step < options_.size() ? at + step : at;
    if (gesture.key == Key::left && columns_ > 1) next = at > 0 ? at - 1 : at;
    if (gesture.key == Key::right && columns_ > 1) next = std::min(at + 1, options_.size() - 1);
    if (next != at) {
      current_ = next;
      invalidate();
      return true;
    }
  }
  return Control::on_gesture(gesture);
}

void ChoiceList::activate() {
  if (!current_ || *current_ >= options_.size()) return;
  const auto option = *current_;
  if (mode_ == Mode::one && chosen_[option]) return;
  select(option, !chosen_[option]);
  if (const auto callback = on_change) callback(option, chosen_[option]);
}

void ChoiceList::draw(Frame& frame) {
  Text readout;
  for (std::size_t i = 0; i < options_.size(); ++i) {
    const auto area = cell(i);
    const bool here = current_ == i;
    const auto ink = inks(frame.theme, enabled(), here && pressed(), hovered());
    const auto text = options_[i].in(frame.language());
    if (chosen_[i]) readout.add(readout.empty() ? "" : ", ").add(text);
    draw_box(frame.paint, {area.x + 4 + box_size / 2, area.y + area.height / 2}, ink, chosen_[i], mode_ == Mode::one);
    draw_label(frame, text, area.x + box_size + 16, area, ink.text);
    if (here) draw_focus(frame, area, detail::corner);
  }
  frame.readout(readout);
}

// Dropdown

Dropdown::Dropdown(std::vector<Label> options, std::optional<std::size_t> selection) : options_(std::move(options)) { select(selection); }

void Dropdown::set_options(std::vector<Label> options) {
  options_ = std::move(options);
  ++version_;
  selection_.reset();
  invalidate();
  close_menus();
}

// The menu shows the options as they were when it opened.
void Dropdown::close_menus() {
  const auto* root = ui();
  if (!root) return;
  std::vector<WidgetPointer> menus;
  for (const auto& child : root->children())
    if (const auto* menu = dynamic_cast<const Menu*>(child.get()); menu && menu->owner_.get() == this) menus.emplace_back(child.get());
  for (const auto& menu : menus)
    if (menu.get()) static_cast<Menu*>(menu.get())->close();
}

void Dropdown::set_placeholder(Label text) {
  placeholder_ = std::move(text);
  invalidate();
}

void Dropdown::select(std::optional<std::size_t> option) {
  if (option && *option >= options_.size()) option.reset();
  selection_ = option;
  invalidate();
}

void Dropdown::choose(std::size_t option) {
  if (option >= options_.size() || option == selection_) return;
  select(option);
  if (const auto callback = on_change) callback(option);
}

bool Dropdown::on_gesture(const Gesture& gesture) {
  if (gesture.kind == Gesture::Kind::key && enabled() && !options_.empty()) {
    if (gesture.key == Key::down) return choose(selection_ ? *selection_ + 1 : 0), true;
    if (gesture.key == Key::up) return choose(selection_.value_or(1) > 0 ? selection_.value_or(1) - 1 : 0), true;
  }
  return Control::on_gesture(gesture);
}

void Dropdown::activate() {
  auto* root = ui();
  if (!root || options_.empty()) return;
  std::vector<MenuItem> items;
  for (std::size_t i = 0; i < options_.size(); ++i)
    items.push_back({.text = options_[i],
                     .action = [this, self = WidgetPointer(this), version = version_, i] {
                       if (self.get() && enabled() && version == version_) choose(i);
                     },
                     .checked = selection_ == i});
  auto& menu = root->add<Menu>(std::move(items));
  menu.transient_ = true;
  menu.owner_ = this;
  menu.open(*this);
}

void Dropdown::draw(Frame& frame) {
  const auto& theme = frame.theme;
  const auto text = (selection_ ? options_[*selection_] : placeholder_).in(frame.language());
  frame.readout(text);
  const float opacity = enabled() ? 1 : detail::disabled_opacity;
  const auto area = bounds();
  frame.paint.box(area, detail::corner, detail::touched(theme, theme.face, pressed(), hovered()), theme.border, 1);
  frame.paint.text(text, {area.x + detail::side_padding, area.y + area.height / 2}, detail::text_size,
                   (selection_ ? theme.text : theme.muted).with_opacity(opacity), Align::left, false,
                   std::max(1.0f, area.width - 2 * detail::side_padding - 24));
  detail::chevron(frame.paint, {area.right() - 22, area.y + area.height / 2}, 11, 180, theme.tick.with_opacity(opacity));
  draw_focus(frame, area, detail::corner);
}

} // namespace uwd
