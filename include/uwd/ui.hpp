#pragma once

#include "uwd/widget.hpp"

#include <array>
#include <optional>
#include <vector>

namespace uwd {

// The root of a widget tree. It turns pointer input into gestures and records
// a draw list only when something changed. It owns no thread, timer or window:
//
//   if (ui.update(ReadingClock::now())) upload and draw ui.draw_list();
//   wait for input until ui.next_wakeup();
//
// A child that has no bounds of its own fills the viewport.
class Ui final : public Container {
public:
  Ui() { set_touch_enabled(false); }

  // Logical size, and framebuffer pixels per logical unit.
  void set_viewport(float width, float height, float pixel_ratio = 1);
  void set_theme(const Theme& theme);
  const Theme& theme() const { return *root_theme_; }
  // The language of the instruments' own texts, which may change at any time. English is the default.
  void set_language(Language language);
  Language language() const { return language_; }
  // Leave this off when the application draws its own scene behind the widgets.
  void set_background_visible(bool visible);

  // Records a new frame when one is due. The list stays valid until the next one.
  bool update(TimePoint now);
  const DrawList& draw_list() const { return list_; }
  // When to call update() again. TimePoint::max() means after the next input or data.
  TimePoint next_wakeup() const;

  // Pointer input returns whether the widgets used it. Otherwise it belongs to
  // the application. A finger stays with whichever side it first touched.
  bool covers(Point position) { return hit(position) != nullptr; }
  bool pointer_down(std::int64_t id, Point position, TimePoint time);
  bool pointer_move(std::int64_t id, Point position, TimePoint time);
  bool pointer_up(std::int64_t id, Point position, TimePoint time);
  void pointer_cancel(); // Forgets every pointer, such as when the window loses the focus.
  bool hover(Point position); // A mouse without a pressed button.
  void hover_end();
  bool wheel(Point position, Point steps);
  bool key(Key key); // Goes to the widget touched last.

  static constexpr float drag_threshold = 10;
  static constexpr auto long_press_delay = std::chrono::milliseconds(500);
  static constexpr auto double_tap_delay = std::chrono::milliseconds(300);

private:
  struct Contact {
    std::int64_t id;
    Point start, last;
  };
  enum class Phase : std::uint8_t { idle, pressed, dragging, pinching, finished };

  void arrange() override;
  void detached(Widget& widget) override;
  Contact* contact(std::int64_t id);
  // Offers a gesture to a widget and its ancestors, and returns whether one
  // used it. The user is null if it removed itself.
  bool dispatch(Widget* target, const Gesture& gesture, Widget** user = nullptr);
  void end_drag();
  bool ignore(std::int64_t id);
  bool forget(std::int64_t id);

  DrawList list_;
  std::shared_ptr<const Theme> root_theme_ = std::make_shared<Theme>();
  float pixel_ratio_ = 1;
  Language language_ = Language::en;
  bool background_ = true;

  std::array<std::optional<Contact>, 2> contacts_;
  std::array<std::optional<std::int64_t>, 8> ignored_; // Other pointers that belong to the widgets.
  Phase phase_ = Phase::idle;
  Widget* target_ = nullptr;
  Widget* owner_ = nullptr; // Accepted the drag or pinch.
  Widget* focus_ = nullptr;
  Widget* hovered_ = nullptr;
  Widget* tapped_on_ = nullptr; // The first half of a double tap.
  std::vector<Widget*> dispatching_; // Null once a callback has removed the widget.
  TimePoint pressed_at_{}, moved_at_{}, tapped_at_ = TimePoint::min();
  Point tapped_{}, velocity_{};
  float spread_ = 0;
};

} // namespace uwd
