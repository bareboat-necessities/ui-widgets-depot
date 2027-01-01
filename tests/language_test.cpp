// Copyright (c) 2026 Mikhail Grushinskiy

// Translations, the characters they need, joined Arabic letters and the order of mixed text.

#include "text/shaping.hpp"
#include "test.hpp"
#include "uwd/uwd.hpp"

#include <algorithm>
#include <array>
#include <string>
#include <string_view>

using namespace uwd;
using namespace std::chrono_literals;

namespace {

constexpr auto message_count = static_cast<std::size_t>(Message::december) + 1;

template<class Visit>
void each_language(Visit visit) {
  for (std::size_t i = 0; i < language_count; ++i) visit(static_cast<Language>(i));
}

void languages_from_locales() {
  each_language([](Language language) { CHECK(find_language(language_code(language)) == language); });
  CHECK(find_language("pt-BR") == Language::pt && find_language("zh_CN.UTF-8") == Language::zh);
  CHECK(find_language("no") == Language::nb && find_language("nb_NO") == Language::nb && find_language("FR") == Language::fr);
  CHECK(!find_language("") && !find_language("C") && !find_language("POSIX") && !find_language("he") && !find_language("eng"));
}

// Drawn from left to right.
std::u32string drawn(std::string_view text, bool right_to_left) {
  std::u32string line;
  detail::for_each_character(text, right_to_left, [&](char32_t code) { line += code; });
  return line;
}

void arabic_letters_join() {
  // Lam and alef merge, and alef does not join the letter after it.
  CHECK(drawn("سلام", true) == U"\ufee1\ufefc\ufeb3");
  CHECK(drawn("لا", true) == U"\ufefb");
  CHECK(drawn("دور", true) == U"\ufead\ufeed\ufea9");
  // Persian letters. A zero-width non-joiner parts two letters and is not drawn.
  CHECK(drawn("پیش‌بینی", true) == U"\ufbfd\ufee8\ufbff\ufe91\ufeb6\ufbff\ufb58");
  CHECK(drawn("گچکژ", true) == U"\ufb8b\ufb91\ufb7d\ufb94");
  // Vowel marks are left out.
  CHECK(drawn("مَدّ", true) == drawn("مد", true));
}

void mixed_text_is_ordered() {
  const std::u32string depth = U"\ufed6\ufee4\ufecb"; // عمق from left to right.
  CHECK(drawn("عمق 12.4 m", true) == U"12.4 m " + depth);
  CHECK(drawn("عمق −2.5 °C", true) == U"−2.5 °C " + depth);
  CHECK(drawn("−7.0° عمق", true) == depth + U" −7.0°");
  CHECK(drawn("85.0% عمق", true) == depth + U" 85.0%");
  CHECK(drawn("10:09:00 عمق", true) == depth + U" 10:09:00");
  CHECK(drawn("20 W/m² عمق", true) == depth + U" 20 W/m²");
  CHECK(drawn("١٢٫٥ عمق", true) == depth + U" ١٢٫٥" && drawn("۱٬۲۵۰٫۵ عمق", true) == depth + U" ۱٬۲۵۰٫۵");
  CHECK(drawn("(عمق)", true) == U"(" + depth + U")");
  CHECK(drawn("عمق · 5 m", true) == U"5 m · " + depth);
  // An Arabic name within a line of another language.
  CHECK(drawn("AIS عمق, 5 m", false) == U"AIS " + depth + U", 5 m");
  // Other scripts stay as they are.
  for (const char* text : {"Depth −2.5 m (keel)", "Глубина 5 m", "Βάθος 5 m", "水深 5 m", "수심 5 m", ""})
    CHECK(!detail::needs_shaping(text));
  // A line of any length is drawn whole.
  CHECK(drawn(std::string(256, 'a') + "بEND", false) == std::u32string(256, U'a') + U"\ufe8fEND");
  std::string line;
  for (int i = 0; i < 400; ++i) line += i % 7 == 0 ? " " : i % 5 == 0 ? "%" : "ب";
  CHECK(drawn(line, true).size() == 400 && drawn(line, false).size() == 400);
}

bool has(const FontFace& face, char32_t code) { return std::ranges::binary_search(face.glyphs, code, {}, &Glyph::code); }

void the_font_has_every_message() {
  const auto& font = default_font();
  each_language([&](Language language) {
    for (std::size_t i = 0; i < message_count; ++i) {
      const auto text = translate(static_cast<Message>(i), language);
      for (const auto code : drawn(text, right_to_left(language))) {
        const bool found = has(font.regular, code) && has(font.bold, code);
        if (!found) std::fprintf(stderr, "no glyph for U+%04X in \"%s\"\n", static_cast<unsigned>(code), std::string(text).c_str());
        CHECK(found);
      }
    }
  });
  // The alphabets are complete, for the application's own texts.
  for (const std::string_view text : {"ÆØÅæøåÄÖÜäöüß", "ĄĆĘŁŃÓŚŹŻąćęłńóśźż", "ĞİŞğış", "ĚŠČŘŽÝŮĎŤŇěščřžýůďťň", "ȘȚĂÂÎșțăâî", "ŐŰőű",
                                      "ЁЪЫЭёъыэ", "ҐЄІЇґєії", "ЂЈЉЊЋЏђјљњћџ", "ΆΈΉΊΌΎΏΐΰςάέήίόύώ", "あいうアイウー", "٠١٢٣٤٥٦٧٨٩۰۱۲۳۴۵۶۷۸۹٫٬"})
    for (const auto code : drawn(text, false)) CHECK(has(font.regular, code) && has(font.bold, code));
}

void japanese_shapes() {
  for (const auto* face : {&default_font().regular, &default_font().bold}) {
    CHECK(!face->japanese.empty() && std::ranges::is_sorted(face->japanese, {}, &Glyph::code));
    const auto& glyph = face->japanese.front();
    CHECK(&face->find(glyph.code, Language::ja) == &glyph);
    CHECK(&face->find(glyph.code, Language::zh) != &glyph && face->find(glyph.code).code == glyph.code);
    CHECK(face->find(glyph.code).advance == glyph.advance); // Measuring does not depend on the language.
  }
}

// Text is measured as it is drawn, with mirrored brackets and Japanese shapes.
void measured_as_drawn() {
  const std::array<Glyph, 5> glyphs{{{U'(', 0, 0, 0, 0, 0, 0, 1}, {U')', 0, 0, 0, 0, 0, 0, 2}, {U'?', 0, 0, 0, 0, 0, 0, 4},
                                     {U'水', 0, 0, 0, 0, 0, 0, 8}, {U'\ufe8f', 0, 0, 0, 0, 0, 0, 16}}};
  const std::array<Glyph, 1> japanese{{{U'水', 0, 0, 0, 0, 0, 0, 32}}};
  const FontFace face{glyphs, 0.7f, japanese};
  const FontAtlas atlas{nullptr, 0, 0, 1, 1, face, face};
  CHECK(text_width(atlas, face, "水", 1) == 8 && text_width(atlas, face, "水", 1, Language::ja) == 32);
  CHECK(text_width(atlas, face, "ب(", 1) == 17 && text_width(atlas, face, "ب(", 1, Language::ar) == 18);
}

void values_fill_places() {
  each_language([](Language language) {
    const auto text = translate(Message::attitude_readout, language, {"<a>", "<b>", "<c>"});
    for (const char* value : {"<a>", "<b>", "<c>"}) CHECK(text.view().find(value) != std::string_view::npos);
    CHECK(text.view().find('{') == std::string_view::npos);
    std::array<Text, 12> dates;
    for (int month = 1; month <= 12; ++month) {
      auto& date = dates[static_cast<std::size_t>(month - 1)];
      date = short_date(language, month, 24);
      CHECK(date.view().find("24") != std::string_view::npos);
      for (int earlier = 1; earlier < month; ++earlier) CHECK(date.view() != dates[static_cast<std::size_t>(earlier - 1)].view());
    }
  });
  CHECK(short_date(Language::en, 6, 4).view() == "Jun 04" && short_date(Language::ja, 6, 4).view() == "6月4日");
}

void labels() {
  CHECK(Label().empty() && Label("").empty() && !Label(Message::fuel).empty());
  CHECK(Label("Fuel 2").in(Language::ja).view() == "Fuel 2");
  CHECK(Label(Message::fuel).in(Language::fr).view() == translate(Message::fuel, Language::fr));
  CHECK(Label(Message::history_of, Message::depth).in(Language::de).view() ==
        translate(Message::history_of, Language::de, {translate(Message::depth, Language::de)}).view());
  const Label nested(Message::history_of, Label(Message::tide_datum, "LAT"));
  for (const auto language : {Language::en, Language::fr})
    CHECK(nested.in(language).view() == translate(Message::history_of, language, {translate(Message::tide_datum, language, {"LAT"})}).view());
}

// A new language reaches instruments that exist already.
void language_changes_while_running() {
  Ui ui;
  ui.set_viewport(640, 480);
  auto& tanks = ui.add<TankLevelsGauge>();
  tanks.set_bounds({0, 0, 320, 240});
  tanks.set_tanks({{Message::fuel, 72}, {"Port 2", 10}});
  auto& depth = ui.add<EnvironmentalGauge>(EnvironmentalMetric::depth);
  depth.set_bounds({320, 0, 320, 240});
  depth.set_reading(12.4);
  const auto now = ReadingClock::now();
  CHECK(ui.language() == Language::en && ui.update(now) && !ui.update(now));
  ui.set_language(Language::en);
  CHECK(!ui.update(now));
  each_language([&](Language language) {
    ui.set_language(language);
    CHECK(ui.language() == language && ui.update(now) == (language != Language::en) && !ui.update(now));
    const std::string_view readout = tanks.readout();
    CHECK(readout.find(translate(Message::fuel, language)) != std::string_view::npos);
    CHECK(readout.find("Port 2") != std::string_view::npos);
    CHECK(depth.readout().find("12.4 m") != std::string_view::npos);
  });
}

// The longest readout there is still fits a Text, in every language.
void long_readouts_fit() {
  each_language([](Language language) {
    Ui ui;
    ui.set_viewport(320, 270);
    ui.set_language(language);
    auto& horizon = ui.add<ArtificialHorizonGauge>();
    horizon.set_bounds({0, 0, 320, 270});
    const auto now = ReadingClock::now();
    const auto reading = [&](double value) { return Reading<double>{value, now, DataQuality::estimated}; };
    horizon.set_attitude_readings({reading(-175.5), reading(-85.5), reading(-12.25)});
    CHECK(ui.update(now));
    CHECK(std::string_view(horizon.readout()).size() < Text::capacity);
    CHECK(std::string_view(horizon.readout()).find("−12.25 m") != std::string_view::npos);
  });
}

} // namespace

int main() {
  languages_from_locales();
  arabic_letters_join();
  mixed_text_is_ordered();
  the_font_has_every_message();
  japanese_shapes();
  measured_as_drawn();
  values_fill_places();
  labels();
  language_changes_while_running();
  long_readouts_fit();
  return test::result();
}
