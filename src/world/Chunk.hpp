#pragma once
#include <SDL3/SDL.h>
#include <cstdint>
#include <vector>
namespace OurSonic {
class Chunk {
public:
 static constexpr int Width=128, Height=128;
 Chunk(int worldX,int worldY); ~Chunk();
 Chunk(const Chunk&)=delete; Chunk& operator=(const Chunk&)=delete;
 void setPixel(int x,int y,std::uint8_t r,std::uint8_t g,std::uint8_t b,std::uint8_t a=255);
 void setCollision(int x,int y,bool solid,std::uint8_t angle=0);
 [[nodiscard]] bool isSolid(int x,int y)const;
 [[nodiscard]] std::uint8_t angleAt(int x,int y)const;
 void upload(SDL_Renderer* renderer);
 void render(SDL_Renderer* renderer,float cameraX,float cameraY,float zoom)const;
 [[nodiscard]] int worldX()const{return worldX_;}
 [[nodiscard]] int worldY()const{return worldY_;}
 [[nodiscard]] const std::vector<std::uint8_t>& pixels()const{return rgba_;}
 [[nodiscard]] const std::vector<std::uint8_t>& collision()const{return collision_;}
 [[nodiscard]] const std::vector<std::uint8_t>& angles()const{return angles_;}
 void restoreData(const std::vector<std::uint8_t>&,const std::vector<std::uint8_t>&,const std::vector<std::uint8_t>&);
private:
 static bool inBounds(int x,int y); static std::size_t index(int x,int y);
 int worldX_,worldY_; std::vector<std::uint8_t> rgba_,collision_,angles_; SDL_Texture* texture_=nullptr;
};
}
