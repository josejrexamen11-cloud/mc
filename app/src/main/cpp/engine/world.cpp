#include "world.hpp"
#include <algorithm>
#include <cmath>

namespace voxel {
static std::uint32_t hash2(int x, int z, std::uint32_t seed) {
    std::uint32_t h = seed
        ^ (static_cast<std::uint32_t>(x) * 0x8da6b343u)
        ^ (static_cast<std::uint32_t>(z) * 0xd8163841u);
    h ^= h >> 13;
    h *= 0x85ebca6bu;
    h ^= h >> 16;
    return h;
}

Block Chunk::get(int x, int y, int z) const {
    if (x < 0 || x >= kChunkSize || y < 0 || y >= kChunkHeight ||
        z < 0 || z >= kChunkSize) return Block::Air;
    return blocks[static_cast<std::size_t>((y * kChunkSize + z) * kChunkSize + x)];
}

void Chunk::set(int x, int y, int z, Block block) {
    if (x < 0 || x >= kChunkSize || y < 0 || y >= kChunkHeight ||
        z < 0 || z >= kChunkSize) return;
    blocks[static_cast<std::size_t>((y * kChunkSize + z) * kChunkSize + x)] = block;
}

World::World(std::uint32_t seed) : seed_(seed) {}

int World::heightAt(int x, int z) const {
    const float broad = std::sin(x * 0.035f) * 4.0f + std::cos(z * 0.031f) * 4.0f;
    const float detail = std::sin((x + z) * 0.11f) * 1.5f + std::cos((x - z) * 0.09f);
    const float noise = (static_cast<float>(hash2(x / 3, z / 3, seed_) & 1023u) / 1023.0f - 0.5f) * 2.0f;
    return std::clamp(static_cast<int>(25 + broad + detail + noise), 4, kChunkHeight - 5);
}

Chunk World::generateChunk(int chunkX, int chunkZ) const {
    Chunk out;
    for (int z = 0; z < kChunkSize; ++z) {
        for (int x = 0; x < kChunkSize; ++x) {
            const int worldX = chunkX * kChunkSize + x;
            const int worldZ = chunkZ * kChunkSize + z;
            const int height = heightAt(worldX, worldZ);
            for (int y = 0; y <= height; ++y) {
                Block block = Block::Stone;
                if (y == height) block = (height < 20 ? Block::Sand : Block::Grass);
                else if (y >= height - 3) block = (height < 20 ? Block::Sand : Block::Dirt);
                out.set(x, y, z, block);
            }
        }
    }
    return out;
}
}
