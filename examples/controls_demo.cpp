// Copyright (c) 2026 Mikhail Grushinskiy

#include "controls_demo.hpp"

#include <string>
#include <string_view>

using namespace uwd;

namespace {

constexpr Theme (*themes[])() = {Theme::dusk, Theme::day, Theme::night};

// As the user counts them. In UTF-8 one may take several bytes.
std::size_t characters(std::string_view text) {
  std::size_t count = 0;
  for (; !text.empty(); ++count) next_character(text);
  return count;
}

} // namespace

Tabs& ControlsDemo::build(Container& parent) {
  auto& tabs = parent.add<Tabs>();
  build_boat(tabs.add_tab<Form>("Boat"));
  build_display(tabs.add_tab<ScrollView>("Display"));
  build_actions(tabs.add_tab<ScrollView>("Actions"));
  return tabs;
}

void ControlsDemo::build_boat(Form& form) {
  auto& name = form.add_field<TextInput>("Name");
  name.set_placeholder("As on the transom");
  name.set_max_length(40);
  auto& pin = form.add_field<TextInput>("PIN", "", InputKind::password);
  auto& type = form.add_field<Dropdown>("Type", std::vector<Label>{"Sloop", "Ketch", "Catamaran", "Trawler", "Motor yacht"}, 0);
  auto& draft = form.add_field<NumberInput>("Draft", NumberInput::Options{.value = 1.8, .low = 0.2, .high = 12, .step = 0.1, .decimals = 1, .unit = "m"});
  auto& crew = form.add_field<NumberInput>("Crew", NumberInput::Options{.value = 4, .low = 1, .high = 40});
  auto& lights = form.add_field<ChoiceList>("Safety gear", std::vector<Label>{"Life raft", "EPIRB", "AIS beacon", "Jacklines"}, ChoiceList::Mode::any);
  lights.set_columns(2);
  lights.select(1);
  form.set_validator(name, [&name] { return Label(name.text().empty() ? "Enter a name" : ""); });
  form.set_validator(pin, [&pin] { return Label(characters(pin.text()) < 4 ? "Use at least 4 characters" : ""); });

  auto& buttons = form.add<Row>();
  buttons.set_padding(0);
  auto& saved = form.add<Caption>();
  saved.set_ink(&Theme::green);
  buttons.add<Button>("Clear").on_tap = [&] {
    name.set_text("");
    pin.set_text("");
    form.set_error(name, {});
    form.set_error(pin, {});
    saved.set_text({});
  };
  buttons.add<Button>("Save", Button::Style::primary).on_tap = [&] {
    saved.set_text({});
    form.submit();
  };
  form.on_submit = [&] {
    saved.set_text(std::string(name.text()) + " saved, type " + std::to_string(type.selection().value_or(0) + 1) + ", draft " +
                   std::string(number(draft.value(), 1).view()) + " m, crew " + std::string(number(crew.value()).view()));
  };
}

void ControlsDemo::build_display(Column& column) {
  auto& appearance = column.add<Panel>("Appearance");
  auto& colors = appearance.add<ChoiceList>(std::vector<Label>{"Dusk", "Day", "Night"});
  colors.set_columns(3);
  colors_ = &colors;
  show_theme();
  auto& large = appearance.add<Switch>("Larger text", ui_.theme().font_scale > 1);
  const auto apply = [&ui = ui_, &colors, &large] {
    auto theme = themes[colors.selection().value_or(0)]();
    theme.font_scale = large.checked() ? 1.2f : 1.0f;
    ui.set_theme(theme);
  };
  colors.on_change = [apply](std::size_t, bool) { apply(); };
  large.on_change = [apply](bool) { apply(); };

  auto& texts = column.add<Panel>("Language of the instruments");
  std::vector<Label> languages;
  for (std::size_t i = 0; i < language_count; ++i) languages.emplace_back(language_code(static_cast<Language>(i)));
  texts.add<Dropdown>(std::move(languages), static_cast<std::size_t>(ui_.language())).on_change =
      [&ui = ui_](std::size_t language) { ui.set_language(static_cast<Language>(language)); };

  auto& alarms = column.add<Panel>("Alarms");
  auto& sound = alarms.add<Checkbox>("Sound", true);
  auto& volume = alarms.add<NumberInput>(NumberInput::Options{.value = 60, .step = 5, .unit = "%"});
  sound.on_change = [&volume](bool on) { volume.set_enabled(on); };
}

void ControlsDemo::show_theme() {
  const auto background = ui_.theme().background;
  colors_->select(background == Theme::day().background ? 1 : background == Theme::night().background ? 2 : 0);
}

void ControlsDemo::build_actions(Column& column) {
  status_ = &column.add<Caption>("Tap a button");
  status_->set_align(Align::center);
  const auto report = [this](const char* text) { return [this, text] { status_->set_text(text); }; };
  auto& menu = ui_.add<Menu>(std::vector<MenuItem>{
      {.text = "Mark position", .action = report("Position marked")},
      {.text = "Anchor watch", .submenu = {{.text = "30 m", .action = report("Watching 30 m")},
                                           {.text = "50 m", .action = report("Watching 50 m"), .checked = true},
                                           {.text = "100 m", .action = report("Watching 100 m")}}},
      {.text = "Start logging", .action = report("Logging")},
      {.text = "Upload the log", .enabled = false}});
  auto& opener = column.add<Button>("Menu");
  opener.on_tap = [&] { menu.open(opener); };
  auto& row = column.add<Row>();
  row.set_padding(0);
  row.add<Button>("Primary", Button::Style::primary).on_tap = report("Primary");
  row.add<Button>("Plain").on_tap = report("Plain");
  row.add<Button>("Flat", Button::Style::flat).on_tap = report("Flat");
  row.add<Button>("Disabled").set_enabled(false);
  auto& alarm = column.add<Button>("Hold to sound the alarm", Button::Style::danger);
  alarm.set_icon(Icon::alarm_general);
  alarm.on_tap = report("Hold it longer");
  alarm.on_long_press = report("Alarm!");
}
