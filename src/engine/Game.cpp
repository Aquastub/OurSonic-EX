#include "engine/Game.hpp"

#include <algorithm>

namespace OurSonic {

bool Game::initialize() {
    if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO | SDL_INIT_GAMEPAD)) {
        SDL_Log("SDL_Init: %s", SDL_GetError());
        return false;
    }

    if (!SDL_CreateWindowAndRenderer(
            "OurSonic EX — Chunk Edition", 960, 540, SDL_WINDOW_RESIZABLE,
            &window_, &renderer_)) {
        SDL_Log("SDL_CreateWindowAndRenderer: %s", SDL_GetError());
        SDL_Quit();
        return false;
    }

    SDL_SetRenderVSync(renderer_, 1);
    world_.createDemoWorld(renderer_);
    running_ = true;
    return true;
}

void Game::run() {
    constexpr double fixedStep = 1.0 / 60.0;
    double accumulator = 0.0;
    Uint64 previous = SDL_GetPerformanceCounter();
    const double frequency = static_cast<double>(SDL_GetPerformanceFrequency());

    while (running_) {
        const Uint64 current = SDL_GetPerformanceCounter();
        const double frameTime = std::min(
            static_cast<double>(current - previous) / frequency, 0.25);
        previous = current;
        accumulator += frameTime;

        processEvents();
        while (accumulator >= fixedStep) {
            update(fixedStep);
            accumulator -= fixedStep;
        }
        render();
    }
}

void Game::processEvents() {
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
        if (event.type == SDL_EVENT_QUIT ||
            (event.type == SDL_EVENT_KEY_DOWN &&
             event.key.key == SDLK_ESCAPE)) {
            running_ = false;
        }

        if (event.type == SDL_EVENT_MOUSE_WHEEL) {
            zoom_ = std::clamp(zoom_ + event.wheel.y * 0.15F, 0.5F, 5.0F);
        }
    }
}

void Game::update(double deltaSeconds) {
    (void)deltaSeconds;
}

void Game::render() {
    SDL_SetRenderDrawColor(renderer_, 104, 177, 232, 255);
    SDL_RenderClear(renderer_);

    world_.render(renderer_, cameraX_, cameraY_, zoom_);
    SDL_RenderPresent(renderer_);
}

void Game::shutdown() {
    world_.clear();
    if (renderer_) SDL_DestroyRenderer(renderer_);
    if (window_) SDL_DestroyWindow(window_);
    renderer_ = nullptr;
    window_ = nullptr;
    SDL_Quit();
}

} // namespace OurSonic
