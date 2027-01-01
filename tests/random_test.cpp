// Copyright (c) 2026 Mikhail Grushinskiy

// Random input for random trees, whose callbacks add, move and destroy
// widgets. The sanitizers and assertions find what goes wrong.
//
//   uwd_random_test [first seed] [number of trees]

#include "test.hpp"
#include "uwd/software_renderer.hpp"
#include "uwd/uwd.hpp"

#include <algorithm>
#include <cstdint>
#include <cstdlib>
#include <memory>
#include <random>
#include <string>
#include <vector>

using namespace uwd;
using namespace std::chrono_literals;

namespace {

class World {
public:
  explicit World(unsigned seed);

  void step() {
    now_ += std::chrono::milliseconds(chance(8) ? below(900) : below(60));
    const auto finger = below(3);
    auto& at = fingers_[static_cast<std::size_t>(finger)];
    switch (below(16)) {
      case 0:
      case 1:
      case 2: ui_.pointer_down(finger, at = somewhere(), now_); break;
      case 3:
      case 4: ui_.pointer_up(finger, chance(3) ? somewhere() : at, now_); break;
      case 5:
      case 6:
        at = {at.x + static_cast<float>(below(61) - 30), at.y + static_cast<float>(below(61) - 30)};
        ui_.pointer_move(finger, at, now_);
        break;
      case 7: ui_.key(static_cast<Key>(below(static_cast<int>(Key::select_all) + 1)), chance(3)); break;
      case 8: ui_.text(text()); break;
      case 9: ui_.hover(somewhere()); break;
      case 10: ui_.wheel(somewhere(), {static_cast<float>(below(5) - 2), static_cast<float>(below(5) - 2)}); break;
      case 11:
        if (chance(20)) resize();
        if (chance(20)) ui_.pointer_cancel();
        if (chance(20)) ui_.set_language(static_cast<Language>(below(static_cast<int>(language_count))));
        if (chance(20)) ui_.focus(pick());
        break;
      case 12:
        if (chance(10)) change_tree();
        break;
      default: draw();
    }
  }

private:
  int below(int count) { return static_cast<int>(random_() % static_cast<unsigned>(count)); }
  bool chance(int one_in) { return below(one_in) == 0; }
  Point somewhere() {
    return {static_cast<float>(below(static_cast<int>(ui_.bounds().width) + 1)),
            static_cast<float>(below(static_cast<int>(ui_.bounds().height) + 1))};
  }
  std::string text() {
    static const std::string samples[]{"a", "7", "-", ".", "", " ", "é日", "سلا", "م", "🙂", "\xff\xfe", "\xe6\x97", "\n", "a longer text for a field"};
    if (!chance(6)) return samples[static_cast<std::size_t>(below(static_cast<int>(std::size(samples))))];
    std::string bytes(static_cast<std::size_t>(below(300)), ' ');
    for (auto& byte : bytes) byte = static_cast<char>(below(256));
    return bytes;
  }
  void resize() {
    ui_.set_viewport(static_cast<float>(chance(8) ? below(40) : 200 + below(700)), static_cast<float>(chance(8) ? below(40) : 200 + below(600)),
                     chance(3) ? 1.5f : 1.0f);
  }

  void draw() {
    ui_.update(now_);
    const auto& list = ui_.draw_list();
    if (!chance(40) || list.width() > 500) return;
    std::vector<std::uint8_t> pixels(static_cast<std::size_t>(list.width() * list.height()) * 4);
    render_software(list, default_font(), {pixels.data(), list.width(), list.height(), static_cast<std::size_t>(list.width()) * 4});
  }

  // The widgets that the application put into the tree itself, apart from the pages of tabs.
  void collect(Container& container, std::vector<Widget*>& found) {
    const bool own = !dynamic_cast<Tabs*>(&container) && !dynamic_cast<Tabs*>(container.parent());
    for (const auto& child : container.children()) {
      const bool row = dynamic_cast<Form*>(&container) && !dynamic_cast<Control*>(child.get());
      if (own && !row) found.push_back(child.get());
      if (auto* inner = dynamic_cast<Container*>(child.get()); inner && !dynamic_cast<WindInstrumentPanel*>(inner)) collect(*inner, found);
    }
  }
  Widget* pick() {
    std::vector<Widget*> all;
    collect(ui_, all);
    return all.empty() ? nullptr : all[static_cast<std::size_t>(below(static_cast<int>(all.size())))];
  }

  void change_tree() {
    auto* widget = pick();
    switch (below(6)) {
      case 0:
        if (widget) removed_.push_back(widget->parent()->remove(*widget)); // Lives on for a while.
        break;
      case 1:
        if (widget) widget->parent()->remove(*widget);
        break;
      case 2:
        if (!removed_.empty()) {
          std::swap(removed_[static_cast<std::size_t>(below(static_cast<int>(removed_.size())))], removed_.back());
          auto next = std::move(removed_.back());
          removed_.pop_back();
          place().adopt(std::move(next));
        }
        break;
      case 3:
        if (widget) widget->set_visible(!widget->visible());
        break;
      case 4:
        if (auto* control = dynamic_cast<Control*>(widget)) control->set_enabled(!control->enabled());
        break;
      default: add(place());
    }
  }

  // A container for a new child. It may be the Ui.
  Container& place() {
    auto* container = dynamic_cast<Container*>(pick());
    return container && !dynamic_cast<Tabs*>(container) && !dynamic_cast<WindInstrumentPanel*>(container) ? *container : ui_;
  }

