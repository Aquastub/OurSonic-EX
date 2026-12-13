#include "gameplay/Player.hpp"
#include <algorithm>
#include <cmath>
namespace OurSonic {
namespace {
constexpr float Pi=3.14159265358979323846F;
float approach(float v,float target,float amount){if(v<target)return std::min(v+amount,target);return std::max(v-amount,target);}
SensorHit cast(const ChunkWorld& world,float sx,float sy,int dx,int dy,int length){
 SensorHit hit;hit.x=int(std::floor(sx));hit.y=int(std::floor(sy));
 for(int d=1;d<=length;++d){int px=int(std::floor(sx+dx*d)),py=int(std::floor(sy+dy*d));if(world.solidAt(px,py)){hit.x=px;hit.y=py;hit.distance=d;hit.angle=world.angleAt(px,py);hit.hit=true;break;}}
 return hit;
}
RotationMode modeForAngle(std::uint8_t a){
 if(a<=0x22||a>=0xDE)return RotationMode::Floor;
 if(a>0x22&&a<0x56)return RotationMode::LeftWall;
 if(a>=0x56&&a<0xA1)return RotationMode::Ceiling;
 return RotationMode::RightWall;
}
void basis(RotationMode m,int& tx,int& ty,int& nx,int& ny){
 switch(m){
 case RotationMode::Floor:tx=1;ty=0;nx=0;ny=1;break;
 case RotationMode::LeftWall:tx=0;ty=1;nx=-1;ny=0;break;
 case RotationMode::Ceiling:tx=-1;ty=0;nx=0;ny=-1;break;
 case RotationMode::RightWall:tx=0;ty=-1;nx=1;ny=0;break;
 }
}
}
void Player::reset(float x,float y){x_=x;y_=y;xSpeed_=ySpeed_=groundSpeed_=0;angle_=255;grounded_=false;jumpWasDown_=false;mode_=RotationMode::Floor;sensors_={};}
void Player::update(const ChunkWorld& world,const PlayerInput& input,double dt){
 const float frame=float(std::clamp(dt*60.0,0.0,2.0));
 constexpr float acc=.046875F,frc=.046875F,dec=.5F,air=.09375F,gravity=.21875F,jump=-6.5F,top=6.0F;
 int tx,ty,nx,ny;basis(mode_,tx,ty,nx,ny);
 if(grounded_){
  if(input.left==input.right)groundSpeed_=approach(groundSpeed_,0,frc*frame);
  else if(input.right){if(groundSpeed_<0)groundSpeed_=approach(groundSpeed_,0,dec*frame);else groundSpeed_=std::min(top,groundSpeed_+acc*frame);}
  else {if(groundSpeed_>0)groundSpeed_=approach(groundSpeed_,0,dec*frame);else groundSpeed_=std::max(-top,groundSpeed_-acc*frame);}
  xSpeed_=groundSpeed_*tx;ySpeed_=groundSpeed_*ty;
  if(input.jump&&!jumpWasDown_){grounded_=false;xSpeed_+=jump*nx;ySpeed_+=jump*ny;}
 }else{
  if(input.left&&!input.right)xSpeed_-=air*frame;
  if(input.right&&!input.left)xSpeed_+=air*frame;
  xSpeed_=std::clamp(xSpeed_,-top,top);xSpeed_+=gravity*frame*nx;ySpeed_+=gravity*frame*ny;
 }
 jumpWasDown_=input.jump;
 // Four-direction sensor bank: two floor, two ceiling, two left-wall, two right-wall probes.
 const float nextX=x_+xSpeed_*frame,nextY=y_+ySpeed_*frame;
 sensors_[0]=cast(world,nextX-7,nextY+18,0,1,24);
 sensors_[1]=cast(world,nextX+7,nextY+18,0,1,24);
 sensors_[2]=cast(world,nextX-7,nextY-18,0,-1,24);
 sensors_[3]=cast(world,nextX+7,nextY-18,0,-1,24);
 sensors_[4]=cast(world,nextX-9,nextY-10,-1,0,18);
 sensors_[5]=cast(world,nextX-9,nextY+10,-1,0,18);
 sensors_[6]=cast(world,nextX+9,nextY-10,1,0,18);
 sensors_[7]=cast(world,nextX+9,nextY+10,1,0,18);
 // Resolve the active surface using two tangent-offset normal probes and two side probes.
 int tx,ty,nx,ny;basis(mode_,tx,ty,nx,ny);
 const float halfTangent=7.0F;
 const float halfNormal=(mode_==RotationMode::Floor||mode_==RotationMode::Ceiling)?18.0F:9.0F;
 float resolvedX=nextX,resolvedY=nextY;
 const float tangentVelocity=xSpeed_*tx+ySpeed_*ty;
 const float normalVelocity=xSpeed_*nx+ySpeed_*ny;
 auto sideA=cast(world,nextX-tx*halfTangent+nx*halfNormal,nextY-ty*halfTangent+ny*halfNormal,tx,ty,18);
 auto sideB=cast(world,nextX+tx*halfTangent+nx*halfNormal,nextY+ty*halfTangent+ny*halfNormal,tx,ty,18);
 if(tangentVelocity>0&&sideA.hit&&sideA.distance<=std::max(1,int(std::ceil(tangentVelocity*frame)))){resolvedX=float(sideA.x)-tx*halfTangent-.01F*tx;resolvedY=float(sideA.y)-ty*halfTangent-.01F*ty;xSpeed_=ySpeed_=0;if(grounded_)groundSpeed_=0;}
 else if(tangentVelocity<0&&sideB.hit&&sideB.distance<=std::max(1,int(std::ceil(-tangentVelocity*frame)))){resolvedX=float(sideB.x)+tx*halfTangent+.01F*tx;resolvedY=float(sideB.y)+ty*halfTangent+.01F*ty;xSpeed_=ySpeed_=0;if(grounded_)groundSpeed_=0;}
 if(normalVelocity>0){
  auto surfaceA=cast(world,resolvedX-tx*halfTangent+nx*halfNormal,resolvedY-ty*halfTangent+ny*halfNormal,nx,ny,24);
  auto surfaceB=cast(world,resolvedX+tx*halfTangent+nx*halfNormal,resolvedY+ty*halfTangent+ny*halfNormal,nx,ny,24);
  SensorHit best=!surfaceA.hit?surfaceB:(!surfaceB.hit?surfaceA:(surfaceA.distance<=surfaceB.distance?surfaceA:surfaceB));
  if(best.hit&&best.distance<=std::max(1,int(std::ceil(normalVelocity*frame))+1)){
   resolvedX=float(best.x)-nx*halfNormal;resolvedY=float(best.y)-ny*halfNormal;xSpeed_-=normalVelocity*nx;ySpeed_-=normalVelocity*ny;grounded_=true;angle_=float(best.angle);mode_=modeForAngle(best.angle);
   int ntx,nty,nnx,nny;basis(mode_,ntx,nty,nnx,nny);groundSpeed_=xSpeed_*ntx+ySpeed_*nty;
  }else grounded_=false;
 }else if(normalVelocity<0){
  auto headA=cast(world,resolvedX-tx*halfTangent-nx*halfNormal,resolvedY-ty*halfTangent-ny*halfNormal,-nx,-ny,24);
  auto headB=cast(world,resolvedX+tx*halfTangent-nx*halfNormal,resolvedY+ty*halfTangent-ny*halfNormal,-nx,-ny,24);
  if((headA.hit&&headA.distance<=std::max(1,int(std::ceil(-normalVelocity*frame))))||(headB.hit&&headB.distance<=std::max(1,int(std::ceil(-normalVelocity*frame))))){resolvedX=x_;resolvedY=y_;xSpeed_-=normalVelocity*nx;ySpeed_-=normalVelocity*ny;}
  grounded_=false;
 }else grounded_=false;
 x_=resolvedX;y_=resolvedY;
 // Probe the active surface normal so all four rotation modes can stay attached to their surface.
 basis(mode_,tx,ty,nx,ny);
 if(grounded_){
  const float halfTangent=(mode_==RotationMode::Floor||mode_==RotationMode::Ceiling)?7.0F:7.0F;
  const float halfNormal=(mode_==RotationMode::Floor||mode_==RotationMode::Ceiling)?18.0F:9.0F;
  auto a=cast(world,x_-tx*halfTangent+nx*halfNormal,y_-ty*halfTangent+ny*halfNormal,nx,ny,10);
  auto b=cast(world,x_+tx*halfTangent+nx*halfNormal,y_+ty*halfTangent+ny*halfNormal,nx,ny,10);
  SensorHit best=!a.hit?b:(!b.hit?a:(a.distance<=b.distance?a:b));
  if(best.hit){x_=float(best.x)-nx*halfNormal;y_=float(best.y)-ny*halfNormal;angle_=float(best.angle);RotationMode nextMode=modeForAngle(best.angle);if(nextMode!=mode_){mode_=nextMode;}}
  else grounded_=false;
 }
}
void Player::render(SDL_Renderer* r,float cx,float cy,float z)const{
 if(!r)return;
 SDL_FRect body{(x_-RadiusX-cx)*z,(y_-RadiusY-cy)*z,RadiusX*2*z,RadiusY*2*z};
 SDL_SetRenderDrawColor(r,25,91,220,255);SDL_RenderFillRect(r,&body);
 SDL_FRect eye{(x_+2-cx)*z,(y_-10-cy)*z,3*z,3*z};SDL_SetRenderDrawColor(r,255,255,255,255);SDL_RenderFillRect(r,&eye);
 const SDL_Color colors[8]={{40,230,90,255},{40,230,90,255},{255,180,30,255},{255,180,30,255},{220,50,50,255},{220,50,50,255},{220,50,50,255},{220,50,50,255}};
 for(std::size_t i=0;i<sensors_.size();++i){const auto& s=sensors_[i];if(!s.hit)continue;SDL_FRect dot{(s.x-cx)*z,(s.y-cy)*z,std::max(2.0F,z*2),std::max(2.0F,z*2)};SDL_SetRenderDrawColor(r,colors[i].r,colors[i].g,colors[i].b,255);SDL_RenderFillRect(r,&dot);}
}
}
