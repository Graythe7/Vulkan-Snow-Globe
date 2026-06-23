#include "Descriptors.hpp"
#include <cassert>
#include <stdexcept>

namespace rtg {

    // *************** Descriptor Set Layout Builder *********************
    DescriptorSetLayout::Builder& DescriptorSetLayout::Builder::addBinding(
        uint32_t binding,
        VkDescriptorType descriptorType,
        VkShaderStageFlags stageFlags,
        uint32_t count) {
        if (m_bindings.count(binding) != 0) {
            assert(false && "Binding already in use");
        }
        VkDescriptorSetLayoutBinding layoutBinding{};
        layoutBinding.binding = binding;
        layoutBinding.descriptorType = descriptorType;
        layoutBinding.descriptorCount = count;
        layoutBinding.stageFlags = stageFlags;
        m_bindings[binding] = layoutBinding;
        return *this;
    }

    std::unique_ptr<DescriptorSetLayout> DescriptorSetLayout::Builder::build() const {
        return std::make_unique<DescriptorSetLayout>(m_device, m_bindings);
    }

    // *************** Descriptor Set Layout *********************
    DescriptorSetLayout::DescriptorSetLayout(
        VulkanDevice& device, const std::unordered_map<uint32_t, VkDescriptorSetLayoutBinding>& bindings)
        : m_device{ device }, m_bindings{ bindings } {
        std::vector<VkDescriptorSetLayoutBinding> setLayoutBindings{};

        // Fixed: Added const to range variable 'kv' (CODSTA-CPP.53)
        for (const auto& kv : m_bindings) {
            setLayoutBindings.push_back(kv.second);
        }

        VkDescriptorSetLayoutCreateInfo layoutInfo{};
        layoutInfo.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO;
        layoutInfo.bindingCount = static_cast<uint32_t>(setLayoutBindings.size());
        layoutInfo.pBindings = setLayoutBindings.data();

        if (vkCreateDescriptorSetLayout(
            m_device.getDevice(),
            &layoutInfo,
            nullptr,
            &m_descriptorSetLayout) != VK_SUCCESS) {
            throw std::runtime_error("failed to create descriptor set layout!");
        }
    }

    DescriptorSetLayout::~DescriptorSetLayout() noexcept {
        try {
            vkDestroyDescriptorSetLayout(m_device.getDevice(), m_descriptorSetLayout, nullptr);
        }
        catch (...) {
            // Suppress any potential exceptions to remain exception-safe in destructor
        }
    }

    // *************** Descriptor Pool Builder *********************
    DescriptorPool::Builder& DescriptorPool::Builder::addPoolSize(
        VkDescriptorType descriptorType, uint32_t count) {
        m_poolSizes.push_back({ descriptorType, count });
        return *this;
    }

    DescriptorPool::Builder& DescriptorPool::Builder::setPoolFlags(
        VkDescriptorPoolCreateFlags flags) {
        m_poolFlags = flags;
        return *this;
    }

    DescriptorPool::Builder& DescriptorPool::Builder::setMaxSets(uint32_t count) {
        m_maxSets = count;
        return *this;
    }

    std::unique_ptr<DescriptorPool> DescriptorPool::Builder::build() const {
        return std::make_unique<DescriptorPool>(m_device, m_maxSets, m_poolFlags, m_poolSizes);
    }

    // *************** Descriptor Pool *********************
    DescriptorPool::DescriptorPool(
        VulkanDevice& device,
        uint32_t maxSets,
        VkDescriptorPoolCreateFlags poolFlags,
        const std::vector<VkDescriptorPoolSize>& poolSizes)
        : m_device{ device } {

        VkDescriptorPoolCreateInfo poolInfo{};
        poolInfo.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO;
        poolInfo.poolSizeCount = static_cast<uint32_t>(poolSizes.size());
        poolInfo.pPoolSizes = poolSizes.data();
        poolInfo.maxSets = maxSets;
        poolInfo.flags = poolFlags;

        if (vkCreateDescriptorPool(m_device.getDevice(), &poolInfo, nullptr, &m_descriptorPool) != VK_SUCCESS) {
            throw std::runtime_error("failed to create descriptor pool!");
        }
    }

