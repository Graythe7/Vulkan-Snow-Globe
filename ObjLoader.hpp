#pragma once

#include <string>
#include <vector>

#define GLM_ENABLE_EXPERIMENTAL
#include <glm/glm.hpp>
#include <glm/gtx/hash.hpp>

namespace rtg {

// A lightweight container matching your VulkanModel structure requirements
struct ObjModelData {
    struct Vertex {
        glm::vec3 position{};
        glm::vec3 color{1.0f, 1.0f, 1.0f}; // Default to white if missing
        glm::vec3 normal{};
        glm::vec2 uv{};

        bool operator==(const Vertex& other) const {
            return position == other.position && 
                   color == other.color && 
                   normal == other.normal && 
                   uv == other.uv;
        }
    };

    std::vector<Vertex> vertices{};
    std::vector<uint32_t> indices{};
};

class ObjLoader final{
public:
    // Parses a .obj file and populates the output vertices and indices
    static bool loadModel(const std::string& filepath, ObjModelData& outData, std::string& outError);
};

} // namespace rtg

// Custom hash function to enable fast vertex deduplication using std::unordered_map
namespace std { // Open std namespace
template <> // Uncomment template specialization
struct hash<rtg::ObjModelData::Vertex> {
    size_t operator()(const rtg::ObjModelData::Vertex& vertex) const { // Add opening brace {
        const size_t h1 = std::hash<glm::vec3>()(vertex.position);
        const size_t h2 = std::hash<glm::vec3>()(vertex.color);
        const size_t h3 = std::hash<glm::vec3>()(vertex.normal);
        const size_t h4 = std::hash<glm::vec2>()(vertex.uv);
        return ((((h1 ^ (h2 << 1)) >> 1) ^ h3) << 1) ^ h4;
    } // Add closing brace }
}; // Uncomment and close struct definition
} // Close std namespace