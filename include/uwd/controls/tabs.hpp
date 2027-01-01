// Copyright (c) 2026 Mikhail Grushinskiy

#pragma once

#include "uwd/controls/control.hpp"
#include "uwd/layout.hpp"
#include "uwd/layout/stack.hpp"

#include <cstddef>
#include <vector>

namespace uwd {

// A bar of titles above or below panels, one of which is on display. Tap a
// title or swipe to change it.
//
//   auto& tabs = ui.add<Tabs>();
//   auto& form = tabs.add_tab<Form>("Boat");
class Tabs : public Container {
public:
  enum class Side : std::uint8_t { top, bottom }; // The bottom is in reach of a thumb.
  explicit Tabs(Side side = Side::top);

  // A panel of any type, made with the other arguments.
  template<class T = Column, class... Args>
  T& add_tab(Label title, Args&&... args) {
    auto& panel = pages_->add<T>(std::forward<Args>(args)...);
    add_title(std::move(title));
    return panel;
  }
  std::size_t tab() const { return pages_->page(); }
  void set_tab(std::size_t tab, bool animated = true) { pages_->set_page(tab, animated); }
  std::function<void(std::size_t)> on_change;

  static constexpr float bar_height = 52;

protected:
  void arrange() override;

private:
  using Container::add;
  using Container::adopt;
  using Container::remove;
  class Bar;
  void add_title(Label title);

  Side side_;
  Bar* bar_ = nullptr;
  Pages* pages_ = nullptr;
};

} // namespace uwd
