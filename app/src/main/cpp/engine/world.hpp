#pragma once
#include <array>
#include <cstdint>

namespace voxel {
constexpr int kChunkSize = 16;
constexpr int kChunkHeight = 64;

enum class Block : std::uint8_t {
    Air = 0, Grass = 1, Dirt = 2, Stone = 3,
    Sand = 4, Water = 5, Wood = 6, Leaves = 7
};

struct Chunk {
    std::array<Block, kChunkSize * kChunkHeight * kChunkSize> blocks{};
    Block get(int x, int y, int z) const;
    void set(int x, int y, int z, Block block);
};

class World {
public:
    explicit World(std::uint32_t seed);
    Chunk generateChunk(int chunkX, int chunkZ) const;
    std::uint32_t seed() const { return seed_; }

private:
    std::uint32_t seed_;
    int heightAt(int worldX, int worldZ) const;
};
}