  // For the callbacks of the widgets.
  auto act() {
    return [this, note = std::string("too long to be stored inside of the callback")](auto&&...) {
      if (chance(3)) change_tree();
      if (chance(10)) ui_.focus(pick());
      if (chance(20)) ui_.pointer_cancel();
      CHECK(note.size() == 44); // The callback itself outlives its widget.
    };
  }

  std::vector<Label> labels() {
    std::vector<Label> result(static_cast<std::size_t>(below(7)));
    for (auto& label : result) label = Label(text());
    return result;
  }
  std::vector<MenuItem> items(int depth) {
    std::vector<MenuItem> result(static_cast<std::size_t>(below(6)));
    for (auto& item : result) {
      item = {.text = Label(text()), .action = act(), .enabled = !chance(5), .checked = chance(5)};
      if (depth > 0 && chance(3)) item.submenu = items(depth - 1);
    }
    return result;
  }

  void add_field(Form& form) {
    switch (below(4)) {
      case 0: form.add_field<TextInput>("Text", text()).on_change = act(); break;
      case 1: form.add_field<NumberInput>("Number").on_change = act(); break;
      case 2: form.add_field<Dropdown>("Dropdown", labels()).on_change = act(); break;
      default:
        auto& input = form.add_field<TextInput>("Checked");
        form.set_validator(input, [&input, run = act()] {
          Label error(input.text().size() % 2 ? "Odd" : "");
          run(); // The field may be gone after it.
          return error;
        });
    }
  }

  void add(Container& parent, int depth = 2) {
    const auto fill = [&](Container& container) {
      for (int i = below(5); i > 0; --i) add(container, depth - 1);
    };
    switch (below(depth > 0 ? 18 : 11)) {
      case 0: {
        auto& button = parent.add<Button>(text());
        button.on_tap = act();
        if (chance(3)) button.on_long_press = act();
        break;
      }
      case 1: parent.add<Checkbox>(text()).on_change = act(); break;
      case 2: {
        auto& list = parent.add<ChoiceList>(labels(), chance(2) ? ChoiceList::Mode::one : ChoiceList::Mode::any);
        list.set_columns(below(4));
        list.on_change = act();
        break;
      }
      case 3: parent.add<Dropdown>(labels()).on_change = act(); break;
      case 4: {
        auto& input = parent.add<TextInput>(text(), chance(4) ? InputKind::password : InputKind::text);
        input.on_change = act();
        if (chance(2)) input.on_submit = act();
        break;
      }
      case 5: parent.add<NumberInput>(NumberInput::Options{.low = -50, .decimals = below(3)}).on_change = act(); break;
      case 6: {
        auto& menu = ui_.add<Menu>(items(2));
        menu.on_close = act();
        if (chance(2)) menu.open(somewhere());
        break;
      }
      case 7: parent.add<Caption>(text()); break;
      case 8: parent.add<WindInstrumentPanel>().set_wind(below(360), below(60)); break;
      case 9: parent.add<CompassGauge>().on_long_press = act(); break;
      case 10: {
        auto& chart = parent.add<MotionChart>(MotionChart::Motion::yaw);
        chart.set_interaction_enabled(true);
        chart.set_sample_capacity(static_cast<std::size_t>(2 + below(40)));
        for (int i = 0; i < 60; ++i) chart.append_sample(now_ + i * 100ms, chance(9) ? std::nullopt : std::optional<double>(below(400)));
        break;
      }
      case 11: fill(parent.add<Row>()); break;
      case 12: fill(parent.add<Panel>(text())); break;
      case 13: fill(parent.add<ScrollView>()); break;
      case 14: {
        auto& grid = parent.add<Grid>(below(4));
        fill(grid);
        for (const auto& child : grid.children())
          if (chance(3)) grid.set_span(*child, 1 + below(3));
        break;
      }
      case 15: {
        auto& pages = parent.add<Pages>();
        fill(pages);
        pages.on_change = act();
        break;
      }
      case 16: {
        auto& tabs = parent.add<Tabs>(chance(2) ? Tabs::Side::top : Tabs::Side::bottom);
        for (int i = below(4); i > 0; --i) fill(tabs.add_tab(text()));
        tabs.on_change = act();
        break;
      }
      default: {
        auto& form = parent.add<Form>();
        for (int i = below(5); i > 0; --i) add_field(form);
        auto& save = form.add<Button>("Save");
        save.on_tap = [&save] { // It may have moved, and the form may be gone.
          if (auto* parent = dynamic_cast<Form*>(save.parent())) parent->submit();
        };
        form.on_submit = act();
      }
    }
  }

  std::mt19937 random_;
  TimePoint now_ = TimePoint{} + 1000s;
  std::vector<std::unique_ptr<Widget>> removed_;
  Ui ui_;
  Point fingers_[3];
};

World::World(unsigned seed) : random_(seed) {
  resize();
  ui_.on_text_focus = act();
  for (int i = 0; i < 6; ++i) add(ui_);
  if (chance(2)) ui_.add<Keyboard>();
}

} // namespace

int main(int argc, char** argv) {
  const auto argument = [&](int index, unsigned otherwise) {
    return argc > index ? static_cast<unsigned>(std::strtoul(argv[index], nullptr, 10)) : otherwise;
  };
  const unsigned first = argument(1, 1), count = argument(2, 60);
  for (unsigned i = 0; i < count; ++i) {
    const unsigned seed = first + i;
    std::fprintf(stderr, "\rseed %u ", seed); // The last one shown before a crash.
    World world(seed);
    for (int step = 0; step < 2000; ++step) world.step();
  }
  std::fprintf(stderr, "\n");
  return test::result();
}
