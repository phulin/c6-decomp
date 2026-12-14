#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Map::Region {

class Builder {
public:
    // XP2 declaration 0x2d04570
    ~Builder();
private:
    bool m_isInitialized;  // 0x0
    GameCore::Map::Region::Instance * m_buildRegion;  // 0x8
    GameCore::Map::Instance * m_map;  // 0x10
    GameCore::Pathfinder::Instance * m_regionFinder;  // 0x18
    xp2::Type<"GameCore::Map::MapAnalysis"> m_regionAnalyzer;  // 0x20
};

} // namespace xp2::GameCore::Map::Region
