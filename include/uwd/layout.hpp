// Copyright (c) 2026 Mikhail Grushinskiy

#pragma once

#include "uwd/widget.hpp"

#include <vector>

namespace uwd {

// Rows of equal height. The cells of a row share its whole width.
class Grid : public Container {
public:
  // Zero columns picks the count that shows the widgets largest, so one
  // dashboard suits portrait and landscape screens.
  explicit Grid(int columns = 0) : columns_(std::max(0, columns)) {}
  void set_columns(int columns);
  void set_gap(float gap);         // Between cells.
  void set_padding(float padding); // Around all of them.
  // How many columns a child covers. One by default.
  void set_span(const Widget& child, int span);

protected:
  void arrange() override;
  void detached(Widget& widget) override;

private:
  struct Row {
    std::size_t first, count;
    int span;
  };
  int span_of(const Widget& child, int columns) const;
  Row row_from(std::size_t first, int columns) const;
  int row_count(int columns) const;
  float score(int columns) const;
  float share(float length, int parts) const { return (length - gap_ * static_cast<float>(parts - 1)) / static_cast<float>(parts); }

  int columns_;
  float gap_ = 8, padding_ = 8;
  std::vector<std::pair<const Widget*, int>> spans_;
};

// One child at a time. Swipe sideways, tap the dots or press the arrow keys to change.
class Pages : public Container {
public:
  std::size_t page() const { return page_; }
  void set_page(std::size_t page, bool animated = true);
  // Without the dots only a swipe or the application changes the page.
  void set_dots_visible(bool visible);
  std::function<void(std::size_t)> on_change; // After the user or set_page() changes the page.
  static constexpr float dots_height = 32;

protected:
  void draw(Frame& frame) override;
  void arrange() override;
  bool on_gesture(const Gesture& gesture) override;

private:
  void slide(float offset);
  float strip_height() const { return dots_ && children().size() > 1 ? dots_height : 0; }
  bool dots_ = true;
  float offset_ = 0; // Horizontal shift of the current page, as a share of the width.
  bool settling_ = false;
  TimePoint slid_at_{};
  std::size_t page_ = 0;
};

} // namespace uwd
