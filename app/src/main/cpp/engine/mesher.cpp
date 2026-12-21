#include "mesher.hpp"
#include <algorithm>

namespace voxel {
static constexpr int dirs[6][3] = {
    {1,0,0}, {-1,0,0}, {0,1,0}, {0,-1,0}, {0,0,1}, {0,0,-1}
};
static constexpr float shade[6] = {0.82f, 0.68f, 1.0f, 0.52f, 0.78f, 0.72f};

Mesh buildVisibleFaceMesh(const Chunk& chunk) {
    Mesh mesh;
    for (int y = 0; y < kChunkHeight; ++y) {
        for (int z = 0; z < kChunkSize; ++z) {
            for (int x = 0; x < kChunkSize; ++x) {
                const Block block = chunk.get(x, y, z);
                if (block == Block::Air) continue;

                float baseR = 0.42f, baseG = 0.42f, baseB = 0.45f;
                if (block == Block::Grass) { baseR = 0.25f; baseG = 0.62f; baseB = 0.20f; }
                if (block == Block::Dirt) { baseR = 0.42f; baseG = 0.27f; baseB = 0.13f; }
                if (block == Block::Sand) { baseR = 0.76f; baseG = 0.69f; baseB = 0.43f; }

                for (int face = 0; face < 6; ++face) {
                    const int nx = x + dirs[face][0];
                    const int ny = y + dirs[face][1];
                    const int nz = z + dirs[face][2];
                    if (chunk.get(nx, ny, nz) != Block::Air) continue;

                    const float x0 = static_cast<float>(x), x1 = x0 + 1.0f;
                    const float y0 = static_cast<float>(y), y1 = y0 + 1.0f;
                    const float z0 = static_cast<float>(z), z1 = z0 + 1.0f;
                    float p[4][3];

                    switch (face) {
                        case 0: { float q[4][3] = {{x1,y0,z0},{x1,y1,z0},{x1,y1,z1},{x1,y0,z1}}; std::copy(&q[0][0], &q[0][0] + 12, &p[0][0]); break; }
                        case 1: { float q[4][3] = {{x0,y0,z1},{x0,y1,z1},{x0,y1,z0},{x0,y0,z0}}; std::copy(&q[0][0], &q[0][0] + 12, &p[0][0]); break; }
                        case 2: { float q[4][3] = {{x0,y1,z0},{x0,y1,z1},{x1,y1,z1},{x1,y1,z0}}; std::copy(&q[0][0], &q[0][0] + 12, &p[0][0]); break; }
                        case 3: { float q[4][3] = {{x0,y0,z1},{x0,y0,z0},{x1,y0,z0},{x1,y0,z1}}; std::copy(&q[0][0], &q[0][0] + 12, &p[0][0]); break; }
                        case 4: { float q[4][3] = {{x1,y0,z1},{x1,y1,z1},{x0,y1,z1},{x0,y0,z1}}; std::copy(&q[0][0], &q[0][0] + 12, &p[0][0]); break; }
                        default: { float q[4][3] = {{x0,y0,z0},{x0,y1,z0},{x1,y1,z0},{x1,y0,z0}}; std::copy(&q[0][0], &q[0][0] + 12, &p[0][0]); break; }
                    }

                    const auto start = static_cast<std::uint32_t>(mesh.vertices.size());
                    for (auto& vertex : p) {
                        mesh.vertices.push_back({
                            vertex[0], vertex[1], vertex[2],
                            baseR * shade[face], baseG * shade[face], baseB * shade[face]
                        });
                    }
                    mesh.indices.insert(mesh.indices.end(), {
                        start, start + 1, start + 2, start, start + 2, start + 3
                    });
                }
            }
        }
    }
    return mesh;
}
}
