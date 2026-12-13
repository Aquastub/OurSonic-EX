#include "gameplay/Player.hpp"
#include <algorithm>
#include <cmath>
namespace OurSonic {
namespace {
constexpr float Pi=3.14159265358979323846F;
float approach(float value,float target,float amount){if(value<target)return std::min(value+amount,target);return std::max(value-amount,target);}
}
void Player::reset(float x,float y){x_=x;y_=y;xSpeed_=ySpeed_=groundSpeed_=angle_=0;grounded_=false;jumpWasDown_=false;}
void Player::update(const ChunkWorld& world,const PlayerInput& input,double dt){
 const float frame=static_cast<float>(std::clamp(dt*60.0,0.0,2.0));
 constexpr float acceleration=0.046875F,friction=0.046875F,deceleration=0.5F,airAcceleration=0.09375F,gravity=0.21875F,jumpImpulse=6.5F,topSpeed=6.0F;
 if(grounded_){
  if(input.left==input.right)groundSpeed_=approach(groundSpeed_,0.0F,friction*frame);
  else if(input.right){if(groundSpeed_<0)groundSpeed_=approach(groundSpeed_,0.0F,deceleration*frame);else groundSpeed_=std::min(topSpeed,groundSpeed_+acceleration*frame);}
  else {if(groundSpeed_>0)groundSpeed_=approach(groundSpeed_,0.0F,deceleration*frame);else groundSpeed_=std::max(-topSpeed,groundSpeed_-acceleration*frame);}
  const float radians=angle_*2.0F*Pi/256.0F;
  xSpeed_=groundSpeed_*std::cos(radians);
  ySpeed_=-groundSpeed_*std::sin(radians);
  if(input.jump&&!jumpWasDown_){grounded_=false;ySpeed_=-jumpImpulse;xSpeed_=groundSpeed_*std::cos(radians);}
 }else{
  if(input.left&&!input.right)xSpeed_-=airAcceleration*frame;
  if(input.right&&!input.left)xSpeed_+=airAcceleration*frame;
  xSpeed_=std::clamp(xSpeed_,-topSpeed,topSpeed);
  ySpeed_=std::min(16.0F,ySpeed_+gravity*frame);
 }
 jumpWasDown_=input.jump;
 const float oldBottom=y_+RadiusY;
 float nextX=x_+xSpeed_*frame;
 // Resolve horizontal movement against the chunk-native pixel collision field.
 const int side= xSpeed_>=0?1:-1;
 const int edge=static_cast<int>(std::floor(nextX+side*RadiusX));
 for(int oy=-12;oy<=12;oy+=12){
  if(world.solidAt(edge,static_cast<int>(std::floor(y_+oy)))){
   nextX=static_cast<float>(edge)-side*(RadiusX+0.01F);xSpeed_=0;groundSpeed_=0;break;
  }
 }
 x_=nextX;
 const float nextY=y_+ySpeed_*frame;
 const int footX[3]={static_cast<int>(std::floor(x_-RadiusX+1)),static_cast<int>(std::floor(x_)),static_cast<int>(std::floor(x_+RadiusX-1))};
 bool landed=false;
 if(ySpeed_>=0){
  int bestSurface=0;std::uint8_t bestAngle=0;bool found=false;
  const int oldProbe=static_cast<int>(std::floor(oldBottom));
  const int newProbe=static_cast<int>(std::floor(nextY+RadiusY));
  for(int px:footX){
   for(int py=oldProbe-2;py<=newProbe+2&&py<=oldProbe+24;py++){
    if(world.solidAt(px,py)){if(!found||py<bestSurface){bestSurface=py;bestAngle=world.angleAt(px,py);found=true;}break;}
   }
  }
  if(found&&nextY+RadiusY>=bestSurface&&oldBottom<=bestSurface+2){
   y_=static_cast<float>(bestSurface)-RadiusY;ySpeed_=0;grounded_=true;angle_=static_cast<float>(bestAngle);landed=true;
   const float radians=angle_*2.0F*Pi/256.0F;
   groundSpeed_=xSpeed_*std::cos(radians)-ySpeed_*std::sin(radians);
  }
 }
 if(!landed){y_=nextY;if(ySpeed_!=0)grounded_=false;}
 if(grounded_){
  // Keep the character attached to nearby ground while traversing pixel slopes.
  int surface=0;std::uint8_t surfaceAngle=0;bool found=false;
  for(int px:footX){for(int py=static_cast<int>(std::floor(y_+RadiusY))-4;py<=static_cast<int>(std::floor(y_+RadiusY))+6;py++){
   if(world.solidAt(px,py)){if(!found||py<surface){surface=py;surfaceAngle=world.angleAt(px,py);found=true;}break;}
  }}
  if(found){y_=static_cast<float>(surface)-RadiusY;angle_=static_cast<float>(surfaceAngle);}
  else grounded_=false;
 }
}
void Player::render(SDL_Renderer* renderer,float cameraX,float cameraY,float zoom)const{
 if(!renderer)return;
 SDL_FRect body{(x_-RadiusX-cameraX)*zoom,(y_-RadiusY-cameraY)*zoom,RadiusX*2*zoom,RadiusY*2*zoom};
 SDL_SetRenderDrawColor(renderer,25,91,220,255);SDL_RenderFillRect(renderer,&body);
 SDL_FRect eye{(x_+2-cameraX)*zoom,(y_-10-cameraY)*zoom,3*zoom,3*zoom};
 SDL_SetRenderDrawColor(renderer,255,255,255,255);SDL_RenderFillRect(renderer,&eye);
}
}
