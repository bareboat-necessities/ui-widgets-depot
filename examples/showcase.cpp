// Copyright (c) 2026 Mikhail Grushinskiy

// The demo pages in an SDL2 window drawn with Vulkan. It draws only when the
// widgets change. Everything Vulkan here stands in for the host application.
//
//   showcase [--ui-scale N] [--fullscreen] [--day | --night] [--language CODE] [--page N] [--keyboard] [--frames N]

#include "demo.hpp"
#include "uwd/sdl2_input.hpp"
#include "uwd/vulkan_renderer.hpp"

#include <SDL.h>
#include <SDL_vulkan.h>

#include <algorithm>
#include <array>
#include <cstdio>
#include <cstdlib>
#include <optional>
#include <stdexcept>
#include <string>
#include <string_view>
#include <vector>

namespace {

void check(VkResult result, const char* what) {
  if (result != VK_SUCCESS) throw std::runtime_error(std::string(what) + ": VkResult " + std::to_string(result));
}
void check(bool succeeded, const char* what) {
  if (!succeeded) throw std::runtime_error(std::string(what) + ": " + SDL_GetError());
}

// A window with a swapchain and one render pass.
class Host {
public:
  static constexpr std::uint32_t frames_in_flight = 2;

  Host(int width, int height, bool fullscreen) {
    window_ = SDL_CreateWindow("ui-widgets-depot showcase", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, width, height,
                               SDL_WINDOW_VULKAN | SDL_WINDOW_RESIZABLE | SDL_WINDOW_ALLOW_HIGHDPI |
                                   (fullscreen ? SDL_WINDOW_FULLSCREEN_DESKTOP : 0));
    check(window_ != nullptr, "creating the window");
    create_instance();
    check(SDL_Vulkan_CreateSurface(window_, instance_, &surface_), "creating the surface");
    create_device();
    create_render_pass();
    create_swapchain();
  }

  ~Host() {
    if (device_) {
      vkDeviceWaitIdle(device_);
      destroy_swapchain();
      for (auto& frame : frames_) {
        vkDestroySemaphore(device_, frame.acquired, nullptr);
        vkDestroyFence(device_, frame.fence, nullptr);
      }
      vkDestroyCommandPool(device_, pool_, nullptr);
      vkDestroyRenderPass(device_, render_pass_, nullptr);
      vkDestroyDevice(device_, nullptr);
    }
    if (surface_) vkDestroySurfaceKHR(instance_, surface_, nullptr);
    if (instance_) vkDestroyInstance(instance_, nullptr);
    if (window_) SDL_DestroyWindow(window_);
  }
  Host(const Host&) = delete;
  Host& operator=(const Host&) = delete;

  SDL_Window* window() const { return window_; }
  VkPhysicalDevice physical_device() const { return physical_device_; }
  VkDevice device() const { return device_; }
  VkExtent2D extent() const { return extent_; }
  uwd::VulkanTarget target() const { return {render_pass_, 0, VK_SAMPLE_COUNT_1_BIT, srgb_}; }
  void wait_idle() const { vkDeviceWaitIdle(device_); }

  void resize() {
    vkDeviceWaitIdle(device_);
    destroy_swapchain();
    if (surface_lost_) { // Android takes it away while the app is in the background.
      if (surface_) vkDestroySurfaceKHR(instance_, surface_, nullptr);
      surface_ = VK_NULL_HANDLE;
      extent_ = {};
      if (!SDL_Vulkan_CreateSurface(window_, instance_, &surface_)) return; // Not back yet.
      surface_lost_ = false;
    }
    create_swapchain();
  }
  void lose_surface() { surface_lost_ = true; }

