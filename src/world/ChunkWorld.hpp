#pragma once

#include "world/Chunk.hpp"

#include <memory>
#include <vector>

namespace OurSonic {

class ChunkWorld {
public:
    void clear();
    void createDemoWorld(SDL_Renderer* renderer);
    void render(SDL_Renderer* renderer, float cameraX, float cameraY,
                float zoom) const;
    [[nodiscard]] const Chunk* chunkAtWorldPosition(int x, int y) const;

private:
    std::vector<std::unique_ptr<Chunk>> chunks_;
};

} // namespace OurSonic
