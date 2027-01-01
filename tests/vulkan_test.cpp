// Copyright (c) 2026 Mikhail Grushinskiy

// Draws the demo offscreen with Vulkan and compares it with the software
// renderer. Validation messages fail the test when the layer is installed.

#include "demo.hpp"
#include "test.hpp"
#include "uwd/software_renderer.hpp"
#include "uwd/vulkan_renderer.hpp"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdlib>
#include <cstring>
#include <stdexcept>
#include <string>
#include <string_view>

#if defined(UWD_TEST_SANITIZED) && defined(__linux__)
#include <dlfcn.h>
#endif

namespace {

constexpr std::uint32_t width = 1024, height = 600;

void require(VkResult result) {
  if (result != VK_SUCCESS) throw std::runtime_error("VkResult " + std::to_string(result));
}

VKAPI_ATTR VkBool32 VKAPI_CALL report(VkDebugUtilsMessageSeverityFlagBitsEXT, VkDebugUtilsMessageTypeFlagsEXT,
                                      const VkDebugUtilsMessengerCallbackDataEXT* data, void*) {
  std::fprintf(stderr, "validation: %s\n", data->pMessage);
  ++test::failures;
  return VK_FALSE;
}

struct Gpu {
  VkInstance instance = VK_NULL_HANDLE;
  VkDebugUtilsMessengerEXT messenger = VK_NULL_HANDLE;
  VkPhysicalDevice physical = VK_NULL_HANDLE;
  VkDevice device = VK_NULL_HANDLE;
  VkQueue queue = VK_NULL_HANDLE;
  VkCommandPool pool = VK_NULL_HANDLE;

  // False without a usable device.
  bool open() {
    std::uint32_t count = 0;
    vkEnumerateInstanceLayerProperties(&count, nullptr);
    std::vector<VkLayerProperties> layers(count);
    vkEnumerateInstanceLayerProperties(&count, layers.data());
    const char* layer = "VK_LAYER_KHRONOS_validation";
    const char* extension = VK_EXT_DEBUG_UTILS_EXTENSION_NAME;
    const bool validate = std::ranges::any_of(layers, [&](const auto& item) { return std::string_view(item.layerName) == layer; });
    if (!validate) std::printf("without the validation layer\n");
    VkDebugUtilsMessengerCreateInfoEXT debug{};
    debug.sType = VK_STRUCTURE_TYPE_DEBUG_UTILS_MESSENGER_CREATE_INFO_EXT;
    debug.messageSeverity = VK_DEBUG_UTILS_MESSAGE_SEVERITY_WARNING_BIT_EXT | VK_DEBUG_UTILS_MESSAGE_SEVERITY_ERROR_BIT_EXT;
    debug.messageType = VK_DEBUG_UTILS_MESSAGE_TYPE_VALIDATION_BIT_EXT;
    debug.pfnUserCallback = report;
    VkApplicationInfo application{};
    application.sType = VK_STRUCTURE_TYPE_APPLICATION_INFO;
    application.apiVersion = VK_API_VERSION_1_0;
    VkInstanceCreateInfo info{};
    info.sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO;
    info.pApplicationInfo = &application;
    if (validate) {
      info.enabledLayerCount = info.enabledExtensionCount = 1;
      info.ppEnabledLayerNames = &layer;
      info.ppEnabledExtensionNames = &extension;
    }
    if (vkCreateInstance(&info, nullptr, &instance) != VK_SUCCESS) return false;
    if (validate) {
      const auto create = reinterpret_cast<PFN_vkCreateDebugUtilsMessengerEXT>(
          vkGetInstanceProcAddr(instance, "vkCreateDebugUtilsMessengerEXT"));
      require(create(instance, &debug, nullptr, &messenger));
    }
    vkEnumeratePhysicalDevices(instance, &count, nullptr);
    if (count == 0) return false;
#if defined(UWD_TEST_SANITIZED) && defined(__linux__)
    // Keeps Mesa's driver in memory until the end, where lsan.supp then recognizes its leaks.
    dlopen("libvulkan_lvp.so", RTLD_LAZY | RTLD_NOLOAD | RTLD_NODELETE);
#endif
    count = 1;
    vkEnumeratePhysicalDevices(instance, &count, &physical);
    VkPhysicalDeviceProperties properties;
    vkGetPhysicalDeviceProperties(physical, &properties);
    std::printf("%s\n", properties.deviceName);

    vkGetPhysicalDeviceQueueFamilyProperties(physical, &count, nullptr);
    std::vector<VkQueueFamilyProperties> families(count);
    vkGetPhysicalDeviceQueueFamilyProperties(physical, &count, families.data());
    const auto family = std::ranges::find_if(families, [](const auto& item) { return item.queueFlags & VK_QUEUE_GRAPHICS_BIT; });
    if (family == families.end()) return false;
    const float priority = 1;
    VkDeviceQueueCreateInfo queues{};
    queues.sType = VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO;
    queues.queueFamilyIndex = static_cast<std::uint32_t>(family - families.begin());
    queues.queueCount = 1;
    queues.pQueuePriorities = &priority;
    VkDeviceCreateInfo create{};
    create.sType = VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO;
    create.queueCreateInfoCount = 1;
    create.pQueueCreateInfos = &queues;
    require(vkCreateDevice(physical, &create, nullptr, &device));
    vkGetDeviceQueue(device, queues.queueFamilyIndex, 0, &queue);
    VkCommandPoolCreateInfo commands{};
    commands.sType = VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO;
    commands.queueFamilyIndex = queues.queueFamilyIndex;
    require(vkCreateCommandPool(device, &commands, nullptr, &pool));
    return true;
  }