  // Returns false when the swapchain must be resized first.
  template<class Prepare, class Draw>
  bool render(Prepare prepare, Draw draw) {
    if (!swapchain_) return false;
    auto& frame = frames_[frame_];
    check(vkWaitForFences(device_, 1, &frame.fence, VK_TRUE, UINT64_MAX), "waiting for a frame");
    std::uint32_t image = 0;
    const auto acquired = vkAcquireNextImageKHR(device_, swapchain_, UINT64_MAX, frame.acquired, VK_NULL_HANDLE, &image);
    surface_lost_ |= acquired == VK_ERROR_SURFACE_LOST_KHR;
    if (acquired == VK_ERROR_OUT_OF_DATE_KHR || surface_lost_) return false;
    if (acquired != VK_SUBOPTIMAL_KHR) check(acquired, "acquiring an image");
    check(vkResetFences(device_, 1, &frame.fence), "resetting a fence");

    VkCommandBufferBeginInfo begin{};
    begin.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;
    begin.flags = VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT;
    check(vkBeginCommandBuffer(frame.commands, &begin), "beginning a command buffer");
    prepare(frame.commands, frame_);
    const VkClearValue clear{};
    VkRenderPassBeginInfo pass{};
    pass.sType = VK_STRUCTURE_TYPE_RENDER_PASS_BEGIN_INFO;
    pass.renderPass = render_pass_;
    pass.framebuffer = images_[image].framebuffer;
    pass.renderArea.extent = extent_;
    pass.clearValueCount = 1;
    pass.pClearValues = &clear;
    vkCmdBeginRenderPass(frame.commands, &pass, VK_SUBPASS_CONTENTS_INLINE);
    draw(frame.commands, frame_);
    vkCmdEndRenderPass(frame.commands);
    check(vkEndCommandBuffer(frame.commands), "ending a command buffer");

    const VkPipelineStageFlags stage = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT;
    VkSubmitInfo submit{};
    submit.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO;
    submit.waitSemaphoreCount = submit.commandBufferCount = submit.signalSemaphoreCount = 1;
    submit.pWaitSemaphores = &frame.acquired;
    submit.pWaitDstStageMask = &stage;
    submit.pCommandBuffers = &frame.commands;
    submit.pSignalSemaphores = &images_[image].rendered;
    check(vkQueueSubmit(queue_, 1, &submit, frame.fence), "submitting a frame");
    VkPresentInfoKHR present{};
    present.sType = VK_STRUCTURE_TYPE_PRESENT_INFO_KHR;
    present.waitSemaphoreCount = present.swapchainCount = 1;
    present.pWaitSemaphores = &images_[image].rendered;
    present.pSwapchains = &swapchain_;
    present.pImageIndices = &image;
    const auto presented = vkQueuePresentKHR(queue_, &present);
    frame_ = (frame_ + 1) % frames_in_flight;
    surface_lost_ |= presented == VK_ERROR_SURFACE_LOST_KHR;
    if (presented == VK_ERROR_OUT_OF_DATE_KHR || surface_lost_) return false;
    if (presented != VK_SUBOPTIMAL_KHR) check(presented, "presenting a frame");
    return true;
  }

private:
  struct FrameData {
    VkCommandBuffer commands = VK_NULL_HANDLE;
    VkSemaphore acquired = VK_NULL_HANDLE;
    VkFence fence = VK_NULL_HANDLE;
  };
  struct Image {
    VkImageView view = VK_NULL_HANDLE;
    VkFramebuffer framebuffer = VK_NULL_HANDLE;
    VkSemaphore rendered = VK_NULL_HANDLE;
  };

  void create_instance() {
    unsigned count = 0;
    check(SDL_Vulkan_GetInstanceExtensions(window_, &count, nullptr), "listing Vulkan extensions");
    std::vector<const char*> extensions(count);
    check(SDL_Vulkan_GetInstanceExtensions(window_, &count, extensions.data()), "listing Vulkan extensions");
    VkApplicationInfo application{};
    application.sType = VK_STRUCTURE_TYPE_APPLICATION_INFO;
    application.pApplicationName = "ui-widgets-depot showcase";
    application.apiVersion = VK_API_VERSION_1_0;
    VkInstanceCreateInfo info{};
    info.sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO;
    info.pApplicationInfo = &application;
    info.enabledExtensionCount = count;
    info.ppEnabledExtensionNames = extensions.data();
    check(vkCreateInstance(&info, nullptr, &instance_), "creating the Vulkan instance");
  }

