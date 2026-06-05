#pragma once

//***********************************
// ObjLoader.hpp
// A simple utility class to load .obj files and convert them into VulkanModel vertices
//***********************************

#include "VulkanModel.hpp"
#include <string>
#include <vector>

class ObjLoader {
public:
    // Parses a Wavefront .obj file and populates a vector of vertices
    // Returns true if successful, false otherwise.
    static bool loadModel(const std::string& filepath, std::vector<VulkanModel::Vertex>& outVertices);
};