  ~Gpu() {
    if (device) {
      vkDestroyCommandPool(device, pool, nullptr);
      vkDestroyDevice(device, nullptr);
    }
    if (messenger) {
      reinterpret_cast<PFN_vkDestroyDebugUtilsMessengerEXT>(
          vkGetInstanceProcAddr(instance, "vkDestroyDebugUtilsMessengerEXT"))(instance, messenger, nullptr);
    }
    if (instance) vkDestroyInstance(instance, nullptr);
  }

  VkDeviceMemory allocate(const VkMemoryRequirements& needs, VkMemoryPropertyFlags wanted) const {
    VkPhysicalDeviceMemoryProperties memory;
    vkGetPhysicalDeviceMemoryProperties(physical, &memory);
    VkMemoryAllocateInfo info{};
    info.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
    info.allocationSize = needs.size;
    while (!(needs.memoryTypeBits >> info.memoryTypeIndex & 1) ||
           (memory.memoryTypes[info.memoryTypeIndex].propertyFlags & wanted) != wanted) ++info.memoryTypeIndex;
    VkDeviceMemory result = VK_NULL_HANDLE;
    require(vkAllocateMemory(device, &info, nullptr, &result));
    return result;
  }
};

// A color image, read back after each pass. The host pass adds what a chart
// application may use: a depth attachment and four samples, resolved at the end.
class Offscreen {
public:
  Offscreen(const Gpu& gpu, VkFormat format, bool host_pass) : gpu_(gpu) {
    constexpr auto four = VK_SAMPLE_COUNT_4_BIT;
    attachments_[0] = create_image(format, VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT | VK_IMAGE_USAGE_TRANSFER_SRC_BIT, VK_IMAGE_ASPECT_COLOR_BIT);
    if (host_pass) {
      attachments_[1] = create_image(VK_FORMAT_D16_UNORM, VK_IMAGE_USAGE_DEPTH_STENCIL_ATTACHMENT_BIT, VK_IMAGE_ASPECT_DEPTH_BIT, four);
      attachments_[2] = create_image(format, VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT, VK_IMAGE_ASPECT_COLOR_BIT, four);
    }
    const std::uint32_t count = host_pass ? 3 : 1;

    std::array<VkAttachmentDescription, 3> descriptions{};
    for (auto& item : descriptions) {
      item.samples = VK_SAMPLE_COUNT_1_BIT;
      item.loadOp = VK_ATTACHMENT_LOAD_OP_CLEAR;
      item.stencilLoadOp = VK_ATTACHMENT_LOAD_OP_DONT_CARE;
      item.stencilStoreOp = VK_ATTACHMENT_STORE_OP_DONT_CARE;
      item.storeOp = VK_ATTACHMENT_STORE_OP_STORE;
    }
    descriptions[0].format = format;
    descriptions[0].finalLayout = VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL;
    descriptions[1].samples = descriptions[2].samples = four;
    descriptions[2].format = format;
    descriptions[2].finalLayout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;
    descriptions[1].format = VK_FORMAT_D16_UNORM;
    descriptions[1].finalLayout = VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL;
    const VkAttachmentReference color{0, VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL},
        sampled{2, VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL}, depth{1, VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL};
    VkSubpassDescription subpass{};
    subpass.pipelineBindPoint = VK_PIPELINE_BIND_POINT_GRAPHICS;
    subpass.colorAttachmentCount = 1;
    subpass.pColorAttachments = host_pass ? &sampled : &color;
    subpass.pResolveAttachments = host_pass ? &color : nullptr;
    subpass.pDepthStencilAttachment = host_pass ? &depth : nullptr;
    VkSubpassDependency dependency{};
    dependency.dstSubpass = VK_SUBPASS_EXTERNAL;
    dependency.srcStageMask = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT;
    dependency.dstStageMask = VK_PIPELINE_STAGE_TRANSFER_BIT;
    dependency.srcAccessMask = VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT;
    dependency.dstAccessMask = VK_ACCESS_TRANSFER_READ_BIT;
    VkRenderPassCreateInfo pass{};
    pass.sType = VK_STRUCTURE_TYPE_RENDER_PASS_CREATE_INFO;
    pass.attachmentCount = count;
    pass.pAttachments = descriptions.data();
    pass.subpassCount = pass.dependencyCount = 1;
    pass.pSubpasses = &subpass;
    pass.pDependencies = &dependency;
    require(vkCreateRenderPass(gpu.device, &pass, nullptr, &render_pass_));
    const std::array views{attachments_[0].view, attachments_[1].view, attachments_[2].view};
    VkFramebufferCreateInfo framebuffer{};
    framebuffer.sType = VK_STRUCTURE_TYPE_FRAMEBUFFER_CREATE_INFO;
    framebuffer.renderPass = render_pass_;
    framebuffer.attachmentCount = count;
    framebuffer.pAttachments = views.data();
    framebuffer.width = width;
    framebuffer.height = height;
    framebuffer.layers = 1;
    require(vkCreateFramebuffer(gpu.device, &framebuffer, nullptr, &framebuffer_));

    VkBufferCreateInfo buffer{};
    buffer.sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO;
    buffer.size = width * height * 4;
    buffer.usage = VK_BUFFER_USAGE_TRANSFER_DST_BIT;
    require(vkCreateBuffer(gpu.device, &buffer, nullptr, &readback_));
    VkMemoryRequirements needs;
    vkGetBufferMemoryRequirements(gpu.device, readback_, &needs);
    readback_memory_ = gpu.allocate(needs, VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT);
    require(vkBindBufferMemory(gpu.device, readback_, readback_memory_, 0));
  }

