// Copyright (c) 2026 Mikhail Grushinskiy

#include "uwd/layout/stack.hpp"

#include <algorithm>
#include <cmath>

namespace uwd {
namespace {

float positive(float value) { return std::isfinite(value) ? std::max(0.0f, value) : 0.0f; }

} // namespace

void Stack::set_gap(float gap) {
  gap_ = positive(gap);
  arrange();
  relayout();
  invalidate(); // Children that lost their space do not ask for it themselves.
}

void Stack::set_padding(float padding) {
  padding_ = positive(padding);
  arrange();
  relayout();
  invalidate();
}

Stack::Item Stack::item(const Widget& child) const {
  const auto at = std::ranges::find(items_, &child, &Item::child);
  return at != items_.end() ? *at : Item{&child, -1, axis_ == Axis::row ? 1.0f : -1.0f};
}

void Stack::set_item(Item next) {
  std::erase_if(items_, [&](const Item& other) { return other.child == next.child; });
  items_.push_back(next);
  arrange();
  relayout();
  invalidate();
}

void Stack::set_size(const Widget& child, float length) { set_item({&child, positive(length), -1}); }
void Stack::set_grow(const Widget& child, float weight) { set_item({&child, -1, positive(weight)}); }

void Stack::detached(Widget& widget) {
  std::erase_if(items_, [&](const Item& other) { return other.child == &widget; });
  Container::detached(widget);
}

template<class Visit>
void Stack::visit_lengths(Point size, Visit visit) const {
  const bool row = axis_ == Axis::row;
  const float across = std::max(0.0f, (row ? size.y : size.x) - 2 * padding_);
  const auto natural = [&](const Widget& child) { return row ? child.design_size().x : child.design_height(across); };
  float left = (row ? size.x : size.y) - 2 * padding_, weights = 0;
  int count = 0;
  for (const auto& child : children()) {
    if (!child->visible()) continue;
    const auto chosen = item(*child);
    if (chosen.grow > 0) weights += chosen.grow;
    else left -= chosen.size >= 0 ? chosen.size : natural(*child);
    if (count++ > 0) left -= gap_;
  }
  for (const auto& child : children()) {
    if (!child->visible()) continue;
    const auto chosen = item(*child);
    visit(*child, chosen.grow > 0 ? std::max(0.0f, left) * chosen.grow / weights
                  : chosen.size >= 0 ? chosen.size : natural(*child));
  }
}

Point Stack::design_size() const {
  float along = 0, across = 0;
  for (const auto& child : children()) {
    if (!child->visible()) continue;
    const auto size = child->design_size();
    const auto chosen = item(*child);
    along += (along > 0 ? gap_ : 0) + (chosen.size >= 0 ? chosen.size : axis_ == Axis::row ? size.x : size.y);
    across = std::max(across, axis_ == Axis::row ? size.y : size.x);
  }
  along += 2 * padding_, across += 2 * padding_;
  return axis_ == Axis::row ? Point{along, across + header_height()} : Point{across, design_height(across)};
}

float Stack::design_height(float width) const {
  float height = 0;
  if (axis_ == Axis::row) {
    visit_lengths({width, 0}, [&](const Widget& child, float length) { height = std::max(height, child.design_height(length)); });
  } else {
    int count = 0;
    for (const auto& child : children()) {
      if (!child->visible()) continue;
      const auto chosen = item(*child);
      height += (count++ > 0 ? gap_ : 0) + (chosen.size >= 0 ? chosen.size : child->design_height(std::max(0.0f, width - 2 * padding_)));
    }
  }
  return height + 2 * padding_ + header_height();
}

void Stack::arrange_in(Rect area) {
  if (bounds().empty()) return;
  const float header = std::min(header_height(), area.height);
  area.y += header, area.height -= header;
  Point at{area.x + padding_, area.y + padding_};
  const float width = std::max(0.0f, area.width - 2 * padding_), height = std::max(0.0f, area.height - 2 * padding_);
  visit_lengths({area.width, area.height}, [&](Widget& child, float length) {
    if (axis_ == Axis::row) {
      place(child, {at.x, at.y, length, height});
      at.x += length + gap_;
    } else {
      place(child, {at.x, at.y, width, length});
      at.y += length + gap_;
    }
  });
}

void Panel::set_title(Label title) {
  title_ = std::move(title);
  arrange();
  relayout();
  invalidate();
}

void Panel::draw(Frame& frame) {
  const auto& theme = frame.theme;
  frame.paint.box(bounds(), theme.panel_radius, theme.panel, theme.border, 1);
  if (!title_.empty())
    frame.paint.text(title_.in(frame.language()), {bounds().x + 16, bounds().y + header_height() / 2 + 4}, 16, theme.muted,
                     Align::left, true, std::max(1.0f, bounds().width - 32));
  Column::draw(frame);
}

} // namespace uwd
