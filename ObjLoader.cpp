#include "ObjLoader.hpp"
#include <fstream>
#include <sstream>
#include <iostream>
#include <unordered_map>

bool ObjLoader::loadModel(
    const std::string& filepath,
    std::vector<VulkanModel::Vertex>& outVertices,
    std::vector<uint32_t>& outIndices
) {
    std::ifstream file(filepath);
    if (!file.is_open()) {
        std::cerr << "Failed to open OBJ file: " << filepath << std::endl;
        return false;
    }

    std::vector<glm::vec3> tempPositions;
    std::vector<glm::vec2> tempUVs;
    std::vector<glm::vec3> tempNormals;

    // Hash map to track vertices we have already seen and store their index location
    std::unordered_map<VulkanModel::Vertex, uint32_t> uniqueVertices{};

    std::string line;
    while (std::getline(file, line)) {
        std::stringstream ss(line);
        std::string prefix;
        ss >> prefix;

        if (prefix == "v") {
            glm::vec3 pos;
            ss >> pos.x >> pos.y >> pos.z;
            tempPositions.push_back(pos);
        }
        else if (prefix == "vt") {
            glm::vec2 uv;
            ss >> uv.x >> uv.y;
            // Vulkan's Y texture coordinate is inverted compared to standard OBJ
            uv.y = 1.0f - uv.y;
            tempUVs.push_back(uv);
        }
        else if (prefix == "vn") {
            glm::vec3 norm;
            ss >> norm.x >> norm.y >> norm.z;
            tempNormals.push_back(norm);
        }
        else if (prefix == "f") {
            // Parses format: f v1/vt1/vn1 v2/vt2/vn2 v3/vt3/vn3
            for (int i = 0; i < 3; i++) {
                std::string vertexData;
                ss >> vertexData;

                std::stringstream vss(vertexData);
                std::string posStr, uvStr, normStr;

                std::getline(vss, posStr, '/');
                std::getline(vss, uvStr, '/');
                std::getline(vss, normStr, '/');

                VulkanModel::Vertex vertex{};

                // OBJ indexing starts at 1, so we subtract 1
                if (!posStr.empty()) {
                    vertex.position = tempPositions[std::stoi(posStr) - 1];
                }
                if (!uvStr.empty()) {
                    vertex.uv = tempUVs[std::stoi(uvStr) - 1];
                }
                if (!normStr.empty()) {
                    vertex.normal = tempNormals[std::stoi(normStr) - 1];
                }

                // Default sandy yellow/orange color for assignment matching
                vertex.color = { 0.8f, 0.7f, 0.4f };

                // Deduplication logic using our custom hash map
                if (uniqueVertices.count(vertex) == 0) {
                    uniqueVertices[vertex] = static_cast<uint32_t>(outVertices.size());
                    outVertices.push_back(vertex);
                }

                outIndices.push_back(uniqueVertices[vertex]);
            }
        }
    }

    std::cout << "Successfully loaded OBJ: " << filepath
        << " | Unique Vertices: " << outVertices.size()
        << " | Indices: " << outIndices.size() << std::endl;

    return true;
}