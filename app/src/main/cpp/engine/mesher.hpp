#pragma once
#include "world.hpp"
#include <cstdint>
#include <vector>

namespace voxel {
struct Vertex { float x, y, z; float r, g, b; };
struct Mesh { std::vector<Vertex> vertices; std::vector<std::uint32_t> indices; };
Mesh buildVisibleFaceMesh(const Chunk& chunk);
}
