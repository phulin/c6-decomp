#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Map::Area {

class Container {
public:
    // XP2 declaration 0x2cec5b0
    ~Container();
private:
    GameCore::Map::Instance * m_pkParent;  // 0x0
    GameCore::Map::Area::AreaArray m_kAreas;  // 0x8
};

} // namespace xp2::GameCore::Map::Area