  std::optional<std::uint32_t> queue_family(VkPhysicalDevice device) const {
    std::uint32_t count = 0;
    vkEnumerateDeviceExtensionProperties(device, nullptr, &count, nullptr);
    std::vector<VkExtensionProperties> extensions(count);
    vkEnumerateDeviceExtensionProperties(device, nullptr, &count, extensions.data());
    if (std::none_of(extensions.begin(), extensions.end(), [](const auto& extension) {
          return std::string_view(extension.extensionName) == VK_KHR_SWAPCHAIN_EXTENSION_NAME;
        })) return std::nullopt;
    vkGetPhysicalDeviceQueueFamilyProperties(device, &count, nullptr);
    std::vector<VkQueueFamilyProperties> families(count);
    vkGetPhysicalDeviceQueueFamilyProperties(device, &count, families.data());
    for (std::uint32_t i = 0; i < count; ++i) {
      VkBool32 presents = VK_FALSE;
      vkGetPhysicalDeviceSurfaceSupportKHR(device, i, surface_, &presents);
      if (presents && (families[i].queueFlags & VK_QUEUE_GRAPHICS_BIT)) return i;
    }
    return std::nullopt;
  }

  void create_device() {
    std::uint32_t count = 0;
    check(vkEnumeratePhysicalDevices(instance_, &count, nullptr), "listing GPUs");
    std::vector<VkPhysicalDevice> devices(count);
    vkEnumeratePhysicalDevices(instance_, &count, devices.data());
    std::optional<std::uint32_t> family;
    for (const auto device : devices) {
      if (family = queue_family(device); !family) continue;
      physical_device_ = device;
      break;
    }
    if (!family) throw std::runtime_error("no Vulkan device can draw to this window");
    const float priority = 1;
    VkDeviceQueueCreateInfo queue{};
    queue.sType = VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO;
    queue.queueFamilyIndex = *family;
    queue.queueCount = 1;
    queue.pQueuePriorities = &priority;
    const char* swapchain = VK_KHR_SWAPCHAIN_EXTENSION_NAME;
    VkDeviceCreateInfo info{};
    info.sType = VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO;
    info.queueCreateInfoCount = info.enabledExtensionCount = 1;
    info.pQueueCreateInfos = &queue;
    info.ppEnabledExtensionNames = &swapchain;
    check(vkCreateDevice(physical_device_, &info, nullptr, &device_), "creating the device");
    vkGetDeviceQueue(device_, *family, 0, &queue_);

    VkCommandPoolCreateInfo pool{};
    pool.sType = VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO;
    pool.flags = VK_COMMAND_POOL_CREATE_RESET_COMMAND_BUFFER_BIT;
    pool.queueFamilyIndex = *family;
    check(vkCreateCommandPool(device_, &pool, nullptr, &pool_), "creating the command pool");
    for (auto& frame : frames_) {
      VkCommandBufferAllocateInfo commands{};
      commands.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO;
      commands.commandPool = pool_;
      commands.level = VK_COMMAND_BUFFER_LEVEL_PRIMARY;
      commands.commandBufferCount = 1;
      check(vkAllocateCommandBuffers(device_, &commands, &frame.commands), "allocating a command buffer");
      frame.acquired = create_semaphore();
      VkFenceCreateInfo fence{};
      fence.sType = VK_STRUCTURE_TYPE_FENCE_CREATE_INFO;
      fence.flags = VK_FENCE_CREATE_SIGNALED_BIT;
      check(vkCreateFence(device_, &fence, nullptr, &frame.fence), "creating a fence");
    }

    check(vkGetPhysicalDeviceSurfaceFormatsKHR(physical_device_, surface_, &count, nullptr), "listing surface formats");
    std::vector<VkSurfaceFormatKHR> formats(count);
    vkGetPhysicalDeviceSurfaceFormatsKHR(physical_device_, surface_, &count, formats.data());
    if (formats.empty()) throw std::runtime_error("the surface has no formats");
    const auto plain = std::find_if(formats.begin(), formats.end(), [](const VkSurfaceFormatKHR& format) {
      return format.format == VK_FORMAT_B8G8R8A8_UNORM || format.format == VK_FORMAT_R8G8B8A8_UNORM;
    });
    format_ = plain != formats.end() ? *plain : formats.front();
    srgb_ = format_.format == VK_FORMAT_B8G8R8A8_SRGB || format_.format == VK_FORMAT_R8G8B8A8_SRGB;
  }

  VkSemaphore create_semaphore() const {
    VkSemaphoreCreateInfo info{};
    info.sType = VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO;
    VkSemaphore semaphore = VK_NULL_HANDLE;
    check(vkCreateSemaphore(device_, &info, nullptr, &semaphore), "creating a semaphore");
    return semaphore;
  }

