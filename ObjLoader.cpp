#include "ObjLoader.hpp"

#include <array>
#include <fstream>
#include <sstream>
#include <unordered_map>
#include <iostream>
#include <algorithm>

namespace rtg {

bool ObjLoader::loadModel(const std::string& filepath, ObjModelData& outData, std::string& outError) {
    std::ifstream file(filepath);
    if (!file.is_open()) {
        outError = "Failed to open file: " + filepath;
        return false;
    }

    // Temporary vectors to store raw data parsed from the file
    std::vector<glm::vec3> rawPositions;
    std::vector<glm::vec3> rawColors;
    std::vector<glm::vec3> rawNormals;
    std::vector<glm::vec2> rawUVs;

    std::string line;
    while (std::getline(file, line)) {
        // Handle comments or empty lines
        if (line.empty() || line[0] == '#') continue;

        std::stringstream ss(line);
        std::string type;
        ss >> type;

        // Geometric Vertices: v x y z [r g b]
        if (type == "v") {
            glm::vec3 pos;
            ss >> pos.x >> pos.y >> pos.z;
            rawPositions.push_back(pos);

            // Check if vertex colors are embedded in the line
            glm::vec3 color{1.0f, 1.0f, 1.0f};
            if (ss >> color.r >> color.g >> color.b) {
                rawColors.push_back(color);
            } else {
                rawColors.push_back(glm::vec3{1.0f, 1.0f, 1.0f});
            }
        }
        // Vertex Normals: vn x y z
        else if (type == "vn") {
            glm::vec3 normal;
            ss >> normal.x >> normal.y >> normal.z;
            rawNormals.push_back(normal);
        }
        // Texture Coordinates: vt u v
        else if (type == "vt") {
            glm::vec2 uv;
            ss >> uv.x >> uv.y;
            // Invert the V coordinate if your textures are loaded upside down for Vulkan
            uv.y = 1.0f - uv.y; 
            rawUVs.push_back(uv);
        }
        // Face definitions: f v1/vt1/vn1 v2/vt2/vn2 ...
        else if (type == "f") {
            std::vector<std::string> faceTokens;
            std::string token;
            while (ss >> token) {
                faceTokens.push_back(token);
            }

            // Triangulate polygons on the fly (supports Triangles, Quads, and Fans)
            for (size_t i = 1; i < faceTokens.size() - 1; ++i) {
                // We form a triangle loop using a fan pattern: (0, i, i + 1)
                std::array<std::string, 3> cornerTokens = { faceTokens[0], faceTokens[i], faceTokens[i + 1] };

                for (int c = 0; c < 3; ++c) {
                    std::replace(cornerTokens[c].begin(), cornerTokens[c].end(), '/', ' ');
                    std::stringstream tokenStream(cornerTokens[c]);

                    int vIndex = -1, vtIndex = -1, vnIndex = -1;

                    // Handle different Wavefront OBJ face token styles:
                    // 1. v
                    // 2. v/vt
                    // 3. v/vt/vn
                    // 4. v//vn
                    tokenStream >> vIndex;
                    if (cornerTokens[c].find("  ") != std::string::npos) {
                        // Double space represents v//vn format
                        tokenStream >> vnIndex;
                    } else {
                        if (tokenStream >> vtIndex) {
                            tokenStream >> vnIndex;
                        }
                    }

                    ObjModelData::Vertex uniqueVertex{};

                    // Resolve positions (OBJ indices are 1-based, negative indices are relative)
                    if (vIndex > 0) uniqueVertex.position = rawPositions[vIndex - 1];
                    else if (vIndex < 0) uniqueVertex.position = rawPositions[rawPositions.size() + vIndex];

                    // Resolve colors
                    if (vIndex > 0 && vIndex - 1 < static_cast<int>(rawColors.size())) {
                        uniqueVertex.color = rawColors[vIndex - 1];
                    }

                    // Resolve texture coordinates
                    if (vtIndex > 0) uniqueVertex.uv = rawUVs[vtIndex - 1];
                    else if (vtIndex < 0) uniqueVertex.uv = rawUVs[rawUVs.size() + vtIndex];

                    // Resolve normals
                    if (vnIndex > 0) uniqueVertex.normal = rawNormals[vnIndex - 1];
                    else if (vnIndex < 0) uniqueVertex.normal = rawNormals[rawNormals.size() + vnIndex];

                    // Map lookup for vertex deduplication to populate index buffers cleanly
                    static std::unordered_map<ObjModelData::Vertex, uint32_t> uniqueVertices{};
                    
                    // Reset cache map per new model file load setup
                    if (outData.vertices.empty() && outData.indices.empty()) {
                        uniqueVertices.clear();
                    }

                    if (uniqueVertices.count(uniqueVertex) == 0) {
                        uniqueVertices[uniqueVertex] = static_cast<uint32_t>(outData.vertices.size());
                        outData.vertices.push_back(uniqueVertex);
                    }
                    outData.indices.push_back(uniqueVertices[uniqueVertex]);
                }
            }
        }
    }

    return true;
}

} // namespace rtg