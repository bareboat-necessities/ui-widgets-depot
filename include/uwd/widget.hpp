// Copyright (c) 2026 Mikhail Grushinskiy

#pragma once

#include "uwd/measurement.hpp"
#include "uwd/painter.hpp"
#include "uwd/theme.hpp"

#include <functional>
#include <memory>
#include <optional>
#include <span>
#include <string_view>
#include <utility>
#include <vector>

namespace uwd {

class Container;
class Ui;
class Widget;

enum class Key : std::uint8_t {
  left, right, home, escape, plus, minus, // Charts and pages use these.
  up, down, end, tab, enter, space, backspace, erase, select_all
};

// Positions are logical units in the space of Widget::bounds().
struct Gesture {
  enum class Kind : std::uint8_t {
    press, tap, double_tap, long_press, // The finger is down for press and long_press.
    drag_begin, drag, drag_end,         // The widget that accepts drag_begin receives the others.
    pinch, wheel, hover, leave, key,
    // After a press the widget under the finger gets one of these, unless it accepts a drag itself:
    release, // The finger went up. A widget that uses this gets no tap.
    cancel,  // A drag, a pinch or a long press took the touch over.
    hold,    // Repeats after a long press while its user returns true and the finger stays down.
    focus, blur, // The keyboard now goes to this widget, or no longer does.
    text         // Typed or pasted, for the widget with the focus.
  };
  Kind kind;
  Point position{};
  Point start{};    // Where the finger went down.
  Point delta{};    // Movement since the previous event, or wheel steps.
  Point velocity{}; // Units per second, for drag_end.
  float scale = 1;  // Pinch factor since the previous event.
  Key key{};
  bool shift = false;      // Held together with the key.
  std::string_view text{}; // UTF-8, valid during the call.
};

enum class InputKind : std::uint8_t { text, number, password, host, ipv4, digits };

// What a text field tells the on-screen keyboard and the platform.
struct TextRequest {
  InputKind kind = InputKind::text;
  std::string_view selected{}; // For the clipboard.
};

// Everything a widget needs to draw one frame.
struct Frame {
  Painter& paint;
  const Theme& theme;
  TimePoint now;
  Widget& widget;

  // The reading's quality now. A fresh reading also schedules the frame on which it becomes stale.
  template<class T>
  DataQuality quality(const Reading<T>& reading) const;
  // Requests a frame at a later time.
  void wake_at(TimePoint time) const;
  // A plain-text summary of what is shown, for accessibility and tests.
  void readout(std::string_view text) const;

  // Texts in the language set with Ui::set_language().
  Language language() const { return paint.language(); }
  std::string_view tr(Message message) const { return translate(message, language()); }
  Text tr(Message message, std::initializer_list<std::string_view> values) const { return translate(message, language(), values); }
  std::string_view quality_text(DataQuality status) const { return uwd::quality_text(status, language()); }
  Text status_suffix(DataQuality status) const { return uwd::status_suffix(status, language()); }
  Text reading_text(const Reading<double>& reading, DataQuality status, int decimals, std::string_view unit) const {
    return uwd::reading_text(reading, status, decimals, unit, language());
  }
};

// Create, update and draw every widget of one tree on the same thread.
class Widget {
public:
  Widget() = default;
  virtual ~Widget();
  Widget(const Widget&) = delete;
  Widget& operator=(const Widget&) = delete;

  const Rect& bounds() const { return bounds_; }
  Container* parent() const { return parent_; }
  // The tree this widget is in, or null.
  Ui* ui() const;
  void set_bounds(Rect bounds);
  bool visible() const { return visible_; }
  void set_visible(bool visible);
  // A widget that ignores touches lets them reach whatever is behind it.
  void set_touch_enabled(bool enabled) { touch_enabled_ = enabled; }
  // Overrides the inherited theme for this widget and its children.
  void set_theme(std::shared_ptr<const Theme> theme);

  // Zero, the default, never marks readings stale.
  void set_stale_timeout(Duration timeout);
  // Limits data-driven redraws. The last update is always shown.
  void set_refresh_interval(Duration interval) { refresh_interval_ = std::max(Duration::zero(), interval); }
  void invalidate() { redraw_at_ = TimePoint::min(); }

  std::string_view readout() const { return readout_; }

  // Natural size, used for proportions by automatic layouts.
  virtual Point design_size() const { return {320, 250}; }
  // Natural height at a given width, for columns and forms.
  virtual float design_height(float /*width*/) const { return design_size().y; }

