// Copyright (c) 2026 Mikhail Grushinskiy

#pragma once

#include "uwd/draw_list.hpp"
#include "uwd/font.hpp"

#include <vulkan/vulkan.h>

#include <cstdint>
#include <optional>
#include <vector>

namespace uwd {

// Where the widgets are drawn. Pipelines depend on it.
struct VulkanTarget {
  VkRenderPass render_pass = VK_NULL_HANDLE;
  std::uint32_t subpass = 0;
  VkSampleCountFlagBits samples = VK_SAMPLE_COUNT_1_BIT;
  bool srgb = false; // The color attachment has an _SRGB format.
};

// Draws one Ui inside the application's own render pass. It needs Vulkan 1.0
// without extensions, and one draw call per scissor rectangle. Per frame:
//
//   renderer.prepare(commands, frame, ui.draw_list());        // before vkCmdBeginRenderPass
//   renderer.draw(commands, frame, ui.draw_list(), {x, y});   // inside it
//
// `frame` counts the frames in flight. As usual, its previous submission must
// have finished. Failures throw std::runtime_error.
class VulkanRenderer {
public:
  VulkanRenderer(VkPhysicalDevice physical_device, VkDevice device, const VulkanTarget& target,
                 std::uint32_t frames_in_flight, VkPipelineCache pipeline_cache = VK_NULL_HANDLE,
                 const FontAtlas& font = default_font());
  // The device must have finished with everything drawn here.
  ~VulkanRenderer();
  VulkanRenderer(const VulkanRenderer&) = delete;
  VulkanRenderer& operator=(const VulkanRenderer&) = delete;

  // Needed only for a render pass incompatible with the current one. The device must be idle.
  void set_target(const VulkanTarget& target);

  // Uploads the list when it changed, and the font with the first call. The
  // commands of that call must be submitted. If they are dropped, create a new renderer.
  void prepare(VkCommandBuffer commands, std::uint32_t frame, const DrawList& list);
  // Changes the bound pipeline, its first descriptor set and vertex buffer, the viewport and the scissor.
  void draw(VkCommandBuffer commands, std::uint32_t frame, const DrawList& list, VkOffset2D position = {}) const;

  // Device memory in use, in bytes.
  VkDeviceSize memory_usage() const;

private:
  struct Buffer {
    VkBuffer handle = VK_NULL_HANDLE;
    VkDeviceMemory memory = VK_NULL_HANDLE;
    VkDeviceSize size = 0, allocated = 0;
    void* mapped = nullptr;
  };
  struct Frame {
    Buffer instances;
    std::uint64_t revision = 0;
  };

  std::optional<std::uint32_t> memory_type(std::uint32_t allowed, VkMemoryPropertyFlags wanted) const;
  Buffer create_buffer(VkDeviceSize size, VkBufferUsageFlags usage) const;
  void destroy(Buffer& buffer) const;
  void create_font(const FontAtlas& font);
  void create_layout();
  VkPipeline create_pipeline(const VulkanTarget& target) const;
  void upload_font(VkCommandBuffer commands) const;
  void store(Frame& slot, const DrawList& list) const;
  void release();

  VkPhysicalDevice physical_device_;
  VkDevice device_;
  VkPipelineCache pipeline_cache_;
  float glyph_spread_;

  VkImage font_image_ = VK_NULL_HANDLE;
  VkDeviceMemory font_memory_ = VK_NULL_HANDLE;
  VkDeviceSize font_allocated_ = 0;
  VkExtent3D font_extent_{};
  VkImageView font_view_ = VK_NULL_HANDLE;
  VkSampler sampler_ = VK_NULL_HANDLE;
  Buffer font_staging_; // Freed when the frame that uploaded it comes round again.
  std::optional<std::uint32_t> font_frame_;

  VkDescriptorSetLayout set_layout_ = VK_NULL_HANDLE;
  VkDescriptorPool pool_ = VK_NULL_HANDLE;
  VkDescriptorSet set_ = VK_NULL_HANDLE;
  VkPipelineLayout layout_ = VK_NULL_HANDLE;
  VkPipeline pipeline_ = VK_NULL_HANDLE;
  std::vector<Frame> frames_;
};

} // namespace uwd