    DescriptorPool::~DescriptorPool() noexcept {
        try {
            vkDestroyDescriptorPool(m_device.getDevice(), m_descriptorPool, nullptr);
        }
        catch (...) {
            // Suppress any potential exceptions to remain exception-safe in destructor
        }
    }

    bool DescriptorPool::allocateDescriptor(
        const VkDescriptorSetLayout descriptorSetLayout, VkDescriptorSet& descriptor) const {

        VkDescriptorSetAllocateInfo allocInfo{};
        allocInfo.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO;
        allocInfo.descriptorPool = m_descriptorPool;
        allocInfo.descriptorSetCount = 1;
        allocInfo.pSetLayouts = &descriptorSetLayout;

        if (vkAllocateDescriptorSets(m_device.getDevice(), &allocInfo, &descriptor) != VK_SUCCESS) {
            return false;
        }
        return true;
    }

    void DescriptorPool::freeDescriptors(std::vector<VkDescriptorSet>& descriptors) const {
        vkFreeDescriptorSets(
            m_device.getDevice(),
            m_descriptorPool,
            static_cast<uint32_t>(descriptors.size()),
            descriptors.data());
    }

    void DescriptorPool::resetPool() {
        vkResetDescriptorPool(m_device.getDevice(), m_descriptorPool, 0);
    }

    // *************** Descriptor Writer *********************
    DescriptorWriter::DescriptorWriter(DescriptorSetLayout& setLayout, DescriptorPool& pool)
        : m_setLayout{ setLayout }, m_pool{ pool } {
    }

    DescriptorWriter& DescriptorWriter::writeBuffer(
        uint32_t binding, const VkDescriptorBufferInfo* bufferInfo) {

        // Extracted lookups to cleanly check assertions without C-style casts firing inside macro expansions
        if (m_setLayout.m_bindings.count(binding) != 1) {
            assert(false && "Layout does not contain specified binding");
        }

        // Fixed: Declared local reference 'bindingDescription' as const (CODSTA-CPP.53)
        const auto& bindingDescription = m_setLayout.m_bindings[binding];

        if (bindingDescription.descriptorCount != 1) {
            assert(false && "Binding single descriptor info, but binding expects multiple");
        }

        VkWriteDescriptorSet write{};
        write.sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET;
        write.descriptorType = bindingDescription.descriptorType;
        write.dstBinding = binding;
        write.pBufferInfo = bufferInfo;
        write.descriptorCount = 1;

        m_writes.push_back(write);
        return *this;
    }

    DescriptorWriter& DescriptorWriter::writeImage(
        uint32_t binding, const VkDescriptorImageInfo* imageInfo) {

        if (m_setLayout.m_bindings.count(binding) != 1) {
            assert(false && "Layout does not contain specified binding");
        }

        // Fixed: Declared local reference 'bindingDescription' as const (CODSTA-CPP.53)
        const auto& bindingDescription = m_setLayout.m_bindings[binding];

        if (bindingDescription.descriptorCount != 1) {
            assert(false && "Binding single descriptor info, but binding expects multiple");
        }

        VkWriteDescriptorSet write{};
        write.sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET;
        write.descriptorType = bindingDescription.descriptorType;
        write.dstBinding = binding;
        write.pImageInfo = imageInfo;
        write.descriptorCount = 1;

        m_writes.push_back(write);
        return *this;
    }

    bool DescriptorWriter::build(VkDescriptorSet& set) {
        // Fixed: Declared local variable 'success' as const (CODSTA-CPP.53)
        const bool success = m_pool.allocateDescriptor(m_setLayout.getDescriptorSetLayout(), set);
        if (!success) {
            return false;
        }
        overwrite(set);
        return true;
    }

    void DescriptorWriter::overwrite(const VkDescriptorSet& set) {
        for (auto& write : m_writes) {
            write.dstSet = set;
        }
        vkUpdateDescriptorSets(
            m_pool.m_device.getDevice(),
            static_cast<uint32_t>(m_writes.size()),
            m_writes.data(),
            0,
            nullptr);
    }
} // namespace rtg