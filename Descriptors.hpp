#pragma once 

#include "VulkanDevice.hpp"

#include <memory>
#include <unordered_map>
#include <vector>
#include <optional>

namespace rtg {

    class DescriptorWriter; // Forward declaration

    class DescriptorSetLayout final {
    public:
        class Builder final {
        public:
            explicit Builder(VulkanDevice& device) : m_device{ device } {}

            // Fixed: Explicitly deleted copy operations to satisfy OOP.27
            Builder(const Builder&) = delete;
            Builder& operator=(const Builder&) = delete;

            Builder& addBinding(
                uint32_t binding,
                VkDescriptorType descriptorType,
                VkShaderStageFlags stageFlags,
                uint32_t count = 1);
            std::unique_ptr<DescriptorSetLayout> build() const;

        private:
            VulkanDevice& m_device;
            std::unordered_map<uint32_t, VkDescriptorSetLayoutBinding> m_bindings{};
        };

        DescriptorSetLayout(
            VulkanDevice& vulkanDevice, const std::unordered_map<uint32_t, VkDescriptorSetLayoutBinding>& m_bindings);
        ~DescriptorSetLayout() noexcept;
        DescriptorSetLayout(const DescriptorSetLayout&) = delete;
        DescriptorSetLayout& operator=(const DescriptorSetLayout&) = delete;

        VkDescriptorSetLayout getDescriptorSetLayout() const { return m_descriptorSetLayout; }

        // Fixed: Public lookup helper replaces the friend mechanism (OOP.11)
        std::optional<VkDescriptorSetLayoutBinding> getBinding(uint32_t binding) const;

    private:
        VulkanDevice& m_device;
        VkDescriptorSetLayout m_descriptorSetLayout;
        std::unordered_map<uint32_t, VkDescriptorSetLayoutBinding> m_bindings;
    };

    class DescriptorPool final {
    public:
        class Builder final {
        public:
            explicit Builder(VulkanDevice& device) : m_device{ device } {}

            Builder(const Builder&) = delete;
            Builder& operator=(const Builder&) = delete;

            Builder& addPoolSize(VkDescriptorType descriptorType, uint32_t count);
            Builder& setPoolFlags(VkDescriptorPoolCreateFlags flags);
            Builder& setMaxSets(uint32_t count);
            std::unique_ptr<DescriptorPool> build() const;
        private:
            VulkanDevice& m_device;
            std::vector<VkDescriptorPoolSize> m_poolSizes{};
            uint32_t m_maxSets = 1000;
            VkDescriptorPoolCreateFlags m_poolFlags = 0;
        };

        DescriptorPool(
            VulkanDevice& device,
            uint32_t maxSets,
            VkDescriptorPoolCreateFlags poolFlags,
            const std::vector<VkDescriptorPoolSize>& poolSizes);
        ~DescriptorPool() noexcept;
        DescriptorPool(const DescriptorPool&) = delete;
        DescriptorPool& operator=(const DescriptorPool&) = delete;

        bool allocateDescriptor(
            const VkDescriptorSetLayout descriptorSetLayout, VkDescriptorSet& descriptor) const;

        void freeDescriptors(std::vector<VkDescriptorSet>& descriptors) const;

        // Fixed: Declared as const to satisfy CODSTA-CPP.54
        void resetPool() const;

        const VulkanDevice& getDevice() const { return m_device; }

    private:
        VulkanDevice& m_device;
        VkDescriptorPool m_descriptorPool;
    };

    class DescriptorWriter final {
    public:
        DescriptorWriter(DescriptorSetLayout& setLayout, DescriptorPool& pool);

        DescriptorWriter(const DescriptorWriter&) = delete;
        DescriptorWriter& operator=(const DescriptorWriter&) = delete;

        DescriptorWriter& writeBuffer(uint32_t binding, const VkDescriptorBufferInfo* bufferInfo);
        DescriptorWriter& writeImage(uint32_t binding, const VkDescriptorImageInfo* imageInfo);

        bool build(VkDescriptorSet& set);
        void overwrite(const VkDescriptorSet& set);

    private:
        DescriptorSetLayout& m_setLayout;
        DescriptorPool& m_pool;
        std::vector<VkWriteDescriptorSet> m_writes;
    };

} // namespace rtg