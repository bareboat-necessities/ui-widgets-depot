// Copyright (c) 2026 Mikhail Grushinskiy

#include "uwd/controls/tabs.hpp"

#include "controls/style.hpp"

#include <algorithm>
#include <cmath>
#include <optional>

namespace uwd {

// It scrolls sideways when the titles would become too narrow to touch.
class Tabs::Bar : public Control {
public:
  Bar(Pages& pages, Side side) : pages_(pages), side_(side) {}

  void add_title(Label title) {
    titles_.push_back(std::move(title));
    show_current();
  }

  void show_current() {
    const float left = static_cast<float>(pages_.page()) * width();
    scroll_ = std::min(std::max(scroll_, left + width() - bounds().width), left);
    scroll_by(0);
  }

protected:
  bool accepts(Point position) const override { return title_at(position) == pressed_title_; }

  void activate() override {
    if (pressed_title_) pages_.set_page(*pressed_title_);
  }

  bool on_gesture(const Gesture& gesture) override {
    using Kind = Gesture::Kind;
    switch (gesture.kind) {
      case Kind::press: pressed_title_ = title_at(gesture.position); break;
      case Kind::drag_begin:
        if (std::abs(gesture.delta.x) <= std::abs(gesture.delta.y) || range() <= 0) return false;
        Control::on_gesture({.kind = Kind::cancel});
        [[fallthrough]];
      case Kind::drag: scroll_by(-gesture.delta.x); return true;
      case Kind::drag_end: return true;
      case Kind::wheel:
        if (range() <= 0) return false;
        scroll_by(-(gesture.delta.x + gesture.delta.y) * 48);
        return true;
      case Kind::key: {
        const auto page = pages_.page();
        if (gesture.key == Key::left) return page > 0 && (pages_.set_page(page - 1), true);
        if (gesture.key == Key::right) return page + 1 < titles_.size() && (pages_.set_page(page + 1), true);
        return false;
      }
      default: break;
    }
    return Control::on_gesture(gesture);
  }

  void draw(Frame& frame) override {
    const auto& theme = frame.theme;
    auto& paint = frame.paint;
    const auto area = bounds();
    const bool top = side_ == Side::top;
    paint.box(area, 0, theme.panel);
    const float edge = top ? area.bottom() - 1 : area.y;
    paint.box({area.x, edge, area.width, 1}, 0, theme.border);
    const Painter::Clip clip(paint, area);
    show_after_resize();
    for (std::size_t i = 0; i < titles_.size(); ++i) {
      const auto cell = title_area(i);
      const bool current = i == pages_.page();
      if (pressed() && pressed_title_ == i) paint.box(cell.inset(4), detail::corner, detail::touched(theme, theme.face, true, false));
      const auto text = titles_[i].in(frame.language());
      if (current) frame.readout(text);
      paint.text(text, {cell.x + cell.width / 2, cell.y + cell.height / 2}, 16, current ? theme.text : theme.muted, Align::center, current,
                 std::max(1.0f, cell.width - 16));
      if (!current) continue;
      paint.box({cell.x + 8, top ? cell.bottom() - 4 : cell.y, std::max(0.0f, cell.width - 16), 4}, 2, theme.blue);
      draw_focus(frame, cell.inset(4), detail::corner);
    }
  }

private:
  float width() const {
    return std::max(88.0f, titles_.empty() ? 0.0f : bounds().width / static_cast<float>(titles_.size()));
  }
  float range() const { return std::max(0.0f, width() * static_cast<float>(titles_.size()) - bounds().width - 0.5f); }
  Rect title_area(std::size_t title) const {
    return {bounds().x + width() * static_cast<float>(title) - scroll_, bounds().y, width(), bounds().height};
  }
  std::optional<std::size_t> title_at(Point position) const {
    for (std::size_t i = 0; i < titles_.size(); ++i)
      if (title_area(i).contains(position)) return i;
    return std::nullopt;
  }
  void scroll_by(float distance) {
    scroll_ = std::clamp(scroll_ + distance, 0.0f, range());
    invalidate();
  }
  void show_after_resize() {
    if (std::exchange(shown_width_, bounds().width) != bounds().width) show_current();
  }

  Pages& pages_;
  Side side_;
  std::vector<Label> titles_;
  std::optional<std::size_t> pressed_title_;
  float scroll_ = 0, shown_width_ = 0;
};

Tabs::Tabs(Side side) : side_(side) {
  pages_ = &add<Pages>();
  bar_ = &add<Bar>(*pages_, side); // In front of a page that slides.
  pages_->set_dots_visible(false);
  pages_->on_change = [this](std::size_t tab) {
    bar_->show_current();
    if (const auto callback = on_change) callback(tab);
  };
}

void Tabs::add_title(Label title) { bar_->add_title(std::move(title)); }

void Tabs::arrange() {
  if (!bar_ || !pages_) return; // Under construction.
  const auto area = bounds();
  const float bar = std::min(bar_height, area.height);
  const bool top = side_ == Side::top;
  place(*bar_, {area.x, top ? area.y : area.bottom() - bar, area.width, bar});
  place(*pages_, {area.x, top ? area.y + bar : area.y, area.width, area.height - bar});
}

} // namespace uwd
