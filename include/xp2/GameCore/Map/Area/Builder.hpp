#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Map::Area {

class Builder {
public:
    // XP2 declaration 0x2cebd50
    ~Builder();
private:
    GameCore::Map::Area::Instance * m_pkBuildArea;  // 0x0
    GameCore::Map::Instance * m_pkParent;  // 0x8
    GameCore::Pathfinder::Instance * m_pkAreaFinder;  // 0x10
};

} // namespace xp2::GameCore::Map::Area
