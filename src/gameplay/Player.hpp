#pragma once
#include "world/ChunkWorld.hpp"
#include "gameplay/PhysicsProfile.hpp"
#include <SDL3/SDL.h>
#include <array>
#include <cstdint>
namespace OurSonic {
enum class RotationMode : std::uint8_t { Floor, LeftWall, Ceiling, RightWall };
struct PlayerInput { bool left=false,right=false,down=false,jump=false,underwater=false; };
struct SensorHit { int x=0,y=0,distance=-1;std::uint8_t angle=0;bool hit=false; };
class Player {
public:
 void reset(float x,float y);
 void update(const ChunkWorld& world,const PlayerInput& input,double dt);
 void render(SDL_Renderer* renderer,float cameraX,float cameraY,float zoom) const;
 [[nodiscard]] float x()const{return x_;}
 [[nodiscard]] float y()const{return y_;}
 [[nodiscard]] float groundSpeed()const{return groundSpeed_;}
 [[nodiscard]] bool grounded()const{return grounded_;}
 [[nodiscard]] bool rolling()const{return rolling_;}
 [[nodiscard]] bool spinDashing()const{return spinDashCharging_;}
 [[nodiscard]] std::uint8_t angle()const{return static_cast<std::uint8_t>(angle_);}
 [[nodiscard]] RotationMode mode()const{return mode_;}
 [[nodiscard]] const std::array<SensorHit,8>& sensors()const{return sensors_;}
private:
 float x_=64,y_=190,xSpeed_=0,ySpeed_=0,groundSpeed_=0;
 float angle_=255.0F,spinDashCharge_=0;
 bool grounded_=false,jumpWasDown_=false,rolling_=false,spinDashCharging_=false,facingRight_=true;
 RotationMode mode_=RotationMode::Floor;
 std::array<SensorHit,8> sensors_{};
 static constexpr float RadiusX=9.0F,RadiusY=18.0F;
};
}
