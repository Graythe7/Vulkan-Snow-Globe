#pragma once

//***********************************
// VulkanPipeline.hpp
// A class to encapsulate Vulkan Graphics Pipeline setup and management
// Handles shader module creation, pipeline configuration, and binding
//***********************************

//#include "VulkanDevice.hpp"

#include <string>
#include <vector>

namespace rtg {

// Used to decouple the pipeline setup from the swapchain and easily configure different pipelines.
// struct PipelineConfigInfo {
//     VkPipelineViewportStateCreateInfo viewportInfo{};
//     VkPipelineInputAssemblyStateCreateInfo inputAssemblyInfo{};
//     VkPipelineRasterizationStateCreateInfo rasterizationInfo{};
//     VkPipelineMultisampleStateCreateInfo multisampleInfo{};
//     VkPipelineColorBlendAttachmentState colorBlendAttachment{};
//     VkPipelineColorBlendStateCreateInfo colorBlendInfo{};
//     VkPipelineDepthStencilStateCreateInfo depthStencilInfo{};
    
//     std::vector<VkDynamicState> dynamicStateEnables;
//     VkPipelineDynamicStateCreateInfo dynamicStateInfo{};
    
//     VkPipelineLayout pipelineLayout = nullptr;
//     VkRenderPass renderPass = nullptr;
//     uint32_t subpass = 0;
// };

class VulkanPipeline {
public:
    VulkanPipeline(
        //VulkanDevice& device,
        const std::string& vertFilepath,
        const std::string& fragFilepath
        //const PipelineConfigInfo& configInfo
        );
    
    //~VulkanPipeline();

    // Prevent copying (Safety / Resource Semantics)
    // VulkanPipeline(const VulkanPipeline&) = delete;
    // VulkanPipeline& operator=(const VulkanPipeline&) = delete;

    // Binds the pipeline for use in a command buffer
    // void bind(VkCommandBuffer commandBuffer);

    // Static helper function to pre-populate common pipeline configurations
    // static void defaultPipelineConfigInfo(PipelineConfigInfo& configInfo);

private:
    static std::vector<char> readFile(const std::string& filepath);
    // void createGraphicsPipeline(const std::string& vertFilepath, const std::string& fragFilepath, const PipelineConfigInfo& configInfo);
    // void createShaderModule(const std::vector<char>& code, VkShaderModule* shaderModule);

    //VulkanDevice& device;
    //VkPipeline graphicsPipeline;
    //VkShaderModule vertShaderModule;
    //VkShaderModule fragShaderModule;
    void createGraphicsPipeline(const std::string& vertFilepath, const std::string& fragFilepath);
};
} // namespace rtg
