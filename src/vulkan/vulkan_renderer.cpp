// Copyright (c) 2026 Mikhail Grushinskiy

#include "uwd/vulkan_renderer.hpp"

#include <algorithm>
#include <array>
#include <cstddef>
#include <cstring>
#include <stdexcept>
#include <string>

namespace uwd {
namespace {

#include "shaders.inc"

struct PushConstants {
  float scale[2]; // Framebuffer pixels to clip space.
};

void check(VkResult result, const char* what) {
  if (result != VK_SUCCESS)
    throw std::runtime_error("uwd::VulkanRenderer: " + std::string(what) + " failed with VkResult " + std::to_string(result));
}

// Destroys a shader module once the pipeline has been built.
class ShaderModule {
public:
  template<std::size_t N>
  ShaderModule(VkDevice device, const std::uint32_t (&code)[N]) : device_(device) {
    VkShaderModuleCreateInfo info{};
    info.sType = VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO;
    info.codeSize = sizeof(code);
    info.pCode = code;
    check(vkCreateShaderModule(device, &info, nullptr, &module_), "creating a shader module");
  }
  ~ShaderModule() { vkDestroyShaderModule(device_, module_, nullptr); }
  ShaderModule(const ShaderModule&) = delete;
  ShaderModule& operator=(const ShaderModule&) = delete;
  VkShaderModule get() const { return module_; }

private:
  VkDevice device_;
  VkShaderModule module_ = VK_NULL_HANDLE;
};

} // namespace

VulkanRenderer::VulkanRenderer(VkPhysicalDevice physical_device, VkDevice device, const VulkanTarget& target,
                               std::uint32_t frames_in_flight, VkPipelineCache pipeline_cache, const FontAtlas& font)
    : physical_device_(physical_device), device_(device), pipeline_cache_(pipeline_cache), glyph_spread_(font.spread),
      frames_(std::max(1u, frames_in_flight)) {
  try {
    create_font(font);
    create_layout();
    pipeline_ = create_pipeline(target);
  } catch (...) {
    release();
    throw;
  }
}

VulkanRenderer::~VulkanRenderer() { release(); }

void VulkanRenderer::release() {
  for (auto& frame : frames_) destroy(frame.instances);
  destroy(font_staging_);
  vkDestroyPipeline(device_, pipeline_, nullptr);
  vkDestroyPipelineLayout(device_, layout_, nullptr);
  vkDestroyDescriptorPool(device_, pool_, nullptr);
  vkDestroyDescriptorSetLayout(device_, set_layout_, nullptr);
  vkDestroySampler(device_, sampler_, nullptr);
  vkDestroyImageView(device_, font_view_, nullptr);
  vkDestroyImage(device_, font_image_, nullptr);
  vkFreeMemory(device_, font_memory_, nullptr);
}

void VulkanRenderer::set_target(const VulkanTarget& target) {
  const auto next = create_pipeline(target);
  vkDestroyPipeline(device_, pipeline_, nullptr);
  pipeline_ = next;
}

VkDeviceSize VulkanRenderer::memory_usage() const {
  auto total = font_allocated_ + font_staging_.allocated;
  for (const auto& frame : frames_) total += frame.instances.allocated;
  return total;
}

std::optional<std::uint32_t> VulkanRenderer::memory_type(std::uint32_t allowed, VkMemoryPropertyFlags wanted) const {
  VkPhysicalDeviceMemoryProperties properties;
  vkGetPhysicalDeviceMemoryProperties(physical_device_, &properties);
  for (std::uint32_t i = 0; i < properties.memoryTypeCount; ++i)
    if ((allowed >> i & 1) && (properties.memoryTypes[i].propertyFlags & wanted) == wanted) return i;
  return std::nullopt;
}

VulkanRenderer::Buffer VulkanRenderer::create_buffer(VkDeviceSize size, VkBufferUsageFlags usage) const {
  Buffer buffer;
  buffer.size = size;
  try {
    VkBufferCreateInfo info{};
    info.sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO;
    info.size = size;
    info.usage = usage;
    check(vkCreateBuffer(device_, &info, nullptr, &buffer.handle), "creating a buffer");
    VkMemoryRequirements needs;
    vkGetBufferMemoryRequirements(device_, buffer.handle, &needs);
    // Every device has a type that is both visible and coherent for buffers.
    const auto type = memory_type(needs.memoryTypeBits, VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT);
    VkMemoryAllocateInfo allocation{};
    allocation.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
    allocation.allocationSize = needs.size;
    allocation.memoryTypeIndex = type.value_or(0);
    check(type ? vkAllocateMemory(device_, &allocation, nullptr, &buffer.memory) : VK_ERROR_FEATURE_NOT_PRESENT,
          "allocating buffer memory");
    buffer.allocated = needs.size;
    check(vkBindBufferMemory(device_, buffer.handle, buffer.memory, 0), "binding buffer memory");
    check(vkMapMemory(device_, buffer.memory, 0, VK_WHOLE_SIZE, 0, &buffer.mapped), "mapping buffer memory");
  } catch (...) {
    destroy(buffer);
    throw;
  }
  return buffer;
}

void VulkanRenderer::destroy(Buffer& buffer) const {
  vkDestroyBuffer(device_, buffer.handle, nullptr);
  vkFreeMemory(device_, buffer.memory, nullptr); // Also unmaps it.
  buffer = {};
}

void VulkanRenderer::create_font(const FontAtlas& font) {
  font_extent_ = {static_cast<std::uint32_t>(font.width), static_cast<std::uint32_t>(font.height), 1};
  const auto size = static_cast<VkDeviceSize>(font.width) * static_cast<VkDeviceSize>(font.height);
  font_staging_ = create_buffer(size, VK_BUFFER_USAGE_TRANSFER_SRC_BIT);
  std::memcpy(font_staging_.mapped, font.pixels, static_cast<std::size_t>(size));

  VkImageCreateInfo image{};
  image.sType = VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO;
  image.imageType = VK_IMAGE_TYPE_2D;
  image.format = VK_FORMAT_R8_UNORM;
  image.extent = font_extent_;
  image.mipLevels = image.arrayLayers = 1;
  image.samples = VK_SAMPLE_COUNT_1_BIT;
  image.tiling = VK_IMAGE_TILING_OPTIMAL;
  image.usage = VK_IMAGE_USAGE_SAMPLED_BIT | VK_IMAGE_USAGE_TRANSFER_DST_BIT;
  check(vkCreateImage(device_, &image, nullptr, &font_image_), "creating the font image");
  VkMemoryRequirements needs;
  vkGetImageMemoryRequirements(device_, font_image_, &needs);
  auto type = memory_type(needs.memoryTypeBits, VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT);
  if (!type) type = memory_type(needs.memoryTypeBits, 0);
  VkMemoryAllocateInfo allocation{};
  allocation.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
  allocation.allocationSize = needs.size;
  allocation.memoryTypeIndex = type.value_or(0);
  check(vkAllocateMemory(device_, &allocation, nullptr, &font_memory_), "allocating font memory");
  font_allocated_ = needs.size;
  check(vkBindImageMemory(device_, font_image_, font_memory_, 0), "binding font memory");

  VkImageViewCreateInfo view{};
  view.sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO;
  view.image = font_image_;
  view.viewType = VK_IMAGE_VIEW_TYPE_2D;
  view.format = image.format;
  view.subresourceRange = {VK_IMAGE_ASPECT_COLOR_BIT, 0, 1, 0, 1};
  check(vkCreateImageView(device_, &view, nullptr, &font_view_), "creating the font view");

  VkSamplerCreateInfo sampler{};
  sampler.sType = VK_STRUCTURE_TYPE_SAMPLER_CREATE_INFO;
  sampler.magFilter = sampler.minFilter = VK_FILTER_LINEAR;
  sampler.addressModeU = sampler.addressModeV = sampler.addressModeW = VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_EDGE;
  check(vkCreateSampler(device_, &sampler, nullptr, &sampler_), "creating the font sampler");
}

void VulkanRenderer::create_layout() {
  VkDescriptorSetLayoutBinding binding{};
  binding.descriptorType = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER;
  binding.descriptorCount = 1;
  binding.stageFlags = VK_SHADER_STAGE_FRAGMENT_BIT;
  binding.pImmutableSamplers = &sampler_;
  VkDescriptorSetLayoutCreateInfo set{};
  set.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO;
  set.bindingCount = 1;
  set.pBindings = &binding;
  check(vkCreateDescriptorSetLayout(device_, &set, nullptr, &set_layout_), "creating the descriptor set layout");

  const VkDescriptorPoolSize size{binding.descriptorType, 1};
  VkDescriptorPoolCreateInfo pool{};
  pool.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO;
  pool.maxSets = pool.poolSizeCount = 1;
  pool.pPoolSizes = &size;
  check(vkCreateDescriptorPool(device_, &pool, nullptr, &pool_), "creating the descriptor pool");
  VkDescriptorSetAllocateInfo allocation{};
  allocation.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO;
  allocation.descriptorPool = pool_;
  allocation.descriptorSetCount = 1;
  allocation.pSetLayouts = &set_layout_;
  check(vkAllocateDescriptorSets(device_, &allocation, &set_), "allocating the descriptor set");
  const VkDescriptorImageInfo image{VK_NULL_HANDLE, font_view_, VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL};
  VkWriteDescriptorSet write{};
  write.sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET;
  write.dstSet = set_;
  write.descriptorCount = 1;
  write.descriptorType = binding.descriptorType;
  write.pImageInfo = &image;
  vkUpdateDescriptorSets(device_, 1, &write, 0, nullptr);

  const VkPushConstantRange constants{VK_SHADER_STAGE_VERTEX_BIT, 0, sizeof(PushConstants)};
  VkPipelineLayoutCreateInfo layout{};
  layout.sType = VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO;
  layout.setLayoutCount = layout.pushConstantRangeCount = 1;
  layout.pSetLayouts = &set_layout_;
  layout.pPushConstantRanges = &constants;
  check(vkCreatePipelineLayout(device_, &layout, nullptr, &layout_), "creating the pipeline layout");
}

VkPipeline VulkanRenderer::create_pipeline(const VulkanTarget& target) const {
  const ShaderModule vertex(device_, widget_vert), fragment(device_, widget_frag);
  struct {
    VkBool32 srgb;
    float glyph_spread;
  } const constants{target.srgb ? VK_TRUE : VK_FALSE, glyph_spread_};
  const std::array<VkSpecializationMapEntry, 2> entries{{{0, 0, sizeof(VkBool32)}, {1, sizeof(VkBool32), sizeof(float)}}};
  const VkSpecializationInfo specialization{2, entries.data(), sizeof(constants), &constants};

  std::array<VkPipelineShaderStageCreateInfo, 2> stages{};
  for (auto& stage : stages) {
    stage.sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO;
    stage.pName = "main";
  }
  stages[0].stage = VK_SHADER_STAGE_VERTEX_BIT;
  stages[0].module = vertex.get();
  stages[0].pSpecializationInfo = &specialization;
  stages[1].stage = VK_SHADER_STAGE_FRAGMENT_BIT;
  stages[1].module = fragment.get();

  const VkVertexInputBindingDescription binding{0, sizeof(Primitive), VK_VERTEX_INPUT_RATE_INSTANCE};
  const std::array<VkVertexInputAttributeDescription, 5> attributes{{
      {0, 0, VK_FORMAT_R32G32B32A32_SFLOAT, offsetof(Primitive, a)},
      {1, 0, VK_FORMAT_R32G32B32A32_SFLOAT, offsetof(Primitive, b)},
      {2, 0, VK_FORMAT_R8G8B8A8_UNORM, offsetof(Primitive, fill)},
      {3, 0, VK_FORMAT_R8G8B8A8_UNORM, offsetof(Primitive, stroke)},
      {4, 0, VK_FORMAT_R32_UINT, offsetof(Primitive, kind)},
  }};
  VkPipelineVertexInputStateCreateInfo input{};
  input.sType = VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO;
  input.vertexBindingDescriptionCount = 1;
  input.pVertexBindingDescriptions = &binding;
  input.vertexAttributeDescriptionCount = static_cast<std::uint32_t>(attributes.size());
  input.pVertexAttributeDescriptions = attributes.data();
  VkPipelineInputAssemblyStateCreateInfo assembly{};
  assembly.sType = VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO;
  assembly.topology = VK_PRIMITIVE_TOPOLOGY_TRIANGLE_STRIP;
  VkPipelineViewportStateCreateInfo viewport{};
  viewport.sType = VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO;
  viewport.viewportCount = viewport.scissorCount = 1;
  VkPipelineRasterizationStateCreateInfo raster{};
  raster.sType = VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO;
  raster.polygonMode = VK_POLYGON_MODE_FILL;
  raster.cullMode = VK_CULL_MODE_NONE;
  raster.lineWidth = 1;
  VkPipelineMultisampleStateCreateInfo multisample{};
  multisample.sType = VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO;
  multisample.rasterizationSamples = target.samples;
  VkPipelineDepthStencilStateCreateInfo depth{}; // All tests off. Required when the pass has a depth attachment.
  depth.sType = VK_STRUCTURE_TYPE_PIPELINE_DEPTH_STENCIL_STATE_CREATE_INFO;
  depth.depthCompareOp = VK_COMPARE_OP_ALWAYS;
  VkPipelineColorBlendAttachmentState blend{}; // Premultiplied source over destination.
  blend.blendEnable = VK_TRUE;
  blend.srcColorBlendFactor = blend.srcAlphaBlendFactor = VK_BLEND_FACTOR_ONE;
  blend.dstColorBlendFactor = blend.dstAlphaBlendFactor = VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA;
  blend.colorWriteMask = VK_COLOR_COMPONENT_R_BIT | VK_COLOR_COMPONENT_G_BIT | VK_COLOR_COMPONENT_B_BIT | VK_COLOR_COMPONENT_A_BIT;
  VkPipelineColorBlendStateCreateInfo blending{};
  blending.sType = VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO;
  blending.attachmentCount = 1;
  blending.pAttachments = &blend;
  const std::array dynamic{VK_DYNAMIC_STATE_VIEWPORT, VK_DYNAMIC_STATE_SCISSOR};
  VkPipelineDynamicStateCreateInfo states{};
  states.sType = VK_STRUCTURE_TYPE_PIPELINE_DYNAMIC_STATE_CREATE_INFO;
  states.dynamicStateCount = static_cast<std::uint32_t>(dynamic.size());
  states.pDynamicStates = dynamic.data();

  VkGraphicsPipelineCreateInfo info{};
  info.sType = VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO;
  info.stageCount = static_cast<std::uint32_t>(stages.size());
  info.pStages = stages.data();
  info.pVertexInputState = &input;
  info.pInputAssemblyState = &assembly;
  info.pViewportState = &viewport;
  info.pRasterizationState = &raster;
  info.pMultisampleState = &multisample;
  info.pDepthStencilState = &depth;
  info.pColorBlendState = &blending;
  info.pDynamicState = &states;
  info.layout = layout_;
  info.renderPass = target.render_pass;
  info.subpass = target.subpass;
  VkPipeline pipeline = VK_NULL_HANDLE;
  check(vkCreateGraphicsPipelines(device_, pipeline_cache_, 1, &info, nullptr, &pipeline), "creating the pipeline");
  return pipeline;
}

void VulkanRenderer::upload_font(VkCommandBuffer commands) const {
  VkImageMemoryBarrier barrier{};
  barrier.sType = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER;
  barrier.dstAccessMask = VK_ACCESS_TRANSFER_WRITE_BIT;
  barrier.oldLayout = VK_IMAGE_LAYOUT_UNDEFINED;
  barrier.newLayout = VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL;
  barrier.srcQueueFamilyIndex = barrier.dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
  barrier.image = font_image_;
  barrier.subresourceRange = {VK_IMAGE_ASPECT_COLOR_BIT, 0, 1, 0, 1};
  vkCmdPipelineBarrier(commands, VK_PIPELINE_STAGE_TOP_OF_PIPE_BIT, VK_PIPELINE_STAGE_TRANSFER_BIT, 0,
                       0, nullptr, 0, nullptr, 1, &barrier);
  VkBufferImageCopy region{};
  region.imageSubresource = {VK_IMAGE_ASPECT_COLOR_BIT, 0, 0, 1};
  region.imageExtent = font_extent_;
  vkCmdCopyBufferToImage(commands, font_staging_.handle, font_image_, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, 1, &region);
  barrier.srcAccessMask = VK_ACCESS_TRANSFER_WRITE_BIT;
  barrier.dstAccessMask = VK_ACCESS_SHADER_READ_BIT;
  barrier.oldLayout = VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL;
  barrier.newLayout = VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL;
  vkCmdPipelineBarrier(commands, VK_PIPELINE_STAGE_TRANSFER_BIT, VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT, 0,
                       0, nullptr, 0, nullptr, 1, &barrier);
}

void VulkanRenderer::store(Frame& slot, const DrawList& list) const {
  if (slot.revision == list.revision() || list.primitives().empty()) return;
  const auto size = static_cast<VkDeviceSize>(list.primitives().size() * sizeof(Primitive));
  if (size > slot.instances.size) {
    destroy(slot.instances);
    slot.revision = 0;
    slot.instances = create_buffer(std::max<VkDeviceSize>(16384, size + size / 4), VK_BUFFER_USAGE_VERTEX_BUFFER_BIT);
  }
  std::memcpy(slot.instances.mapped, list.primitives().data(), static_cast<std::size_t>(size));
  slot.revision = list.revision();
}

void VulkanRenderer::prepare(VkCommandBuffer commands, std::uint32_t frame, const DrawList& list) {
  store(frames_.at(frame), list); // First, because it may throw, and the application then drops these commands.
  if (!font_frame_) {
    upload_font(commands);
    font_frame_ = frame;
  } else if (font_staging_.handle && *font_frame_ == frame) {
    destroy(font_staging_);
  }
}

void VulkanRenderer::draw(VkCommandBuffer commands, std::uint32_t frame, const DrawList& list, VkOffset2D position) const {
  const auto& slot = frames_.at(frame);
  if (list.commands().empty() || slot.revision != list.revision()) return;
  vkCmdBindPipeline(commands, VK_PIPELINE_BIND_POINT_GRAPHICS, pipeline_);
  vkCmdBindDescriptorSets(commands, VK_PIPELINE_BIND_POINT_GRAPHICS, layout_, 0, 1, &set_, 0, nullptr);
  const VkDeviceSize start = 0;
  vkCmdBindVertexBuffers(commands, 0, 1, &slot.instances.handle, &start);
  const auto width = static_cast<float>(list.width()), height = static_cast<float>(list.height());
  const VkViewport viewport{static_cast<float>(position.x), static_cast<float>(position.y), width, height, 0, 1};
  vkCmdSetViewport(commands, 0, 1, &viewport);
  const PushConstants constants{{2 / width, 2 / height}};
  vkCmdPushConstants(commands, layout_, VK_SHADER_STAGE_VERTEX_BIT, 0, sizeof(constants), &constants);
  for (const auto& command : list.commands()) {
    const auto x = position.x + command.x, y = position.y + command.y;
    const auto right = x + static_cast<std::int32_t>(command.width), bottom = y + static_cast<std::int32_t>(command.height);
    if (right <= 0 || bottom <= 0) continue;
    const VkOffset2D low{std::max(x, 0), std::max(y, 0)}; // Scissors may not start left of or above the framebuffer.
    const VkRect2D scissor{low, {static_cast<std::uint32_t>(right - low.x), static_cast<std::uint32_t>(bottom - low.y)}};
    vkCmdSetScissor(commands, 0, 1, &scissor);
    vkCmdDraw(commands, 4, command.count, 0, command.first);
  }
}

} // namespace uwd
