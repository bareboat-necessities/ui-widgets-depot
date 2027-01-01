// Copyright (c) 2026 Mikhail Grushinskiy

#pragma once

#include "uwd/widget.hpp"

#include <vector>

namespace uwd {

// Children one after another. Hidden ones take no space. The children of a
// column keep their natural height, and those of a row share its width.
class Stack : public Container {
public:
  enum class Axis : std::uint8_t { row, column };
  explicit Stack(Axis axis) : axis_(axis) {}

  void set_gap(float gap);         // Between children.
  void set_padding(float padding); // Around all of them.
  // A fixed length along the axis.
  void set_size(const Widget& child, float length);
  // A share of the space that the others leave.
  void set_grow(const Widget& child, float weight = 1);

  Point design_size() const override;
  float design_height(float width) const override;

protected:
  void arrange() override { arrange_in(bounds()); }
  void arrange_in(Rect area);
  void detached(Widget& widget) override;
  // Room above the children, for a title.
  virtual float header_height() const { return 0; }

private:
  struct Item {
    const Widget* child;
    float size, grow; // Negative when not chosen.
  };
  Item item(const Widget& child) const;
  void set_item(Item next);
  // Calls visit(child, length) for each visible child.
  template<class Visit>
  void visit_lengths(Point size, Visit visit) const;

  Axis axis_;
  float gap_ = 8, padding_ = 8;
  std::vector<Item> items_;
};

class Row : public Stack {
public:
  Row() : Stack(Axis::row) {}
};

class Column : public Stack {
public:
  Column() : Stack(Axis::column) {}
};

// A column on a panel of its own, with an optional title.
class Panel : public Column {
public:
  explicit Panel(Label title = {}) : title_(std::move(title)) {}
  void set_title(Label title);

protected:
  void draw(Frame& frame) override;
  float header_height() const override { return title_.empty() ? 0.0f : 36.0f; }

private:
  Label title_;
};

} // namespace uwd
