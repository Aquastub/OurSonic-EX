#include "world/LegacyLevelData.hpp"

#include <algorithm>

namespace OurSonic::LegacyLevel {

bool hasValidCoreLayout(const LevelData& level) noexcept {
    if (level.foregroundWidth == 0 || level.foregroundHeight == 0) return false;
    if ((level.backgroundWidth == 0) != (level.backgroundHeight == 0)) return false;

    for (const auto& chunk : level.chunks) {
        for (const auto& cell : chunk) {
            if (cell.block >= level.blocks.size()) return false;
        }
    }

    for (const auto& block : level.blocks) {
        for (const auto& tile : block.tiles) {
            if (tile.tile >= level.tiles.size()) return false;
        }
    }

    for (const auto& mask : level.heightMaps) {
        if (mask.kind == HeightMapKind::Profile &&
            std::any_of(mask.profile.columns.begin(), mask.profile.columns.end(),
                        [](std::uint8_t height) { return height > HeightMaskSide; })) {
            return false;
        }
    }

    return true;
}

} // namespace OurSonic::LegacyLevel
