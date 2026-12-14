#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <string>
#include <vector>

namespace OurSonic::LegacyLevel {

inline constexpr std::size_t ChunkSide = 8;
inline constexpr std::size_t ChunkCellCount = ChunkSide * ChunkSide;
inline constexpr std::size_t BlockTileCount = 4;
inline constexpr std::size_t TileSide = 8;
inline constexpr std::size_t TilePixelCount = TileSide * TileSide;
inline constexpr std::size_t HeightMaskSide = 16;
inline constexpr std::size_t InvalidIndex = std::numeric_limits<std::size_t>::max();

// The legacy file stores chunks as a flat array. The JavaScript loader maps
// p % 8 to X and floor(p / 8) to Y (row-major storage).
[[nodiscard]] constexpr std::size_t chunkCellIndex(std::size_t x, std::size_t y) {
    return x < ChunkSide && y < ChunkSide ? y * ChunkSide + x : InvalidIndex;
}

// Foreground/background maps use the same row-major flattening, with a
// per-level width rather than a fixed 8-cell stride.
[[nodiscard]] constexpr std::size_t chunkMapIndex(
    std::size_t x, std::size_t y, std::size_t width, std::size_t height) {
    return x < width && y < height ? y * width + x : InvalidIndex;
}

struct TileReference {
    std::uint32_t tile = 0;
    std::uint8_t palette = 0;
    bool priority = false;
    bool xFlip = false;
    bool yFlip = false;
};

struct Block {
    // The original Blocks entry contains four 8x8 tile references.
    std::array<TileReference, BlockTileCount> tiles{};
};

struct ChunkCell {
    std::uint32_t block = 0;
    std::uint8_t solid1 = 0;
    std::uint8_t solid2 = 0;
    bool xFlip = false;
    bool yFlip = false;
};

struct HeightMask {
    // One 0..16 height sample per X column in the legacy 16x16 mask.
    std::array<std::uint8_t, HeightMaskSide> columns{};
};

enum class HeightMapKind : std::uint8_t {
    Empty,       // all samples are 0
    Full,        // all samples are 16
    Profile       // a non-uniform 16-column height mask
};

struct HeightMapEntry {
    HeightMapKind kind = HeightMapKind::Empty;
    HeightMask profile{};
};

struct StartPosition {
    std::int32_t x = 0;
    std::int32_t y = 0;
    std::string type;
};

struct RingPosition {
    std::int32_t x = 0;
    std::int32_t y = 0;
};

struct ObjectRecord {
    std::int32_t id = 0;
    std::int32_t subType = 0;
    std::int32_t x = 0;
    std::int32_t y = 0;
    bool xFlip = false;
    bool yFlip = false;
    bool someFlag = false;
};

struct AnimationFrame {
    std::int32_t startingTileIndex = 0;
    std::int32_t ticks = 0;
};

struct Animation {
    std::int32_t automatedTiming = 0;
    std::int32_t animationFile = 0;
    std::int32_t animationTileIndex = 0;
    std::int32_t numberOfTiles = 0;
    std::vector<AnimationFrame> frames;
};

struct LevelData {
    std::vector<StartPosition> startPositions;
    std::vector<std::string> paletteItems;

    // Tile pixels and animation file tiles remain base64 until the native
    // asset decoder is added; this avoids lossy conversion during this stage.
    std::vector<std::string> tiles;
    std::vector<std::vector<std::string>> animatedFiles;
    std::vector<Animation> animations;

    std::vector<Block> blocks;
    std::vector<std::array<ChunkCell, ChunkCellCount>> chunks;
    std::vector<std::vector<std::string>> palettes;

    std::string foregroundEncoded;
    std::uint32_t foregroundWidth = 0;
    std::uint32_t foregroundHeight = 0;
    std::string backgroundEncoded;
    std::uint32_t backgroundWidth = 0;
    std::uint32_t backgroundHeight = 0;

    std::vector<RingPosition> rings;
    std::vector<ObjectRecord> objects;

    std::vector<std::uint8_t> collisionIndexes1Encoded;
    std::vector<std::uint8_t> collisionIndexes2Encoded;
    std::vector<std::uint8_t> anglesEncoded;
    std::vector<HeightMapEntry> heightMaps;
    std::vector<HeightMapEntry> rotatedHeightMaps;

    // Preserved as source text until the optional zone-specific format is ported.
    std::string objectFormat;
    std::string ringFormat;
    std::string zoneSpecificData;
};

[[nodiscard]] bool hasValidCoreLayout(const LevelData& level) noexcept;

static_assert(chunkCellIndex(0, 0) == 0);
static_assert(chunkCellIndex(7, 7) == 63);
static_assert(chunkCellIndex(8, 0) == InvalidIndex);
static_assert(chunkMapIndex(3, 2, 4, 3) == 11);

} // namespace OurSonic::LegacyLevel
