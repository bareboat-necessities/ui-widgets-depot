// Copyright (c) 2026 Mikhail Grushinskiy

#include "uwd/language.hpp"

#include <algorithm>
#include <array>

namespace uwd {
namespace {

using namespace std::string_view_literals;

constexpr std::array codes{"en"sv, "es"sv, "fr"sv, "ru"sv, "de"sv, "pt"sv, "it"sv, "nl"sv, "nb"sv, "sv"sv, "fi"sv, "ja"sv,
                           "ko"sv, "pl"sv, "uk"sv, "tr"sv, "ar"sv, "el"sv, "zh"sv, "fa"sv, "sr"sv, "cs"sv, "ro"sv, "hu"sv};
static_assert(codes.size() == language_count);

struct Row {
  Message message;
  std::array<std::string_view, language_count> texts;
};
constexpr Row rows[]{
#include "messages_basic.inc"
#include "messages_marine.inc"
};

constexpr bool complete() {
  std::size_t index = 0;
  for (const auto& row : rows) {
    if (static_cast<std::size_t>(row.message) != index++) return false;
    for (const auto text : row.texts)
      if (text.empty()) return false;
  }
  return index == message_count;
}
static_assert(complete(), "messages_basic.inc and then messages_marine.inc need every message in the order of Message, in every language");

} // namespace

std::string_view language_code(Language language) { return codes[static_cast<std::size_t>(language)]; }

std::optional<Language> find_language(std::string_view locale) {
  const auto primary = locale.substr(0, locale.find_first_of("-_.@"));
  if (primary.size() != 2) return std::nullopt;
  std::array<char, 2> lower{primary[0], primary[1]};
  for (auto& letter : lower)
    if (letter >= 'A' && letter <= 'Z') letter = static_cast<char>(letter - 'A' + 'a');
  std::string_view code(lower.data(), lower.size());
  if (code == "no") code = "nb";
  const auto at = std::ranges::find(codes, code);
  return at == codes.end() ? std::nullopt : std::optional(static_cast<Language>(at - codes.begin()));
}

std::string_view translate(Message message, Language language) {
  return rows[static_cast<std::size_t>(message)].texts[static_cast<std::size_t>(language)];
}

Text translate(Message message, Language language, std::initializer_list<std::string_view> values) {
  Text text;
  auto rest = translate(message, language);
  for (auto open = rest.find('{'); open != std::string_view::npos; open = rest.find('{')) {
    const auto index = static_cast<std::size_t>(rest[open + 1] - '0');
    text.add(rest.substr(0, open));
    if (index < values.size()) text.add(values.begin()[index]);
    rest.remove_prefix(open + 3);
  }
  return text.add(rest);
}

Text short_date(Language language, int month, int day) {
  const auto name = static_cast<Message>(static_cast<int>(Message::january) + std::clamp(month, 1, 12) - 1);
  const bool padded = language != Language::ja && language != Language::ko && language != Language::zh;
  return translate(Message::month_and_day, language, {translate(name, language), Text().add_padded(day, padded ? 2 : 1)});
}

Text Label::in(Language language) const {
  Text text = message_ ? Text(translate(*message_, language)) : Text(text_);
  for (const auto frame : frames_) text = translate(frame, language, {text});
  return text;
}

} // namespace uwd
