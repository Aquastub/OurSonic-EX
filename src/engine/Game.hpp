#pragma once
#include "world/ChunkWorld.hpp"
#include "gameplay/Player.hpp"
#include <SDL3/SDL.h>
#include <string>
#include <unordered_map>
namespace OurSonic {
class Game {
public: bool initialize();void run();void shutdown();
private:
 void processEvents();void update(double);void render();void renderTouchControls();void editAtScreen(float,float);
 SDL_Window* window_=nullptr;SDL_Renderer* renderer_=nullptr;bool running_=false;ChunkWorld world_;Player player_;bool playMode_=false;
 float cameraX_=0,cameraY_=0,zoom_=2;
 enum class Tool{Paint,Collision,Angle};Tool tool_=Tool::Paint;
 std::string projectPath_="level.oscn";
 std::unordered_map<SDL_FingerID,SDL_FPoint> activeTouches_;
};
}
