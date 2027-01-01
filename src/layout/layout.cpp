// Copyright (c) 2026 Mikhail Grushinskiy

#include "uwd/layout.hpp"

#include <algorithm>
#include <cmath>
#include <limits>

namespace uwd {

void Grid::set_columns(int columns) {
  columns_ = std::max(0, columns);
  arrange();
  invalidate();
}

void Grid::set_gap(float gap) {
  gap_ = std::isfinite(gap) ? std::max(0.0f, gap) : 0;
  arrange();
  invalidate();
}

void Grid::set_padding(float padding) {
  padding_ = std::isfinite(padding) ? std::max(0.0f, padding) : 0;
  arrange();
  invalidate();
}

void Grid::set_span(const Widget& child, int span) {
  std::erase_if(spans_, [&](const auto& entry) { return entry.first == &child; });
  if (span > 1) spans_.emplace_back(&child, span);
  arrange();
  invalidate();
}

void Grid::detached(Widget& widget) {
  std::erase_if(spans_, [&](const auto& entry) { return entry.first == &widget; });
  Container::detached(widget);
}

int Grid::span_of(const Widget& child, int columns) const {
  const auto entry = std::ranges::find(spans_, &child, &std::pair<const Widget*, int>::first);
  return entry != spans_.end() ? std::min(entry->second, columns) : 1;
}

Grid::Row Grid::row_from(std::size_t first, int columns) const {
  Row row{first, 0, 0};
  for (auto i = first; i < children().size(); ++i) {
    const int span = span_of(*children()[i], columns);
    if (row.count > 0 && row.span + span > columns) break;
    ++row.count;
    row.span += span;
  }
  return row;
}

int Grid::row_count(int columns) const {
  int count = 0;
  for (std::size_t first = 0; first < children().size(); ++count) first += row_from(first, columns).count;
  return count;
}

float Grid::score(int columns) const {
  const auto area = bounds().inset(padding_);
  const float height = share(area.height, row_count(columns));
  float smallest = std::numeric_limits<float>::max();
  for (std::size_t i = 0; i < children().size();) {
    const auto row = row_from(i, columns);
    const float unit = share(area.width, row.span);
    for (; i < row.first + row.count; ++i) {
      const auto span = static_cast<float>(span_of(*children()[i], columns));
      const auto size = children()[i]->design_size();
      smallest = std::min({smallest, height / size.y, (unit * span + gap_ * (span - 1)) / size.x});
    }
  }
  return smallest;
}

void Grid::arrange() {
  if (children().empty() || bounds().empty()) return;
  int columns = columns_;
  if (columns == 0) {
    int most = 0;
    for (const auto& child : children()) most += span_of(*child, 12);
    columns = 1;
    for (int candidate = 2; candidate <= std::min(most, 12); ++candidate)
      if (score(candidate) > score(columns)) columns = candidate;
  }
  const auto area = bounds().inset(padding_);
  const float height = share(area.height, row_count(columns));
  float y = area.y;
  for (std::size_t i = 0; i < children().size(); y += height + gap_) {
    const auto row = row_from(i, columns);
    const float unit = share(area.width, row.span);
    float x = area.x;
    for (; i < row.first + row.count; ++i) {
      const auto span = static_cast<float>(span_of(*children()[i], columns));
      const float width = unit * span + gap_ * (span - 1);
      place(*children()[i], {x, y, width, height});
      x += width + gap_;
    }
  }
}

void Pages::arrange() {
  if (page_ >= children().size()) page_ = children().empty() ? 0 : children().size() - 1;
  const float height = std::max(0.0f, bounds().height - strip_height());
  for (std::size_t i = 0; i < children().size(); ++i) {
    const float shift = static_cast<float>(i) - static_cast<float>(page_) + offset_;
    place(*children()[i], {bounds().x + shift * bounds().width, bounds().y, bounds().width, height});
  }
}

void Pages::slide(float offset) {
  offset_ = offset;
  arrange(); // Pages outside the bounds are neither drawn nor scheduled.
}

void Pages::set_page(std::size_t page, bool animated) {
  if (page >= children().size() || page == page_) return;
  const auto step = static_cast<float>(page) - static_cast<float>(page_);
  page_ = page;
  settling_ = animated;
  slid_at_ = {};
  // A jump over several pages slides by one.
  slide(animated ? std::clamp(offset_ + step, -0.999f, 0.999f) : 0);
  invalidate();
  if (const auto callback = on_change) callback(page);
}

void Pages::set_dots_visible(bool visible) {
  dots_ = visible;
  arrange();
  invalidate();
}

void Pages::draw(Frame& frame) {
  if (settling_) {
    // Ease out over about 150 ms, at whatever rate the application presents.
    const float seconds = slid_at_ == TimePoint{} ? 0.016f : std::chrono::duration<float>(frame.now - slid_at_).count();
    slid_at_ = frame.now;
    const float next = offset_ * std::exp(-std::clamp(seconds, 0.0f, 0.1f) * 22);
    settling_ = std::abs(next) * bounds().width > 0.5f;
    slide(settling_ ? next : 0);
    if (settling_) frame.wake_at(frame.now + std::chrono::milliseconds(16));
  }
  if (offset_ != 0) {
    const Painter::Clip clip(frame.paint, bounds());
    Container::draw(frame);
  } else {
    Container::draw(frame);
  }
  if (strip_height() == 0) return;
  const float middle = bounds().x + bounds().width / 2, y = bounds().bottom() - dots_height / 2;
  for (std::size_t i = 0; i < children().size(); ++i) {
    const float x = middle + (static_cast<float>(i) - static_cast<float>(children().size() - 1) / 2) * 24;
    const bool current = i == page_;
    frame.paint.box({x - (current ? 9.0f : 4.0f), y - 4, current ? 18.0f : 8.0f, 8}, 4,
                    current ? frame.theme.blue : frame.theme.border);
  }
}

bool Pages::on_gesture(const Gesture& gesture) {
  const auto last = children().empty() ? 0 : children().size() - 1;
  switch (gesture.kind) {
    case Gesture::Kind::drag_begin:
      if (std::abs(gesture.delta.x) <= std::abs(gesture.delta.y)) return false;
      settling_ = false;
      [[fallthrough]];
    case Gesture::Kind::drag: {
      float offset = offset_ + gesture.delta.x / std::max(1.0f, bounds().width);
      // Past the first or last page the content follows only a little.
      if ((page_ == 0 && offset > 0) || (page_ == last && offset < 0)) offset = std::clamp(offset, -0.06f, 0.06f);
      slide(std::clamp(offset, -0.999f, 0.999f));
      invalidate();
      return true;
    }
    case Gesture::Kind::drag_end: {
      const float travel = offset_ + gesture.velocity.x * 0.15f / std::max(1.0f, bounds().width);
      settling_ = true;
      slid_at_ = {};
      invalidate();
      if (travel < -0.3f && page_ < last) set_page(page_ + 1);
      else if (travel > 0.3f && page_ > 0) set_page(page_ - 1);
      return true;
    }
    case Gesture::Kind::tap: {
      if (gesture.position.y < bounds().bottom() - strip_height()) return Container::on_gesture(gesture);
      // Either side of the strip steps by a page, a larger target than the dots.
      if (gesture.position.x < bounds().x + bounds().width / 2) set_page(page_ > 0 ? page_ - 1 : 0);
      else set_page(std::min(page_ + 1, last));
      return true;
    }
    case Gesture::Kind::key:
      if (gesture.key == Key::left && page_ > 0) return set_page(page_ - 1), true;
      if (gesture.key == Key::right && page_ < last) return set_page(page_ + 1), true;
      return false;
    default: return Container::on_gesture(gesture);
  }
}

} // namespace uwd
