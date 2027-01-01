// Copyright (c) 2026 Mikhail Grushinskiy

// CPU time to record each demo page, and the heap its widgets use. Run it on
// the target board. It does not include the GPU's work.

#include "demo.hpp"

#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <new>

namespace {

std::size_t heap = 0;
constexpr std::size_t header = alignof(std::max_align_t);

} // namespace

void* operator new(std::size_t size) {
  auto* block = static_cast<unsigned char*>(std::malloc(size + header));
  if (!block) throw std::bad_alloc();
  *reinterpret_cast<std::size_t*>(block) = size;
  heap += size;
  return block + header;
}
void operator delete(void* memory) noexcept {
  if (!memory) return;
  auto* block = static_cast<unsigned char*>(memory) - header;
  heap -= *reinterpret_cast<std::size_t*>(block);
  std::free(block);
}
void operator delete(void* memory, std::size_t) noexcept { operator delete(memory); }

int main() {
  using namespace uwd;
  Ui ui;
  ui.set_viewport(1024, 600);
  Demo demo(ui, ReadingClock::now(), std::chrono::system_clock::now());
  static constexpr const char* names[]{"wind", "vessel", "motion", "weather", "water", "controls"};
  std::size_t instruments = 0;
  for (std::size_t page = 0; page < std::size(names); ++page) {
    demo.pages().set_page(page, false);
    std::vector<double> times;
    for (int i = 0; i < 1000; ++i) {
      demo.pages().invalidate();
      const auto start = ReadingClock::now();
      ui.update(start);
      times.push_back(std::chrono::duration<double, std::micro>(ReadingClock::now() - start).count());
    }
    std::ranges::sort(times);
    const auto* grid = dynamic_cast<const Grid*>(demo.pages().children()[page].get()); // Not the controls.
    const auto count = grid ? grid->children().size() : 0;
    instruments += count;
    const auto shapes = ui.draw_list().primitives().size();
    std::printf("%-8s %2zu instruments  %6.1f us median  %6.1f us 99th percentile  %5zu shapes (%zu KiB)  %zu draw calls\n",
                names[page], count, times[times.size() / 2], times[times.size() * 99 / 100], shapes,
                shapes * sizeof(Primitive) / 1024, ui.draw_list().commands().size());
  }
  std::printf("heap for all %zu instruments, the controls and the draw list: %zu KiB\n", instruments, heap / 1024);
}
