#pragma once

#include "world/ChunkWorld.hpp"

#include <SDL3/SDL.h>

namespace OurSonic {

class Game {
public:
    bool initialize();
    void run();
    void shutdown();

private:
    void processEvents();
    void update(double deltaSeconds);
    void render();

    SDL_Window* window_ = nullptr;
    SDL_Renderer* renderer_ = nullptr;
    bool running_ = false;
    ChunkWorld world_;
    float cameraX_ = 0.0F;
    float cameraY_ = 0.0F;
    float zoom_ = 2.0F;
};

} // namespace OurSonic
