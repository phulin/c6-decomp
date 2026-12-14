#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Map {

class RegionCell {
public:
    // XP2 declaration 0x2cf4d90
    ~RegionCell();
    // XP2 declaration 0x2cf4ec0
    void Log(GameCore::Interfaces::ILogFile1 * log);
private:
    GameCore::Map::FloatCoord m_hexCoord;  // 0x0
    GameCore::FixedPoint m_radius;  // 0x8
    xp2::Type<"eastl::vector<int, eastl::allocator>"> m_regionFaces;  // 0x10
    xp2::Type<"eastl::vector<int, eastl::allocator>"> m_linkedCells;  // 0x30
    xp2::Type<"eastl::vector<int, eastl::allocator>"> m_chokePointCells;  // 0x50
    bool m_isRegion;  // 0x70
    bool m_isChokePoint;  // 0x71
    bool m_hasBeenPruned;  // 0x72
};

} // namespace xp2::GameCore::Map
