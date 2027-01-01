// Copyright (c) 2026 Mikhail Grushinskiy

#define SDL_MAIN_HANDLED
#include <uwd/sdl2_input.hpp>
#include <uwd/uwd.hpp>
#include <uwd/vulkan_renderer.hpp>

int main() {
  uwd::Ui ui;
  ui.set_viewport(320, 240);
  uwd::Sdl2Input input(ui);
  auto& compass = ui.add<uwd::CompassGauge>();
  compass.set_heading_deg(5);
  // Links the renderer without needing a GPU.
  const auto prepare = &uwd::VulkanRenderer::prepare;
  return ui.update(uwd::ReadingClock::now()) && !compass.readout().empty() && prepare && !input.handle(SDL_Event{}) ? 0 : 1;
}