  void create_render_pass() {
    VkAttachmentDescription color{};
    color.format = format_.format;
    color.samples = VK_SAMPLE_COUNT_1_BIT;
    color.loadOp = VK_ATTACHMENT_LOAD_OP_CLEAR;
    color.storeOp = VK_ATTACHMENT_STORE_OP_STORE;
    color.stencilLoadOp = VK_ATTACHMENT_LOAD_OP_DONT_CARE;
    color.stencilStoreOp = VK_ATTACHMENT_STORE_OP_DONT_CARE;
    color.initialLayout = VK_IMAGE_LAYOUT_UNDEFINED;
    color.finalLayout = VK_IMAGE_LAYOUT_PRESENT_SRC_KHR;
    const VkAttachmentReference reference{0, VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL};
    VkSubpassDescription subpass{};
    subpass.pipelineBindPoint = VK_PIPELINE_BIND_POINT_GRAPHICS;
    subpass.colorAttachmentCount = 1;
    subpass.pColorAttachments = &reference;
    VkSubpassDependency dependency{};
    dependency.srcSubpass = VK_SUBPASS_EXTERNAL;
    dependency.srcStageMask = dependency.dstStageMask = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT;
    dependency.dstAccessMask = VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT;
    VkRenderPassCreateInfo info{};
    info.sType = VK_STRUCTURE_TYPE_RENDER_PASS_CREATE_INFO;
    info.attachmentCount = info.subpassCount = info.dependencyCount = 1;
    info.pAttachments = &color;
    info.pSubpasses = &subpass;
    info.pDependencies = &dependency;
    check(vkCreateRenderPass(device_, &info, nullptr, &render_pass_), "creating the render pass");
  }

  void create_swapchain() {
    VkSurfaceCapabilitiesKHR surface;
    const auto read = vkGetPhysicalDeviceSurfaceCapabilitiesKHR(physical_device_, surface_, &surface);
    if (read == VK_ERROR_SURFACE_LOST_KHR) return retry_with_new_surface();
    check(read, "reading the surface");
    extent_ = surface.currentExtent;
    if (extent_.width == UINT32_MAX) {
      int width = 0, height = 0;
      SDL_Vulkan_GetDrawableSize(window_, &width, &height);
      extent_ = {std::clamp(static_cast<std::uint32_t>(width), surface.minImageExtent.width, surface.maxImageExtent.width),
                 std::clamp(static_cast<std::uint32_t>(height), surface.minImageExtent.height, surface.maxImageExtent.height)};
    }
    if (extent_.width == 0 || extent_.height == 0) return; // Minimized.
    VkSwapchainCreateInfoKHR info{};
    info.sType = VK_STRUCTURE_TYPE_SWAPCHAIN_CREATE_INFO_KHR;
    info.surface = surface_;
    info.minImageCount = std::max(2u, surface.minImageCount);
    if (surface.maxImageCount > 0) info.minImageCount = std::min(info.minImageCount, surface.maxImageCount);
    info.imageFormat = format_.format;
    info.imageColorSpace = format_.colorSpace;
    info.imageExtent = extent_;
    info.imageArrayLayers = 1;
    info.imageUsage = VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT;
    info.imageSharingMode = VK_SHARING_MODE_EXCLUSIVE;
    // The system turns the picture with a phone. Turning it here would save a little power.
    info.preTransform = surface.supportedTransforms & VK_SURFACE_TRANSFORM_IDENTITY_BIT_KHR ? VK_SURFACE_TRANSFORM_IDENTITY_BIT_KHR
                                                                                            : surface.currentTransform;
    const auto alphas = surface.supportedCompositeAlpha;
    info.compositeAlpha = alphas & VK_COMPOSITE_ALPHA_OPAQUE_BIT_KHR ? VK_COMPOSITE_ALPHA_OPAQUE_BIT_KHR
        : alphas & VK_COMPOSITE_ALPHA_INHERIT_BIT_KHR ? VK_COMPOSITE_ALPHA_INHERIT_BIT_KHR
        : static_cast<VkCompositeAlphaFlagBitsKHR>(alphas & (~alphas + 1)); // Any that the surface has.
    info.presentMode = VK_PRESENT_MODE_FIFO_KHR;
    info.clipped = VK_TRUE;
    const auto created = vkCreateSwapchainKHR(device_, &info, nullptr, &swapchain_);
    if (created != VK_SUCCESS) swapchain_ = VK_NULL_HANDLE;
    if (created == VK_ERROR_SURFACE_LOST_KHR) return retry_with_new_surface();
    check(created, "creating the swapchain");
    std::uint32_t count = 0;
    check(vkGetSwapchainImagesKHR(device_, swapchain_, &count, nullptr), "listing swapchain images");
    std::vector<VkImage> images(count);
    check(vkGetSwapchainImagesKHR(device_, swapchain_, &count, images.data()), "listing swapchain images");
    images_.resize(count);
    for (std::uint32_t i = 0; i < count; ++i) {
      VkImageViewCreateInfo view{};
      view.sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO;
      view.image = images[i];
      view.viewType = VK_IMAGE_VIEW_TYPE_2D;
      view.format = format_.format;
      view.subresourceRange = {VK_IMAGE_ASPECT_COLOR_BIT, 0, 1, 0, 1};
      check(vkCreateImageView(device_, &view, nullptr, &images_[i].view), "creating an image view");
      VkFramebufferCreateInfo framebuffer{};
      framebuffer.sType = VK_STRUCTURE_TYPE_FRAMEBUFFER_CREATE_INFO;
      framebuffer.renderPass = render_pass_;
      framebuffer.attachmentCount = framebuffer.layers = 1;
      framebuffer.pAttachments = &images_[i].view;
      framebuffer.width = extent_.width;
      framebuffer.height = extent_.height;
      check(vkCreateFramebuffer(device_, &framebuffer, nullptr, &images_[i].framebuffer), "creating a framebuffer");
      images_[i].rendered = create_semaphore();
    }
  }

