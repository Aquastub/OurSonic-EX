#include "engine/Game.hpp"

#include <algorithm>

namespace OurSonic {

bool Game::initialize() {
    if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO | SDL_INIT_GAMEPAD)) {
        SDL_Log("SDL_Init: %s", SDL_GetError());
        return false;
    }

    if (!SDL_CreateWindowAndRenderer(
            "OurSonic EX", 960, 540, SDL_WINDOW_RESIZABLE,
            &window_, &renderer_)) {
        SDL_Log("SDL_CreateWindowAndRenderer: %s", SDL_GetError());
        return false;
    }

    SDL_SetRenderVSync(renderer_, 1);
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
        if (event.type == SDL_EVENT_QUIT) {
            running_ = false;
        }
        if (event.type == SDL_EVENT_KEY_DOWN &&
            event.key.key == SDLK_ESCAPE) {
            running_ = false;
        }
    }
}

void Game::update(double deltaSeconds) {
    // Simulation updates will run at a fixed 60 Hz.
    (void)deltaSeconds;
}

void Game::render() {
    SDL_SetRenderDrawColor(renderer_, 18, 22, 34, 255);
    SDL_RenderClear(renderer_);

    // The level renderer and editor viewport will be added here.
    SDL_RenderPresent(renderer_);
}

void Game::shutdown() {
    if (renderer_) SDL_DestroyRenderer(renderer_);
    if (window_) SDL_DestroyWindow(window_);
    renderer_ = nullptr;
    window_ = nullptr;
    SDL_Quit();
}

} // namespace OurSonic
