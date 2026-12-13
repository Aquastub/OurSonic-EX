#pragma once

#include <SDL3/SDL.h>

#include <cstdint>
#include <vector>

namespace OurSonic {

// A chunk is the fundamental world unit. It owns its pixels and collision
// samples directly; there is no tile, tile-piece, or block layer.
class Chunk {
public:
    static constexpr int Width = 128;
    static constexpr int Height = 128;

    Chunk(int worldX, int worldY);
    ~Chunk();

    Chunk(const Chunk&) = delete;
    Chunk& operator=(const Chunk&) = delete;

    void setPixel(int x, int y, std::uint8_t r, std::uint8_t g,
                  std::uint8_t b, std::uint8_t a = 255);
    void setCollision(int x, int y, bool solid, std::uint8_t angle = 0);
    [[nodiscard]] bool isSolid(int x, int y) const;
    [[nodiscard]] std::uint8_t angleAt(int x, int y) const;

    void upload(SDL_Renderer* renderer);
    void render(SDL_Renderer* renderer, float cameraX, float cameraY,
                float zoom) const;

    [[nodiscard]] int worldX() const { return worldX_; }
    [[nodiscard]] int worldY() const { return worldY_; }

private:
    [[nodiscard]] static bool inBounds(int x, int y);
    [[nodiscard]] static std::size_t index(int x, int y);

    int worldX_;
    int worldY_;
    std::vector<std::uint8_t> rgba_;
    std::vector<std::uint8_t> collision_;
    std::vector<std::uint8_t> angles_;
    SDL_Texture* texture_ = nullptr;
};

} // namespace OurSonic
