#include "world/ChunkWorld.hpp"

#include <algorithm>
#include <cmath>

namespace OurSonic {

void ChunkWorld::clear() {
    chunks_.clear();
}

void ChunkWorld::createDemoWorld(SDL_Renderer* renderer) {
    clear();

    // A small continuous pixel terrain demonstrates the chunk pipeline.
    // Each chunk owns its own pixel/collision arrays; boundaries do not
    // introduce a separate tile grid or tile identifiers.
    for (int chunkY = 0; chunkY < 2; ++chunkY) {
        for (int chunkX = 0; chunkX < 4; ++chunkX) {
            auto chunk = std::make_unique<Chunk>(
                chunkX * Chunk::Width, chunkY * Chunk::Height);

            for (int y = 0; y < Chunk::Height; ++y) {
                for (int x = 0; x < Chunk::Width; ++x) {
                    const int worldX = chunkX * Chunk::Width + x;
                    const int worldY = chunkY * Chunk::Height + y;
                    const int surface = 230 + static_cast<int>(
                        22.0 * std::sin(worldX * 0.018));

                    if (worldY >= surface) {
                        const bool top = worldY < surface + 5;
                        chunk->setPixel(x, y,
                            top ? 74 : 42, top ? 190 : 116,
                            top ? 92 : 64, 255);
                        chunk->setCollision(x, y, true, 0);
                    } else if (worldY > surface - 3) {
                        chunk->setPixel(x, y, 65, 166, 235, 255);
                    }
                }
            }

            chunk->upload(renderer);
            chunks_.push_back(std::move(chunk));
        }
    }
}

void ChunkWorld::render(SDL_Renderer* renderer, float cameraX,
                        float cameraY, float zoom) const {
    for (const auto& chunk : chunks_) {
        chunk->render(renderer, cameraX, cameraY, zoom);
    }
}

const Chunk* ChunkWorld::chunkAtWorldPosition(int x, int y) const {
    const int chunkX = static_cast<int>(std::floor(
        static_cast<double>(x) / Chunk::Width)) * Chunk::Width;
    const int chunkY = static_cast<int>(std::floor(
        static_cast<double>(y) / Chunk::Height)) * Chunk::Height;

    for (const auto& chunk : chunks_) {
        if (chunk->worldX() == chunkX && chunk->worldY() == chunkY) {
            return chunk.get();
        }
    }
    return nullptr;
}

} // namespace OurSonic