  ~Offscreen() {
    vkDestroyBuffer(gpu_.device, readback_, nullptr);
    vkFreeMemory(gpu_.device, readback_memory_, nullptr);
    vkDestroyFramebuffer(gpu_.device, framebuffer_, nullptr);
    vkDestroyRenderPass(gpu_.device, render_pass_, nullptr);
    for (auto& attachment : attachments_) {
      vkDestroyImageView(gpu_.device, attachment.view, nullptr);
      vkDestroyImage(gpu_.device, attachment.image, nullptr);
      vkFreeMemory(gpu_.device, attachment.memory, nullptr);
    }
  }
  Offscreen(const Offscreen&) = delete;
  Offscreen& operator=(const Offscreen&) = delete;

  VkRenderPass render_pass() const { return render_pass_; }

  std::vector<std::uint8_t> render(uwd::VulkanRenderer& renderer, std::uint32_t frame, const uwd::DrawList& list, VkOffset2D position) const {
    VkCommandBufferAllocateInfo allocation{};
    allocation.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO;
    allocation.commandPool = gpu_.pool;
    allocation.commandBufferCount = 1;
    VkCommandBuffer commands;
    require(vkAllocateCommandBuffers(gpu_.device, &allocation, &commands));
    VkCommandBufferBeginInfo begin{};
    begin.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;
    require(vkBeginCommandBuffer(commands, &begin));
    renderer.prepare(commands, frame, list);
    std::array<VkClearValue, 3> clear{}; // A depth of zero would hide everything if it were tested.
    VkRenderPassBeginInfo pass{};
    pass.sType = VK_STRUCTURE_TYPE_RENDER_PASS_BEGIN_INFO;
    pass.renderPass = render_pass_;
    pass.framebuffer = framebuffer_;
    pass.renderArea.extent = {width, height};
    pass.clearValueCount = static_cast<std::uint32_t>(clear.size());
    pass.pClearValues = clear.data();
    vkCmdBeginRenderPass(commands, &pass, VK_SUBPASS_CONTENTS_INLINE);
    renderer.draw(commands, frame, list, position);
    vkCmdEndRenderPass(commands);
    VkBufferImageCopy copy{};
    copy.imageSubresource = {VK_IMAGE_ASPECT_COLOR_BIT, 0, 0, 1};
    copy.imageExtent = {width, height, 1};
    vkCmdCopyImageToBuffer(commands, attachments_[0].image, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL, readback_, 1, &copy);
    VkMemoryBarrier barrier{};
    barrier.sType = VK_STRUCTURE_TYPE_MEMORY_BARRIER;
    barrier.srcAccessMask = VK_ACCESS_TRANSFER_WRITE_BIT;
    barrier.dstAccessMask = VK_ACCESS_HOST_READ_BIT;
    vkCmdPipelineBarrier(commands, VK_PIPELINE_STAGE_TRANSFER_BIT, VK_PIPELINE_STAGE_HOST_BIT, 0, 1, &barrier, 0, nullptr, 0, nullptr);
    require(vkEndCommandBuffer(commands));
    VkSubmitInfo submit{};
    submit.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO;
    submit.commandBufferCount = 1;
    submit.pCommandBuffers = &commands;
    require(vkQueueSubmit(gpu_.queue, 1, &submit, VK_NULL_HANDLE));
    require(vkQueueWaitIdle(gpu_.queue));
    vkFreeCommandBuffers(gpu_.device, gpu_.pool, 1, &commands);
    std::vector<std::uint8_t> pixels(width * height * 4);
    void* mapped = nullptr;
    require(vkMapMemory(gpu_.device, readback_memory_, 0, VK_WHOLE_SIZE, 0, &mapped));
    std::memcpy(pixels.data(), mapped, pixels.size());
    vkUnmapMemory(gpu_.device, readback_memory_);
    return pixels;
  }

private:
  struct Attachment {
    VkImage image = VK_NULL_HANDLE;
    VkDeviceMemory memory = VK_NULL_HANDLE;
    VkImageView view = VK_NULL_HANDLE;
  };
  Attachment create_image(VkFormat format, VkImageUsageFlags usage, VkImageAspectFlags aspect,
                          VkSampleCountFlagBits samples = VK_SAMPLE_COUNT_1_BIT) const {
    Attachment result;
    VkImageCreateInfo image{};
    image.sType = VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO;
    image.imageType = VK_IMAGE_TYPE_2D;
    image.format = format;
    image.extent = {width, height, 1};
    image.mipLevels = image.arrayLayers = 1;
    image.samples = samples;
    image.usage = usage;
    require(vkCreateImage(gpu_.device, &image, nullptr, &result.image));
    VkMemoryRequirements needs;
    vkGetImageMemoryRequirements(gpu_.device, result.image, &needs);
    result.memory = gpu_.allocate(needs, 0);
    require(vkBindImageMemory(gpu_.device, result.image, result.memory, 0));
    VkImageViewCreateInfo view{};
    view.sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO;
    view.image = result.image;
    view.viewType = VK_IMAGE_VIEW_TYPE_2D;
    view.format = format;
    view.subresourceRange = {aspect, 0, 1, 0, 1};
    require(vkCreateImageView(gpu_.device, &view, nullptr, &result.view));
    return result;
  }