  // Without an extent the event loop calls resize() again.
  void retry_with_new_surface() {
    surface_lost_ = true;
    extent_ = {};
  }

  void destroy_swapchain() {
    for (auto& image : images_) {
      vkDestroySemaphore(device_, image.rendered, nullptr);
      vkDestroyFramebuffer(device_, image.framebuffer, nullptr);
      vkDestroyImageView(device_, image.view, nullptr);
    }
    images_.clear();
    vkDestroySwapchainKHR(device_, swapchain_, nullptr);
    swapchain_ = VK_NULL_HANDLE;
  }

  SDL_Window* window_ = nullptr;
  VkInstance instance_ = VK_NULL_HANDLE;
  VkSurfaceKHR surface_ = VK_NULL_HANDLE;
  VkPhysicalDevice physical_device_ = VK_NULL_HANDLE;
  VkDevice device_ = VK_NULL_HANDLE;
  VkQueue queue_ = VK_NULL_HANDLE;
  VkCommandPool pool_ = VK_NULL_HANDLE;
  VkRenderPass render_pass_ = VK_NULL_HANDLE;
  VkSurfaceFormatKHR format_{};
  bool srgb_ = false;
  bool surface_lost_ = false;
  VkSwapchainKHR swapchain_ = VK_NULL_HANDLE;
  VkExtent2D extent_{};
  std::vector<Image> images_;
  std::array<FrameData, frames_in_flight> frames_;
  std::uint32_t frame_ = 0;
};

struct Options {
  float ui_scale = 1;
  long frames = 0; // Zero runs until the window closes.
  std::size_t page = 0;
  bool fullscreen = false;
  bool keyboard = false; // Show the on-screen keyboard also without a touchscreen.
  uwd::Theme theme;
  std::optional<uwd::Language> language; // The system's when empty.
};

uwd::Language system_language() {
  auto language = uwd::Language::en;
  if (auto* locales = SDL_GetPreferredLocales()) {
    for (const auto* locale = locales; locale->language; ++locale)
      if (const auto found = uwd::find_language(locale->language)) {
        language = *found;
        break;
      }
    SDL_free(locales);
  }
  return language;
}

Options parse(int argc, char** argv) {
  Options options;
  for (int i = 1; i < argc; ++i) {
    const std::string_view argument = argv[i];
    if (argument == "--fullscreen") options.fullscreen = true;
    else if (argument == "--keyboard") options.keyboard = true;
    else if (argument == "--page" && i + 1 < argc) options.page = std::strtoul(argv[++i], nullptr, 10);
    else if (argument == "--day") options.theme = uwd::Theme::day();
    else if (argument == "--night") options.theme = uwd::Theme::night();
    else if (argument == "--ui-scale" && i + 1 < argc) options.ui_scale = std::strtof(argv[++i], nullptr);
    else if (argument == "--language" && i + 1 < argc) {
      options.language = uwd::find_language(argv[++i]);
      if (!options.language) throw std::runtime_error("unsupported language " + std::string(argv[i]));
    } else if (argument == "--frames" && i + 1 < argc) options.frames = std::strtol(argv[++i], nullptr, 10);
    else throw std::runtime_error("unknown option " + std::string(argument));
  }
  return options;
}

void run(const Options& options) {
  using namespace uwd;
  Host host(1024, 600, options.fullscreen);
  VulkanRenderer renderer(host.physical_device(), host.device(), host.target(), Host::frames_in_flight);
  struct Idle { // Before the renderer goes, even after an exception.
    Host& host;
    ~Idle() { host.wait_idle(); }
  } const idle{host};
  Ui ui;
  Sdl2Input input(ui);
  ui.set_theme(options.theme);
  ui.set_language(options.language.value_or(system_language()));
  const auto fit = [&] { input.fit_window(host.window(), static_cast<int>(host.extent().width), options.ui_scale * sdl2_display_scale(host.window())); };
  fit();
  Demo demo(ui, ReadingClock::now(), std::chrono::system_clock::now());
  demo.pages().set_page(options.page, false);
  // Phones bring their own keyboard.
  if (options.keyboard || (SDL_GetNumTouchDevices() > 0 && !SDL_HasScreenKeyboardSupport())) ui.add<Keyboard>();

  bool redraw = true, resized = false;
  auto next_data = ReadingClock::now();
  for (long frames = 0; options.frames == 0 || frames < options.frames;) {
    SDL_Event event;
    const auto wakeup = redraw || resized ? TimePoint::min() : std::min(ui.next_wakeup(), next_data);
    for (bool some = SDL_WaitEventTimeout(&event, sdl2_wait_timeout(wakeup, ReadingClock::now())); some; some = SDL_PollEvent(&event)) {
      if (event.type == SDL_QUIT) return;
      if (event.type == SDL_WINDOWEVENT) {
        resized |= event.window.event == SDL_WINDOWEVENT_SIZE_CHANGED;
        redraw |= event.window.event == SDL_WINDOWEVENT_EXPOSED;
      }
      if (event.type == SDL_APP_DIDENTERFOREGROUND) {
        host.lose_surface();
        resized = true;
      }
      const bool used = input.handle(event);
      if (!used && event.type == SDL_KEYDOWN && event.key.keysym.sym == SDLK_AC_BACK) return;
    }
    const auto now = ReadingClock::now();
    if (now >= next_data) {
      demo.update(now);
      next_data = now + Demo::interval;
    }
    if (resized) {
      host.resize();
      resized = host.extent().width == 0;
      if (resized) SDL_Delay(50); // Minimized.
      else fit();
    }
    if (!ui.update(now) && !redraw) continue;
    redraw = false;
    const auto& list = ui.draw_list();
    resized |= !host.render([&](VkCommandBuffer commands, std::uint32_t frame) { renderer.prepare(commands, frame, list); },
                            [&](VkCommandBuffer commands, std::uint32_t frame) { renderer.draw(commands, frame, list); });
    redraw = resized;
    ++frames;
  }
  std::printf("GPU memory of the widgets: %.0f KiB\n", static_cast<double>(renderer.memory_usage()) / 1024);
}

} // namespace

int main(int argc, char** argv) {
  int status = 0;
  try {
    const auto options = parse(argc, argv);
    SDL_SetHint(SDL_HINT_ANDROID_TRAP_BACK_BUTTON, "1"); // It closes menus first.
    check(SDL_Init(SDL_INIT_VIDEO) == 0, "starting SDL");
    run(options);
  } catch (const std::exception& error) {
    std::fprintf(stderr, "showcase: %s\n", error.what());
    status = 1;
  }
  SDL_Quit();
  return status;
}
