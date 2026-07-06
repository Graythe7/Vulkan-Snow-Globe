#include "ParticleSystem.hpp"
#include "VulkanPipeline.hpp"
#include "Buffer.hpp"

#include <glm/gtc/constants.hpp>
#include <stdexcept>
#include <cassert>
#include <array>
#include <iostream>

namespace rtg {

std::vector<VkVertexInputBindingDescription> Particle::getBindingDescriptions() {
    std::vector<VkVertexInputBindingDescription> bindingDescriptions(1);
    bindingDescriptions[0].binding = 0;
    bindingDescriptions[0].stride = sizeof(Particle);
    bindingDescriptions[0].inputRate = VK_VERTEX_INPUT_RATE_VERTEX;
    return bindingDescriptions;
}

std::vector<VkVertexInputAttributeDescription> Particle::getAttributeDescriptions() {
    std::vector<VkVertexInputAttributeDescription> attributeDescriptions(2);
    // position
    attributeDescriptions[0].binding = 0;
    attributeDescriptions[0].location = 0;
    attributeDescriptions[0].format = VK_FORMAT_R32G32B32_SFLOAT;
    attributeDescriptions[0].offset = offsetof(Particle, position);
    // color
    attributeDescriptions[1].binding = 0;
    attributeDescriptions[1].location = 1;
    attributeDescriptions[1].format = VK_FORMAT_R32G32B32A32_SFLOAT;
    attributeDescriptions[1].offset = offsetof(Particle, color);
    return attributeDescriptions;
}

ParticleSystem::ParticleSystem(VulkanDevice& targetDevice, VkRenderPass renderPass, VkDescriptorSetLayout globalSetLayout)
    : device{ targetDevice } {
    particles.resize(maxParticles);
    createVertexBuffer();
    createPipelineLayout(globalSetLayout);
    createPipeline(renderPass);
}

ParticleSystem::~ParticleSystem() {
    try {
        vkDestroyPipelineLayout(device.getDevice(), pipelineLayout, nullptr);
    }
    catch (const std::exception& e) {
        std::cerr << "Exception caught in ~ParticleSystem: " << e.what() << std::endl;
    }
    catch (...) {
        std::cerr << "Unknown exception caught in ~ParticleSystem." << std::endl;
    }
}

void ParticleSystem::createVertexBuffer() {
    vertexBuffer = std::make_unique<Buffer>(
        device,
        sizeof(Particle),
        maxParticles,
        VK_BUFFER_USAGE_VERTEX_BUFFER_BIT,
        VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT);
    vertexBuffer->map();
}

void ParticleSystem::createPipelineLayout(VkDescriptorSetLayout globalSetLayout) {
    std::vector<VkDescriptorSetLayout> descriptorSetLayouts{globalSetLayout};

    VkPipelineLayoutCreateInfo pipelineLayoutInfo{};
    pipelineLayoutInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO;
    pipelineLayoutInfo.setLayoutCount = static_cast<uint32_t>(descriptorSetLayouts.size());
    pipelineLayoutInfo.pSetLayouts = descriptorSetLayouts.data();
    pipelineLayoutInfo.pushConstantRangeCount = 0;
    pipelineLayoutInfo.pPushConstantRanges = nullptr;

    if (vkCreatePipelineLayout(device.getDevice(), &pipelineLayoutInfo, nullptr, &pipelineLayout) != VK_SUCCESS) {
        throw std::runtime_error("failed to create particle system pipeline layout!");
    }
}

void ParticleSystem::createPipeline(VkRenderPass renderPass) {
    assert(pipelineLayout != nullptr && "Cannot create ParticleSystem pipeline before pipeline layout");

    PipelineConfigInfo pipelineConfig{};
    VulkanPipeline::defaultPipelineConfigInfo(pipelineConfig);
    pipelineConfig.bindingDescriptions = Particle::getBindingDescriptions();
    pipelineConfig.attributeDescriptions = Particle::getAttributeDescriptions();
    pipelineConfig.renderPass = renderPass;
    pipelineConfig.pipelineLayout = pipelineLayout;
    pipelineConfig.inputAssemblyInfo.topology = VK_PRIMITIVE_TOPOLOGY_POINT_LIST;

    pipelineConfig.colorBlendAttachment.blendEnable = VK_TRUE;
    pipelineConfig.colorBlendAttachment.srcColorBlendFactor = VK_BLEND_FACTOR_SRC_ALPHA;
    pipelineConfig.colorBlendAttachment.dstColorBlendFactor = VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA;
    pipelineConfig.colorBlendAttachment.colorBlendOp = VK_BLEND_OP_ADD;
    pipelineConfig.colorBlendAttachment.srcAlphaBlendFactor = VK_BLEND_FACTOR_ONE;
    pipelineConfig.colorBlendAttachment.dstAlphaBlendFactor = VK_BLEND_FACTOR_ZERO;
    pipelineConfig.colorBlendAttachment.alphaBlendOp = VK_BLEND_OP_ADD;

    pipelineConfig.depthStencilInfo.depthWriteEnable = VK_FALSE;
    pipelineConfig.depthStencilInfo.depthTestEnable = VK_TRUE;

    pipeline = std::make_unique<VulkanPipeline>(
        device,
        "shaders/particle.vert.spv",
        "shaders/particle.frag.spv",
        pipelineConfig);
}

void ParticleSystem::update(float dt, WeatherType weather, const glm::vec3& cameraPosition) {
    // Update existing particles
    for (uint32_t i = 0; i < activeParticles; ) {
        particles[i].life -= dt;
        if (particles[i].life > 0.0f) {
            particles[i].position += particles[i].velocity * dt;
            // Ground at y = -20
            if (particles[i].position.y < -20.0f) {
                particles[i].life = 0.0f;
            }
            i++;
        } else {
            particles[i] = particles[activeParticles - 1];
            activeParticles--;
        }
    }

    // Emit new particles
    emitTimer += dt;
    float currentEmitRate = 0.0f;
    if (weather == WeatherType::RAIN) {
        currentEmitRate = rainEmitRate;
    } else if (weather == WeatherType::SNOW) {
        currentEmitRate = snowEmitRate;
    }

    if (currentEmitRate > 0.0f) {
        const int particlesToEmit = static_cast<int>(emitTimer * currentEmitRate);
        if (particlesToEmit > 0) {
            emitTimer = 0.0f;
            for (int i = 0; i < particlesToEmit && activeParticles < maxParticles; ++i) {
                Particle& p = particles[activeParticles];
                
                const float x = (static_cast<float>(rand()) / RAND_MAX - 0.5f) * emitAreaSize;
                const float z = (static_cast<float>(rand()) / RAND_MAX - 0.5f) * emitAreaSize;
                p.position = cameraPosition + glm::vec3(x, 60.0f, z);
                p.life = 4.0f;

                if (weather == WeatherType::RAIN) {
                    p.velocity = glm::vec3(0.0f, -60.0f, 0.0f);
                    p.color = glm::vec4(0.6f, 0.7f, 1.0f, 0.4f);
                } else { // SNOW
                    p.velocity = glm::vec3(
                        (static_cast<float>(rand()) / RAND_MAX - 0.5f) * 10.f,
                        -15.0f,
                        (static_cast<float>(rand()) / RAND_MAX - 0.5f) * 10.f);
                    p.color = glm::vec4(1.0f, 1.0f, 1.0f, 0.7f);
                }
                activeParticles++;
            }
        }
    }

    // Update vertex buffer
    if (activeParticles > 0) {
        vertexBuffer->writeToBuffer(particles.data(), activeParticles * sizeof(Particle));
        vertexBuffer->flush();
    }
}

void ParticleSystem::render(FrameInfo& frameInfo) const {
    if (activeParticles == 0) {
        return;
    }

    pipeline->bind(frameInfo.commandBuffer);

    vkCmdBindDescriptorSets(
        frameInfo.commandBuffer,
        VK_PIPELINE_BIND_POINT_GRAPHICS,
        pipelineLayout,
        0, 1,
        &frameInfo.globalDescriptorSet,
        0, nullptr);

    VkBuffer buffers[] = {vertexBuffer->getBuffer()};
    VkDeviceSize offsets[] = {0};
    vkCmdBindVertexBuffers(frameInfo.commandBuffer, 0, 1, buffers, offsets);

    vkCmdDraw(frameInfo.commandBuffer, activeParticles, 1, 0, 0);
}

void ParticleSystem::emitFire(const glm::vec3& position, float radius, int count) {
    if (activeParticles + count > maxParticles) {
        count = maxParticles - activeParticles;
    }

    for (int i = 0; i < count; ++i) {
        Particle& p = particles[activeParticles];

        const float x_offset = (static_cast<float>(rand()) / RAND_MAX - 0.5f) * radius;
        const float y_offset = (static_cast<float>(rand()) / RAND_MAX) * radius * 1.5f;
        const float z_offset = (static_cast<float>(rand()) / RAND_MAX - 0.5f) * radius;

        p.position = position + glm::vec3(x_offset, y_offset, z_offset);
        p.life = 0.4f + (static_cast<float>(rand()) / RAND_MAX) * 0.4f; // 0.4 to 0.8 seconds
        p.velocity = glm::vec3(0.0f, 8.0f, 0.0f); // Upwards

        // Mix of red, orange, yellow for fire/smoke
        if (rand() % 3 == 0) {
            p.color = glm::vec4(0.2f, 0.2f, 0.2f, 0.5f); // Smoke
        } else if (rand() % 2 == 0) {
            p.color = glm::vec4(1.0f, 0.2f, 0.0f, 0.8f); // Orange/Red
        } else {
            p.color = glm::vec4(1.0f, 0.8f, 0.0f, 0.7f); // Yellow
        }
        activeParticles++;
    }
}

} // namespace rtg