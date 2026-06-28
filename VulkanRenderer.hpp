#pragma once

#include "VulkanDevice.hpp"
#include "VulkanSwapchain.hpp"
#include "VulkanWindow.hpp"

#include <cassert>
#include <vector>
#include <memory>

namespace rtg {
    class VulkanRenderer final {
    public:
        VulkanRenderer(VulkanWindow& windowParam, VulkanDevice& deviceParam);
        ~VulkanRenderer();

        VulkanRenderer(const VulkanRenderer&) = delete;
        VulkanRenderer& operator=(const VulkanRenderer&) = delete;

        VkRenderPass getSwapChainRenderPass() const { return swapchain->getRenderPass(); }
        float getAspectRatio() const { return swapchain->extentAspectRatio(); }
        bool isFrameInProgress() const { return isFrameStarted; }

        VkCommandBuffer getCurrentCommandBuffer() const;

        int getFrameIndex() const;

        VkCommandBuffer beginFrame();
        void endFrame();
        void beginSwapChainRenderPass(VkCommandBuffer commandBuffer) const;
        void endSwapChainRenderPass(VkCommandBuffer commandBuffer) const;

    private:
        void createCommandBuffers();
        void freeCommandBuffers() noexcept;
        void recreateSwapchain();

        VulkanWindow& window;
        VulkanDevice& device;
        std::unique_ptr<VulkanSwapchain> swapchain;
        std::vector<VkCommandBuffer> commandBuffers;

        uint32_t currentImageIndex = 0;
        int currentFrameIndex = 0;

        bool isFrameStarted = false;
    };
}   // namespace rtg