  // Whether a tap or the Tab key gives this widget the keyboard.
  virtual bool focusable() const { return false; }
  // Text fields return a request, whether they have the focus or not.
  virtual std::optional<TextRequest> text_request() const { return std::nullopt; }

  // These may remove the widget.
  std::function<void()> on_tap;
  std::function<void()> on_long_press;

protected:
  virtual void draw(Frame& frame) = 0;
  // Returns whether the gesture was used. Unused gestures go to the parent.
  // An override that removes its own widget must not touch it afterwards.
  virtual bool on_gesture(const Gesture& gesture);
  virtual void arrange() {}
  // Call this when the natural size changes. Every ancestor arranges its children again.
  void relayout();
  // The height this widget now takes at the bottom of the Ui, for on-screen
  // keyboards. Touching such a widget leaves the focus where it is.
  virtual float docked_height(Rect /*area*/) const { return 0; }
  virtual Widget* hit(Point position);
  // The next frame wanted by this widget or its children.
  virtual TimePoint next_redraw() const { return redraw_at_; }

  void data_changed() { redraw_at_ = std::min(redraw_at_, add_delay(last_drawn_, refresh_interval_)); }

  template<class T>
  bool replace_reading(Reading<T>& current, const Reading<T>& next) {
    const bool changed = current.value != next.value || current.quality != next.quality ||
        (stale_timeout_ > Duration::zero() && current.timestamp != next.timestamp);
    current = next;
    if (changed) data_changed();
    return changed;
  }

private:
  friend struct Frame;
  friend class Container;
  friend class Ui;
  friend class WidgetPointer;
  void render(Frame& parent);
  void move_to(Rect bounds);

  Container* parent_ = nullptr;
  std::shared_ptr<const Theme> theme_;
  Rect bounds_;
  TimePoint redraw_at_ = TimePoint::min();
  TimePoint last_drawn_ = TimePoint::min();
  Duration stale_timeout_{};
  Duration refresh_interval_{};
  Text readout_;
  std::shared_ptr<const bool> lifetime_; // Exists once a WidgetPointer needs it.
  bool visible_ = true;
  bool touch_enabled_ = true;
  bool placed_ = false;
};

// Becomes null when its widget is destroyed, for code that runs callbacks.
class WidgetPointer {
public:
  WidgetPointer(Widget* widget = nullptr) : widget_(widget) {
    if (!widget) return;
    if (!widget->lifetime_) widget->lifetime_ = std::make_shared<const bool>(true);
    lifetime_ = widget->lifetime_;
  }
  Widget* get() const { return lifetime_.expired() ? nullptr : widget_; }

private:
  Widget* widget_;
  std::weak_ptr<const bool> lifetime_;
};

template<class T>
DataQuality Frame::quality(const Reading<T>& reading) const {
  const auto status = reading.quality_at(now, widget.stale_timeout_);
  if (widget.stale_timeout_ > Duration::zero() && has_indicator(status))
    wake_at(add_delay(reading.timestamp, widget.stale_timeout_));
  return status;
}

// Owns its children and draws them in order. Children keep the bounds they are
// given. One that lies wholly outside its container costs nothing.
class Container : public Widget {
public:
  template<class T, class... Args>
  T& add(Args&&... args) {
    auto child = std::make_unique<T>(std::forward<Args>(args)...);
    auto& reference = *child;
    adopt(std::move(child));
    return reference;
  }
  void adopt(std::unique_ptr<Widget> child);
  // Returns ownership, or null when the widget is not a child.
  std::unique_ptr<Widget> remove(Widget& child);
  // Puts a child in front of the others.
  void raise(Widget& child);
  std::span<const std::unique_ptr<Widget>> children() const { return children_; }

protected:
  void draw(Frame& frame) override;
  Widget* hit(Point position) override;
  TimePoint next_redraw() const override;
  // Called on every ancestor after a widget leaves the tree.
  virtual void detached(Widget& widget);
  // Places a child without marking its position as chosen by the application.
  static void place(Widget& child, Rect bounds) { child.move_to(bounds); }
  static bool placed(const Widget& child) { return child.placed_; }
  // Whether the Tab key may go to a child.
  virtual bool reachable(const Widget& child) const { return shown(child); }
  // Scrolls an area inside this container into view.
  virtual void reveal(Rect /*area*/) {}

private:
  friend class Ui;
  bool shown(const Widget& child) const;
  std::vector<std::unique_ptr<Widget>> children_;
};

} // namespace uwd
