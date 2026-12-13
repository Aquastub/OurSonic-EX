#pragma once
#include "world/ChunkWorld.hpp"
#include <SDL3/SDL.h>
namespace OurSonic {
struct PlayerInput { bool left=false,right=false,jump=false; };
class Player {
public:
 void reset(float x,float y);
 void update(const ChunkWorld& world,const PlayerInput& input,double dt);
 void render(SDL_Renderer* renderer,float cameraX,float cameraY,float zoom) const;
 [[nodiscard]] float x()const{return x_;}
 [[nodiscard]] float y()const{return y_;}
 [[nodiscard]] float groundSpeed()const{return groundSpeed_;}
 [[nodiscard]] bool grounded()const{return grounded_;}
private:
 float x_=64,y_=190,xSpeed_=0,ySpeed_=0,groundSpeed_=0;
 float angle_=0;
 bool grounded_=false,jumpWasDown_=false;
 static constexpr float RadiusX=9.0F,RadiusY=18.0F;
};
}
