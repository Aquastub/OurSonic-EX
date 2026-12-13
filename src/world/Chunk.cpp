#include "world/Chunk.hpp"

#include <algorithm>

namespace OurSonic {

Chunk::Chunk(int worldX, int worldY)
    : worldX_(worldX), worldY_(worldY),
      rgba_(Width * Height * 4, 0),
      collision_(Width * Height, 0),
      angles_(Width * Height, 0) {}

Chunk::~Chunk() {
    if (texture_) SDL_DestroyTexture(texture_);
}

bool Chunk::inBounds(int x, int y) {
    return x >= 0 && y >= 0 && x < Width && y < Height;
}

std::size_t Chunk::index(int x, int y) {
    return static_cast<std::size_t>(y * Width + x);
}

void Chunk::setPixel(int x, int y, std::uint8_t r, std::uint8_t g,
                     std::uint8_t b, std::uint8_t a) {
    if (!inBounds(x, y)) return;
    const auto offset = index(x, y) * 4;
    rgba_[offset] = r;
    rgba_[offset + 1] = g;
    rgba_[offset + 2] = b;
    rgba_[offset + 3] = a;
}

void Chunk::setCollision(int x, int y, bool solid, std::uint8_t angle) {
    if (!inBounds(x, y)) return;
    collision_[index(x, y)] = solid ? 1 : 0;
    angles_[index(x, y)] = angle;
}

bool Chunk::isSolid(int x, int y) const {
    return inBounds(x, y) && collision_[index(x, y)] != 0;
}

std::uint8_t Chunk::angleAt(int x, int y) const {
    return inBounds(x, y) ? angles_[index(x, y)] : 0;
}

void Chunk::upload(SDL_Renderer* renderer) {
    if (!renderer) return;
    if (!texture_) {
        texture_ = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_RGBA32,
                                     SDL_TEXTUREACCESS_STATIC, Width, Height);
        if (!texture_) {
            SDL_Log("Chunk texture creation failed: %s", SDL_GetError());
            return;
        }
        SDL_SetTextureScaleMode(texture_, SDL_SCALEMODE_NEAREST);
    }
    if (!SDL_UpdateTexture(texture_, nullptr, rgba_.data(), Width * 4)) {
        SDL_Log("Chunk texture upload failed: %s", SDL_GetError());
    }
}

void Chunk::render(SDL_Renderer* renderer, float cameraX, float cameraY,
                   float zoom) const {
    if (!renderer || !texture_) return;
    SDL_FRect destination{
        (static_cast<float>(worldX_) - cameraX) * zoom,
        (static_cast<float>(worldY_) - cameraY) * zoom,
        Width * zoom,
        Height * zoom
    };
    SDL_RenderTexture(renderer, texture_, nullptr, &destination);
}

} // namespace OurSonic
