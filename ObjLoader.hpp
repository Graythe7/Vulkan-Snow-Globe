#pragma once

//***********************************
// ObjLoader.hpp
// A simple utility class to load .obj files and convert them into VulkanModel vertices
//***********************************

#include "VulkanModel.hpp"
#include <string>
#include <vector>
#include <functional>

// Inject custom hash function into std namespace so std::unordered_map can key off Vertex
namespace std {
    template<>
    struct hash<VulkanModel::Vertex> {
        size_t operator()(const VulkanModel::Vertex& vertex) const {
            // Combine attribute hashes using bit shifting and XOR
            size_t h1 = std::hash<float>()(vertex.position.x) ^ (std::hash<float>()(vertex.position.y) << 1) ^ (std::hash<float>()(vertex.position.z) << 2);
            size_t h2 = std::hash<float>()(vertex.color.x) ^ (std::hash<float>()(vertex.color.y) << 1) ^ (std::hash<float>()(vertex.color.z) << 2);
            size_t h3 = std::hash<float>()(vertex.normal.x) ^ (std::hash<float>()(vertex.normal.y) << 1) ^ (std::hash<float>()(vertex.normal.z) << 2);
            size_t h4 = std::hash<float>()(vertex.uv.x) ^ (std::hash<float>()(vertex.uv.y) << 1);

            return h1 ^ (h2 << 1) ^ (h3 << 2) ^ (h4 << 3);
        }
    };
}

class ObjLoader {
public:
    // Parses a Wavefront .obj file, extracting unique vertices and index layouts
    static bool loadModel(
        const std::string& filepath,
        std::vector<VulkanModel::Vertex>& outVertices,
        std::vector<uint32_t>& outIndices
    );
};