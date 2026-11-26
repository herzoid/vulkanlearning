#include "imgui_layer.hpp"
#include "swapchain.hpp"
#include "vulkan_context.hpp"

#include <imgui.h>
#include <imgui_impl_glfw.h>
#include <imgui_impl_vulkan.h>

#include <array>
#include <stdexcept>

ImGuiLayer::ImGuiLayer(VulkanContext *context, SwapChain *swapChain,
                       GLFWwindow *window, VkRenderPass renderPass,
                       VkSampleCountFlagBits msaaSamples)
    : context_(context), swapChain_(swapChain), window_(window),
      renderPass_(renderPass), msaaSamples_(msaaSamples) {
  createDescriptorPool();
  initImGui();
}

ImGuiLayer::~ImGuiLayer() { cleanup(); }

void ImGuiLayer::createDescriptorPool() {
  std::array<VkDescriptorPoolSize, 3> poolSizes{};
  poolSizes[0].type = VK_DESCRIPTOR_TYPE_SAMPLER;
  poolSizes[0].descriptorCount = 1000; // Запас для UI

  poolSizes[1].type = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER;
  poolSizes[1].descriptorCount = 1000; // Запас для UI

  poolSizes[2].type = VK_DESCRIPTOR_TYPE_SAMPLED_IMAGE;
  poolSizes[2].descriptorCount = 1000; // Запас для UI

  VkDescriptorPoolCreateInfo poolInfo{};
  poolInfo.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO;
  poolInfo.flags = VK_DESCRIPTOR_POOL_CREATE_FREE_DESCRIPTOR_SET_BIT;
  poolInfo.poolSizeCount = static_cast<uint32_t>(poolSizes.size());
  poolInfo.pPoolSizes = poolSizes.data();
  poolInfo.maxSets = 1000;

  if (vkCreateDescriptorPool(context_->getDevice(), &poolInfo, nullptr,
                             &imguiPool_) != VK_SUCCESS) {
    throw std::runtime_error("failed to create ImGui descriptor pool!");
  }
}

void ImGuiLayer::initImGui() {
  IMGUI_CHECKVERSION();
  ImGui::CreateContext();
  ImGuiIO &io = ImGui::GetIO();
  io.ConfigFlags |=
      ImGuiConfigFlags_NavEnableKeyboard | ImGuiConfigFlags_NoMouseCursorChange;

  ImGui::StyleColorsDark();

  ImGui_ImplGlfw_InitForVulkan(window_, true);

  ImGui_ImplVulkan_InitInfo init_info = {};
  init_info.ApiVersion = VK_API_VERSION_1_0;
  init_info.Instance = context_->getInstance();
  init_info.PhysicalDevice = context_->getPhysicalDevice();
  init_info.Device = context_->getDevice();
  init_info.QueueFamily =
      context_->findQueueFamilies(context_->getPhysicalDevice())
          .graphicsFamily.value();
  init_info.Queue = context_->getGraphicsQueue();
  init_info.PipelineCache = VK_NULL_HANDLE;
  init_info.DescriptorPool = imguiPool_;

  init_info.MinImageCount = swapChain_->getImages().size();
  init_info.ImageCount = swapChain_->getImages().size();
  init_info.Allocator = nullptr;
  init_info.CheckVkResultFn = nullptr;

  init_info.UseDynamicRendering = false;

  init_info.PipelineInfoMain.RenderPass = renderPass_;
  init_info.PipelineInfoMain.Subpass = 0;
  init_info.PipelineInfoMain.MSAASamples = msaaSamples_;

  if (!ImGui_ImplVulkan_Init(&init_info)) {
    throw std::runtime_error("Failed to initialize ImGui Vulkan backend!");
  }
}

void ImGuiLayer::beginFrame() {
  ImGui_ImplVulkan_NewFrame();
  ImGui_ImplGlfw_NewFrame();
  ImGui::NewFrame();
}

void ImGuiLayer::endFrame() { ImGui::Render(); }

void ImGuiLayer::render(VkCommandBuffer commandBuffer) {
  ImGui_ImplVulkan_RenderDrawData(ImGui::GetDrawData(), commandBuffer);
}

bool ImGuiLayer::wantsCaptureMouse() const {
  return ImGui::GetIO().WantCaptureMouse;
}

bool ImGuiLayer::wantsCaptureKeyboard() const {
  return ImGui::GetIO().WantCaptureKeyboard;
}

void ImGuiLayer::cleanup() {
  ImGui_ImplVulkan_Shutdown();
  ImGui_ImplGlfw_Shutdown();
  ImGui::DestroyContext();
  vkDestroyDescriptorPool(context_->getDevice(), imguiPool_, nullptr);
}
