// Copyright (c) 2026 Mikhail Grushinskiy

// Renders the demo pages to PNG files without a window or GPU.

#include "demo.hpp"
#include "uwd/software_renderer.hpp"

#include <array>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <string>
#include <string_view>

namespace {

void put32(std::vector<std::uint8_t>& out, std::uint32_t value) {
  for (int shift = 24; shift >= 0; shift -= 8) out.push_back(static_cast<std::uint8_t>(value >> shift));
}

void put_chunk(std::vector<std::uint8_t>& out, std::string_view type, const std::vector<std::uint8_t>& data) {
  put32(out, static_cast<std::uint32_t>(data.size()));
  const auto start = out.size();
  out.insert(out.end(), type.begin(), type.end());
  out.insert(out.end(), data.begin(), data.end());
  std::uint32_t crc = 0xffffffff;
  for (auto i = start; i < out.size(); ++i) {
    crc ^= out[i];
    for (int bit = 0; bit < 8; ++bit) crc = (crc >> 1) ^ (crc & 1 ? 0xedb88320u : 0u);
  }
  put32(out, ~crc);
}

// Stored, not compressed, so that no zlib is needed.
bool write_png(const std::string& path, const std::vector<std::uint8_t>& pixels, int width, int height) {
  std::vector<std::uint8_t> raw;
  const auto stride = static_cast<std::size_t>(width) * 4;
  raw.reserve((stride + 1) * static_cast<std::size_t>(height));
  for (std::size_t y = 0; y < static_cast<std::size_t>(height); ++y) {
    raw.push_back(0);
    raw.insert(raw.end(), pixels.begin() + static_cast<std::ptrdiff_t>(y * stride),
               pixels.begin() + static_cast<std::ptrdiff_t>((y + 1) * stride));
  }
  std::vector<std::uint8_t> zlib{0x78, 0x01};
  std::uint32_t a = 1, b = 0;
  for (const auto byte : raw) {
    a = (a + byte) % 65521;
    b = (b + a) % 65521;
  }
  for (std::size_t at = 0; at < raw.size();) {
    const auto count = std::min<std::size_t>(65535, raw.size() - at);
    zlib.push_back(at + count == raw.size());
    for (const auto value : {count, ~count}) {
      zlib.push_back(static_cast<std::uint8_t>(value));
      zlib.push_back(static_cast<std::uint8_t>(value >> 8));
    }
    zlib.insert(zlib.end(), raw.begin() + static_cast<std::ptrdiff_t>(at), raw.begin() + static_cast<std::ptrdiff_t>(at + count));
    at += count;
  }
  put32(zlib, b << 16 | a);

  std::vector<std::uint8_t> png{0x89, 'P', 'N', 'G', '\r', '\n', 0x1a, '\n'};
  std::vector<std::uint8_t> header;
  put32(header, static_cast<std::uint32_t>(width));
  put32(header, static_cast<std::uint32_t>(height));
  header.insert(header.end(), {8, 6, 0, 0, 0});
  put_chunk(png, "IHDR", header);
  put_chunk(png, "IDAT", zlib);
  put_chunk(png, "IEND", {});
  std::FILE* file = std::fopen(path.c_str(), "wb");
  if (!file) return false;
  const bool written = std::fwrite(png.data(), 1, png.size(), file) == png.size();
  return std::fclose(file) == 0 && written;
}

} // namespace

int main(int argc, char** argv) {
  if (argc < 2) {
    std::fprintf(stderr, "usage: %s DIRECTORY [WIDTH HEIGHT [PIXEL_RATIO]] [day|dusk|night] [LANGUAGE]\n", argv[0]);
    return 2;
  }
  const std::string directory = argv[1];
  std::array<float, 3> size{1024, 600, 1};
  std::string theme = "dusk";
  auto language = uwd::Language::en;
  std::size_t numbers = 0;
  for (int i = 2; i < argc; ++i) {
    if (const float value = std::strtof(argv[i], nullptr); value > 0 && numbers < size.size()) size[numbers++] = value;
    else if (const auto found = uwd::find_language(argv[i])) language = *found;
    else theme = argv[i];
  }

  std::error_code ignored; // Writing the first file reports a directory that cannot be used.
  std::filesystem::create_directories(directory, ignored);
  uwd::Ui ui;
  ui.set_viewport(size[0], size[1], size[2]);
  ui.set_theme(theme == "day" ? uwd::Theme::day() : theme == "night" ? uwd::Theme::night() : uwd::Theme::dusk());
  ui.set_language(language);
  const auto now = uwd::ReadingClock::now();
  Demo demo(ui, now, Demo::WallTime(std::chrono::sys_days(std::chrono::year(2026) / 6 / 24) + std::chrono::hours(10)));
  auto& data = demo.pages().add<uwd::Grid>();
  data.add<uwd::NumericDisplay>("SOG", "kn").set_value(6.4);
  data.add<uwd::BearingDisplay>("COG", "°T").set_value(38);
  data.add<uwd::NumericDisplay>("DEPTH", "m").set_value(8.2);
  data.add<uwd::NumericDisplay>("APP WIND", "kn").set_value(12.6);
  data.add<uwd::BearingDisplay>("HEADING", "°T").set_reading({42, now, uwd::DataQuality::estimated});
  data.add<uwd::NumericDisplay>("STW", "kn");
  static constexpr std::array names{"wind", "vessel", "motion", "weather", "water", "controls", "numeric"};
  for (std::size_t page = 0; page < names.size(); ++page) {
    demo.pages().set_page(page, false);
    ui.update(uwd::ReadingClock::now());
    const auto& list = ui.draw_list();
    std::vector<std::uint8_t> pixels(static_cast<std::size_t>(list.width()) * static_cast<std::size_t>(list.height()) * 4);
    uwd::render_software(list, uwd::default_font(), {pixels.data(), list.width(), list.height(), static_cast<std::size_t>(list.width()) * 4});
    const std::string path = directory + "/" + names[page] + "-" + theme +
        (language == uwd::Language::en ? "" : "-" + std::string(uwd::language_code(language))) + ".png";
    if (!write_png(path, pixels, list.width(), list.height())) {
      std::fprintf(stderr, "cannot write %s\n", path.c_str());
      return 1;
    }
    std::printf("%s: %zu primitives, %zu commands\n", path.c_str(), list.primitives().size(), list.commands().size());
  }
}
