#include "world/Chunk.hpp"
namespace OurSonic {
Chunk::Chunk(int x,int y):worldX_(x),worldY_(y),rgba_(Width*Height*4,0),collision_(Width*Height,0),angles_(Width*Height,0){}
Chunk::~Chunk(){if(texture_)SDL_DestroyTexture(texture_);}
bool Chunk::inBounds(int x,int y){return x>=0&&y>=0&&x<Width&&y<Height;}
std::size_t Chunk::index(int x,int y){return static_cast<std::size_t>(y*Width+x);}
void Chunk::setPixel(int x,int y,std::uint8_t r,std::uint8_t g,std::uint8_t b,std::uint8_t a){if(!inBounds(x,y))return;auto o=index(x,y)*4;rgba_[o]=r;rgba_[o+1]=g;rgba_[o+2]=b;rgba_[o+3]=a;}
void Chunk::setCollision(int x,int y,bool s,std::uint8_t a){if(!inBounds(x,y))return;collision_[index(x,y)]=s?1:0;angles_[index(x,y)]=a;}
bool Chunk::isSolid(int x,int y)const{return inBounds(x,y)&&collision_[index(x,y)]!=0;}
std::uint8_t Chunk::angleAt(int x,int y)const{return inBounds(x,y)?angles_[index(x,y)]:0;}
void Chunk::restoreData(const std::vector<std::uint8_t>& p,const std::vector<std::uint8_t>& c,const std::vector<std::uint8_t>& a){if(p.size()==rgba_.size()&&c.size()==collision_.size()&&a.size()==angles_.size()){rgba_=p;collision_=c;angles_=a;}}
void Chunk::upload(SDL_Renderer* r){if(!r)return;if(!texture_){texture_=SDL_CreateTexture(r,SDL_PIXELFORMAT_RGBA32,SDL_TEXTUREACCESS_STATIC,Width,Height);if(!texture_){SDL_Log("Chunk texture creation failed: %s",SDL_GetError());return;}SDL_SetTextureScaleMode(texture_,SDL_SCALEMODE_NEAREST);}if(!SDL_UpdateTexture(texture_,nullptr,rgba_.data(),Width*4))SDL_Log("Chunk upload failed: %s",SDL_GetError());}
void Chunk::render(SDL_Renderer* r,float cx,float cy,float z)const{if(!r||!texture_)return;SDL_FRect d{(worldX_-cx)*z,(worldY_-cy)*z,Width*z,Height*z};SDL_RenderTexture(r,texture_,nullptr,&d);}
}
