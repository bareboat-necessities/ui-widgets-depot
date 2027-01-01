// Copyright (c) 2026 Mikhail Grushinskiy

#pragma once

#include "uwd/uwd.hpp"

// Tabs with a form, choices and buttons, as the settings of a boat might have them.
class ControlsDemo {
public:
  explicit ControlsDemo(uwd::Ui& ui) : ui_(ui) {}
  // Adds the page with the tabs to a container, and a menu to the Ui.
  uwd::Tabs& build(uwd::Container& parent);
  // Selects the Ui's theme after it changed elsewhere.
  void show_theme();

private:
  void build_boat(uwd::Form& form);
  void build_display(uwd::Column& column);
  void build_actions(uwd::Column& column);

  uwd::Ui& ui_;
  uwd::Caption* status_{};
  uwd::ChoiceList* colors_{};
};
