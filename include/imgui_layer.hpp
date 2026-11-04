#pragma once

#include <GLFW/glfw3.h>
#include <vulkan/vulkan.h>

class VulkanContext;
class SwapChain;

class ImGuiLayer {
public:
  ImGuiLayer(VulkanContext *context, SwapChain *swapChain, GLFWwindow *window,
             VkRenderPass renderPass, VkSampleCountFlagBits msaaSamples);
  ~ImGuiLayer();

  ImGuiLayer(const ImGuiLayer &) = delete;
  ImGuiLayer &operator=(const ImGuiLayer &) = delete;

  void beginFrame();

  void endFrame();

  void render(VkCommandBuffer commandBuffer);

  bool wantsCaptureMouse() const;
  bool wantsCaptureKeyboard() const;

private:
  VulkanContext *context_;
  SwapChain *swapChain_;
  VkRenderPass renderPass_;
  VkSampleCountFlagBits msaaSamples_;
  GLFWwindow *window_;
  VkDescriptorPool imguiPool_ = VK_NULL_HANDLE;

  void createDescriptorPool();
  void initImGui();
  void cleanup();
};
