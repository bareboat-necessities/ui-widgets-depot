#pragma once

#include "uwd/controls/control.hpp"

#include <cstddef>
#include <optional>
#include <vector>

namespace uwd {

struct MenuItem {
  Label text;
  std::function<void()> action = {};   // Called after the menu has closed.
  std::vector<MenuItem> submenu = {};  // Replaces the menu's contents when it is not empty.
  bool enabled = true;
  bool checked = false;
};

// A list of actions that opens over everything else and closes after one, or
// with a tap beside it. Add it to the Ui itself:
//
//   auto& menu = ui.add<Menu>(std::vector<MenuItem>{{"Anchor watch", start}, {"Night colors", dim}});
//   button.on_tap = [&] { menu.open(button); };
class Menu : public Control {
public:
  explicit Menu(std::vector<MenuItem> items = {});

  void set_items(std::vector<MenuItem> items);
  const std::vector<MenuItem>& items() const { return items_; }

  void open(const Widget& anchor); // Below or above it.
  void open(Point position);       // For a long press, say.
  void close();
  bool is_open() const { return visible(); }
  std::function<void()> on_close;

  static constexpr float row_height = touch_height;

protected:
  void draw(Frame& frame) override;
  bool on_gesture(const Gesture& gesture) override;
  void activate() override;
  bool accepts(Point position) const override { return row_at(position) == current_; }

private:
  friend class Dropdown;
  void open_at(Rect anchor);
  const MenuItem* parent_item() const; // Of the submenu on display.
  const std::vector<MenuItem>& shown() const;
  std::size_t row_count() const { return shown().size() + (path_.empty() ? 0 : 1); }
  std::optional<std::size_t> row_at(Point position) const;
  void enter(std::vector<std::size_t> path);
  void place_panel(const Frame& frame);
  void scroll_to_row(std::size_t row);
  float range() const;

  std::vector<MenuItem> items_;
  std::vector<std::size_t> path_; // To the submenu on display. It has a first row that leads back.
  std::optional<std::size_t> current_;
  Rect anchor_, panel_;
  float scroll_ = 0;
  bool reveal_ = false;    // Show the current row with the next frame.
  bool transient_ = false; // Removes itself when it closes.
  const Widget* opener_ = nullptr; // Had the keyboard before. It may be gone, so only compare it.
  const Widget* owner_ = nullptr;  // The Dropdown. Only compare it, too.
};

} // namespace uwd
