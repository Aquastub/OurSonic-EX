#include "gameplay/Player.hpp"
#include "gameplay/PhysicsProfile.hpp"
#include <algorithm>
#include <cmath>
namespace OurSonic {
namespace {
constexpr float Pi=3.14159265358979323846F;
constexpr float Tau=2.0F*Pi;
float approach(float v,float target,float amount){if(v<target)return std::min(v+amount,target);return std::max(v-amount,target);}
float wrapAngle(float a){while(a<0)a+=256.0F;while(a>=256.0F)a-=256.0F;return a;}
RotationMode modeForAngle(float a){a=wrapAngle(a);if(a<=34||a>=222)return RotationMode::Floor;if(a>34&&a<86)return RotationMode::LeftWall;if(a>=86&&a<=161)return RotationMode::Ceiling;return RotationMode::RightWall;}
struct Basis{float tx,ty,nx,ny;};
Basis basis(float angle){const float r=angle*Tau/256.0F;return {std::cos(r),-std::sin(r),std::sin(r),std::cos(r)};}
SensorHit cast(const ChunkWorld& world,float sx,float sy,float dx,float dy,int length){
 SensorHit h;h.x=int(std::floor(sx));h.y=int(std::floor(sy));
 for(int d=1;d<=length;++d){const int px=int(std::floor(sx+dx*d)),py=int(std::floor(sy+dy*d));if(world.solidAt(px,py)){h.x=px;h.y=py;h.distance=d;h.angle=world.angleAt(px,py);h.hit=true;break;}}
 return h;
}
}
void Player::reset(float x,float y){x_=x;y_=y;xSpeed_=ySpeed_=groundSpeed_=0;angle_=255;spinDashCharge_=0;grounded_=rolling_=spinDashCharging_=jumpWasDown_=false;facingRight_=true;mode_=RotationMode::Floor;sensors_={};}
void Player::update(const ChunkWorld& world,const PlayerInput& in,double dt){
 const float frame=float(std::clamp(dt*60.0,0.0,2.0));
 const PhysicsProfile physics = PhysicsProfile::forWater(in.underwater);
 const float acc=physics.acceleration, dec=physics.deceleration, frc=physics.friction;
 const float rdec=physics.rollingDeceleration, rfrc=physics.rollingFriction;
 const float slp=physics.slopeFactor, slpRollUp=physics.rollingSlopeUp, slpRollDown=physics.rollingSlopeDown;
 const float jmp=physics.jumpImpulse, gravity=physics.gravity, air=physics.airAcceleration, top=physics.topSpeed;
 const bool jumpPressed=in.jump&&!jumpWasDown_;
 if(grounded_){
  const Basis b=basis(angle_);
  if(in.down&&std::abs(groundSpeed_)>1.03125F)rolling_=true;
  if(in.down&&std::abs(groundSpeed_)<=1.03125F&&!rolling_)spinDashCharging_=true;
  if(spinDashCharging_&&jumpPressed){spinDashCharge_=std::min(8.0F,spinDashCharge_+2.0F);}
  if(spinDashCharging_&&!in.down){
   groundSpeed_=(8.0F+std::floor(spinDashCharge_)/2.0F)*(facingRight_?1.0F:-1.0F);
   rolling_=true;spinDashCharging_=false;spinDashCharge_=0;
  }
  if(!rolling_&&!spinDashCharging_){
   if(!in.left&&!in.right)groundSpeed_=approach(groundSpeed_,0,frc*frame);
   const float before=groundSpeed_;
   groundSpeed_+=(-std::sin(angle_*Tau/256.0F))*slp*frame;
   if((before<0&&groundSpeed_>0)||(before>0&&groundSpeed_<0)){}
   if(in.right&&!in.left){facingRight_=true;if(groundSpeed_>=0)groundSpeed_=std::min(top,groundSpeed_+acc*frame);else groundSpeed_+=dec*frame;}
   if(in.left&&!in.right){facingRight_=false;if(groundSpeed_<=0)groundSpeed_=std::max(-top,groundSpeed_-acc*frame);else groundSpeed_-=dec*frame;}
  }else if(rolling_){
   if(in.left&&groundSpeed_>0)groundSpeed_=std::max(0.0F,groundSpeed_-rdec*frame);
   if(in.right&&groundSpeed_<0)groundSpeed_=std::min(0.0F,groundSpeed_+rdec*frame);
   groundSpeed_=approach(groundSpeed_,0,rfrc*frame);
   const float s=std::sin(angle_*Tau/256.0F);
   groundSpeed_+=((s*groundSpeed_>0)?-slpRollUp:-slpRollDown)*s*frame;
   groundSpeed_=std::clamp(groundSpeed_,-top*2.5F,top*2.5F);
   if(std::abs(groundSpeed_)<.53125F)rolling_=false;
  }
  if(jumpPressed&&!in.down&&!spinDashCharging_){
   xSpeed_=jmp*std::sin(angle_*Tau/256.0F)+groundSpeed_*std::cos(angle_*Tau/256.0F);
   ySpeed_=jmp*std::cos(angle_*Tau/256.0F)-groundSpeed_*std::sin(angle_*Tau/256.0F);
   grounded_=false;rolling_=true;
  }else{
   xSpeed_=groundSpeed_*b.tx;ySpeed_=groundSpeed_*b.ty;
  }
 }else{
  if(in.right&&!in.left)xSpeed_+=air*frame;
  if(in.left&&!in.right)xSpeed_-=air*frame;
  xSpeed_=std::clamp(xSpeed_,-top,top);
  ySpeed_=std::min(16.0F,ySpeed_+gravity*frame);
  if(ySpeed_<0&&ySpeed_>-4&&std::abs(xSpeed_)>.125F)xSpeed_*=std::pow(.96875F,frame);
  // The original controller gradually returns the airborne sprite angle to level.
  float delta=255.0F-angle_;if(delta>128)delta-=256;if(delta<-128)delta+=256;
  angle_=wrapAngle(angle_+std::clamp(delta,-2.0F*frame,2.0F*frame));
  mode_=RotationMode::Floor;
 }
 jumpWasDown_=in.jump;
 const float halfN=rolling_?9.0F:18.0F,halfT=rolling_?7.0F:9.0F;
 const float nx=grounded_?basis(angle_).nx:0.0F,ny=grounded_?basis(angle_).ny:1.0F;
 const float tx=grounded_?basis(angle_).tx:1.0F,ty=grounded_?basis(angle_).ty:0.0F;
 const float nextX=x_+xSpeed_*frame,nextY=y_+ySpeed_*frame;
 sensors_[0]=cast(world,nextX-7,nextY+halfN,0,1,24);sensors_[1]=cast(world,nextX+7,nextY+halfN,0,1,24);
 sensors_[2]=cast(world,nextX-7,nextY-halfN,0,-1,24);sensors_[3]=cast(world,nextX+7,nextY-halfN,0,-1,24);
 sensors_[4]=cast(world,nextX-9,nextY-10,-1,0,18);sensors_[5]=cast(world,nextX-9,nextY+10,-1,0,18);
 sensors_[6]=cast(world,nextX+9,nextY-10,1,0,18);sensors_[7]=cast(world,nextX+9,nextY+10,1,0,18);
 x_=nextX;y_=nextY;
 if(grounded_){
  const float tangentSpeed=xSpeed_*tx+ySpeed_*ty;
  if(tangentSpeed>0){auto wall=cast(world,x_+tx*halfT+nx*halfN,y_+ty*halfT+ny*halfN,tx,ty,int(std::ceil(tangentSpeed*frame))+2);if(wall.hit){x_-=tx*float(wall.distance);y_-=ty*float(wall.distance);groundSpeed_=0;}}
  else if(tangentSpeed<0){auto wall=cast(world,x_-tx*halfT+nx*halfN,y_-ty*halfT+ny*halfN,-tx,-ty,int(std::ceil(-tangentSpeed*frame))+2);if(wall.hit){x_+=tx*float(wall.distance);y_+=ty*float(wall.distance);groundSpeed_=0;}}
 }
 // Two foot/side probes follow the actual encoded surface normal, including intermediate slopes.
 const Basis active=basis(angle_);
 const float supportN=rolling_?9.0F:18.0F;
 auto a=cast(world,x_-active.tx*halfT+active.nx*supportN,y_-active.ty*halfT+active.ny*supportN,active.nx,active.ny,grounded_?12:28);
 auto b=cast(world,x_+active.tx*halfT+active.nx*supportN,y_+active.ty*halfT+active.ny*supportN,active.nx,active.ny,grounded_?12:28);
 SensorHit best=!a.hit?b:(!b.hit?a:(a.distance<=b.distance?a:b));
 const float normalSpeed=xSpeed_*active.nx+ySpeed_*active.ny;
 if(best.hit&&normalSpeed>=0&&best.distance<=std::max(2,int(std::ceil(normalSpeed*frame))+2)){
  x_=float(best.x)-active.nx*supportN;y_=float(best.y)-active.ny*supportN;
  angle_=float(best.angle);mode_=modeForAngle(angle_);grounded_=true;
  const Basis landed=basis(angle_);groundSpeed_=xSpeed_*landed.tx+ySpeed_*landed.ty;xSpeed_=groundSpeed_*landed.tx;ySpeed_=groundSpeed_*landed.ty;
 }else if(normalSpeed>0||!best.hit){grounded_=false;}
}
void Player::render(SDL_Renderer* r,float cx,float cy,float z)const{
 if(!r)return;const float halfN=rolling_?9.0F:18.0F,halfT=rolling_?9.0F:9.0F;const Basis b=basis(angle_);
 const float px[4]={-halfT,halfT,halfT,-halfT},py[4]={-halfN,-halfN,halfN,halfN};
 SDL_Vertex v[4];for(int i=0;i<4;++i){v[i].position={(x_+b.tx*px[i]+b.nx*py[i]-cx)*z,(y_+b.ty*px[i]+b.ny*py[i]-cy)*z};v[i].color={0.10F,0.36F,0.86F,1.0F};v[i].tex_coord={0,0};}
 const int indices[6]={0,1,2,0,2,3};SDL_RenderGeometry(r,nullptr,v,4,indices,6);
 for(const auto& s:sensors_)if(s.hit){SDL_FRect dot{(s.x-cx)*z,(s.y-cy)*z,std::max(2.0F,z*2),std::max(2.0F,z*2)};SDL_SetRenderDrawColor(r,40,230,90,255);SDL_RenderFillRect(r,&dot);}
}
}
