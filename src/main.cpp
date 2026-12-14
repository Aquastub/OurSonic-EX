#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include "engine/Game.hpp"

int main(int argc, char* argv[]) {
    (void)argc;
    (void)argv;

    OurSonic::Game game;
    if (!game.initialize()) {
        SDL_Log("OurSonic EX failed to initialize: %s", SDL_GetError());
        return 1;
    }

    game.run();
    game.shutdown();
    return 0;
}
