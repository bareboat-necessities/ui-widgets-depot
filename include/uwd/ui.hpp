// Copyright (c) 2026 Mikhail Grushinskiy

#pragma once

#include "uwd/widget.hpp"

#include <array>
#include <functional>
#include <memory>
#include <optional>
#include <vector>

namespace uwd {

// Space at the edges of a screen.
struct Insets {
  float left = 0, top = 0, right = 0, bottom = 0;
  bool operator==(const Insets&) const = default;
};

// The root of a widget tree. It turns pointer input into gestures and records
// a draw list only when something changed. It owns no thread, timer or window:
//
//   if (ui.update(ReadingClock::now())) upload and draw ui.draw_list();
//   wait for input until ui.next_wakeup();
//
// A child that has no bounds of its own fills the viewport, apart from the
// insets and an on-screen Keyboard.
class Ui final : public Container {
public:
  Ui() { set_touch_enabled(false); }

  // Logical size, and framebuffer pixels per logical unit.
  void set_viewport(float width, float height, float pixel_ratio = 1);
  // The parts behind a phone's notch, rounded corners and system bars.
  void set_insets(Insets insets);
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
  // Goes to the widget with the focus, or else the one touched last. Tab moves the focus.
  bool key(Key key, bool shift = false);
  // Typed or pasted text. Returns whether a text field used it.
  bool text(std::string_view text);

  // The keyboard goes to this widget, or to none for null. A tap does the same.
  void focus(Widget* widget);
  Widget* focused() const { return focus_; }
  // Whether the keyboard moved the focus last, so that widgets should show who has it.
  bool focus_visible() const { return focus_visible_; }
  // The text field with the focus. Adapters show the system's keyboard for it.
  std::optional<TextRequest> text_request() const override { return listens() ? focus_->text_request() : std::nullopt; }
  // Called when another text field gets the focus, when it is tapped again and when none has it any more.
  std::function<void()> on_text_focus;
  // The same for an adapter such as Sdl2Input, which owns the function. The last one to set it is in charge.
  std::weak_ptr<const std::function<void()>> text_focus_adapter;

  static constexpr float drag_threshold = 10;
  static constexpr auto long_press_delay = std::chrono::milliseconds(500);
  static constexpr auto hold_interval = std::chrono::milliseconds(80);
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
  // Offers it to one widget only. The widget is null afterwards if it was removed.
  bool send(Widget*& target, const Gesture& gesture);
  void cancel_press();
  void end_drag();
  bool docked(const Widget* widget) const;
  bool on_display(const Widget* widget) const;
  // Whether the user can see the focus. The next frame takes it from a widget that has gone from the display.
  bool listens() const { return focus_ && (bounds().empty() || on_display(focus_)); }
  Widget* neighbour(bool backwards) const;
  void focus_changed(); // Shows it, and tells the keyboards.
  bool ignore(std::int64_t id);
  bool forget(std::int64_t id);

  DrawList list_;
  std::shared_ptr<const Theme> root_theme_ = std::make_shared<Theme>();
  float pixel_ratio_ = 1;
  Insets insets_;
  Language language_ = Language::en;
  bool background_ = true;

  std::array<std::optional<Contact>, 2> contacts_;
  std::array<std::optional<std::int64_t>, 8> ignored_; // Other pointers that belong to the widgets.
  Phase phase_ = Phase::idle;
  Widget* target_ = nullptr;
  Widget* owner_ = nullptr; // Accepted the drag or pinch.
  Widget* touched_ = nullptr; // Last.
  Widget* focus_ = nullptr;
  Widget* holder_ = nullptr; // Used the long press, and repeats while the finger stays down.
  bool pressing_ = false;    // The target has neither a release nor a cancel yet.
  bool focus_visible_ = false;
  bool typing_ = false; // A text field had the focus when it last changed.
  Widget* hovered_ = nullptr;
  Widget* tapped_on_ = nullptr; // The first half of a double tap.
  std::vector<Widget*> dispatching_; // Null once a callback has removed the widget.
  TimePoint pressed_at_{}, held_at_{}, moved_at_{}, tapped_at_ = TimePoint::min();
  Point tapped_{}, velocity_{};
  float spread_ = 0;
};

} // namespace uwd