  const Gpu& gpu_;
  std::array<Attachment, 3> attachments_{};
  VkRenderPass render_pass_ = VK_NULL_HANDLE;
  VkFramebuffer framebuffer_ = VK_NULL_HANDLE;
  VkBuffer readback_ = VK_NULL_HANDLE;
  VkDeviceMemory readback_memory_ = VK_NULL_HANDLE;
};

std::vector<std::uint8_t> software(const uwd::DrawList& list) {
  std::vector<std::uint8_t> pixels(width * height * 4);
  uwd::render_software(list, uwd::default_font(), {pixels.data(), width, height, width * 4});
  return pixels;
}

struct Difference {
  int shapes = 0, text = 0; // The largest difference of a channel outside and inside glyph quads.
  int excess = 0;           // Channels beyond what the arithmetic of a conformant GPU explains.
};

// Shapes are computed in floating point. Glyphs come from an 8-bit distance
// field that a GPU may filter in fixed point, two levels off, and drawing the
// edge multiplies that by the number of pixels the field's range covers.
Difference compare_pixels(const uwd::DrawList& list, const std::vector<std::uint8_t>& gpu) {
  constexpr float shape_limit = 4, field_error = 2;
  std::vector<float> limits(width * height, shape_limit);
  for (const auto& shape : list.primitives()) {
    if (shape.kind != uwd::Primitive::glyph) continue;
    const float range = 2 * uwd::default_font().spread * (shape.a[2] - shape.a[0]) / (shape.b[2] - shape.b[0]);
    const auto pixel = [](float value, int end) { return std::clamp(static_cast<int>(std::floor(value)), 0, end); };
    for (int y = pixel(shape.a[1], height); y < pixel(shape.a[3] + 1, height); ++y)
      for (int x = pixel(shape.a[0], width); x < pixel(shape.a[2] + 1, width); ++x) {
        auto& limit = limits[static_cast<std::size_t>(y) * width + static_cast<std::size_t>(x)];
        limit = std::max(limit, shape_limit + field_error * range);
      }
  }
  const auto expected = software(list);
  Difference result;
  for (std::size_t i = 0; i < expected.size(); ++i) {
    const int gap = std::abs(gpu[i] - expected[i]);
    const float limit = limits[i / 4];
    auto& largest = limit > shape_limit ? result.text : result.shapes;
    largest = std::max(largest, gap);
    result.excess += static_cast<float>(gap) > limit;
  }
  return result;
}

void compare(const Gpu& gpu) {
  uwd::Ui ui;
  ui.set_viewport(width, height);
  auto now = uwd::ReadingClock::now();
  Demo demo(ui, now, std::chrono::sys_days(std::chrono::year(2026) / 6 / 24));

  const Offscreen host(gpu, VK_FORMAT_R8G8B8A8_UNORM, true), srgb(gpu, VK_FORMAT_R8G8B8A8_SRGB, false);
  uwd::VulkanRenderer renderer(gpu.physical, gpu.device, {host.render_pass(), 0, VK_SAMPLE_COUNT_4_BIT}, 2);
  const auto loading = renderer.memory_usage();
  std::uint32_t frame = 0;
  for (int theme = 0; theme < 3; ++theme) {
    ui.set_language(std::array{uwd::Language::en, uwd::Language::ar, uwd::Language::ja}[static_cast<std::size_t>(theme)]);
    for (const std::size_t page : {5u, 0u, 1u, 2u, 3u, 4u}) { // The checks below need the panels of the last one.
      demo.pages().set_page(page, false);
      ui.update(now += Demo::interval);
      const auto found = compare_pixels(ui.draw_list(), host.render(renderer, frame, ui.draw_list(), {}));
      std::printf("theme %d page %zu: largest difference %d in shapes, %d in text\n", theme, page, found.shapes, found.text);
      CHECK(found.excess == 0);
      frame ^= 1;
    }
    demo.next_theme();
  }
  CHECK(renderer.memory_usage() < loading + 512 * 1024); // The staging copy is gone.
  std::printf("device memory: %.0f KiB\n", static_cast<double>(renderer.memory_usage()) / 1024);

  // Partly outside the framebuffer on every side.
  const auto reference = software(ui.draw_list());
  for (const VkOffset2D offset : {VkOffset2D{-300, -200}, VkOffset2D{250, 100}}) {
    const auto moved = host.render(renderer, 0, ui.draw_list(), offset);
    std::size_t wrong = 0;
    for (int y = 0; y < static_cast<int>(height); ++y) {
      for (int x = 0; x < static_cast<int>(width); ++x) {
        const int u = x - offset.x, v = y - offset.y;
        const bool inside = u >= 0 && v >= 0 && u < static_cast<int>(width) && v < static_cast<int>(height);
        const auto at = static_cast<std::size_t>(y * static_cast<int>(width) + x) * 4;
        const int expected = inside ? reference[static_cast<std::size_t>(v * static_cast<int>(width) + u) * 4 + 1] : 0;
        wrong += std::abs(moved[at + 1] - expected) > 24;
      }
    }
    CHECK(wrong == 0);
  }

  // Opaque areas have the same colors in an sRGB target. Only blending differs.
  renderer.set_target({srgb.render_pass(), 0, VK_SAMPLE_COUNT_1_BIT, true});
  const auto encoded = srgb.render(renderer, 1, ui.draw_list(), {});
  std::size_t opaque = 0, wrong = 0;
  for (std::size_t at = 0; at < reference.size(); at += 4) {
    const auto is = [&](const std::vector<std::uint8_t>& pixels, uwd::Color color, int tolerance) {
      return std::abs(pixels[at] - color.r) <= tolerance && std::abs(pixels[at + 1] - color.g) <= tolerance &&
          std::abs(pixels[at + 2] - color.b) <= tolerance;
    };
    const auto panel = uwd::Theme::night().panel; // The theme drawn last.
    if (!is(reference, panel, 0)) continue;
    ++opaque;
    wrong += !is(encoded, panel, 1);
  }
  std::printf("sRGB target: %zu of %zu panel pixels differ\n", wrong, opaque);
  CHECK(opaque > 100000 && wrong < opaque / 1000);
}

} // namespace

int main() {
  try {
    Gpu gpu;
    if (!gpu.open()) {
      std::printf("no Vulkan device\n");
      return 77;
    }
    compare(gpu);
  } catch (const std::exception& error) {
    std::fprintf(stderr, "%s\n", error.what());
    return 1;
  }
  return test::result();
}
