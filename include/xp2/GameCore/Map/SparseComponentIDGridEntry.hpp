#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Map {

class SparseComponentIDGridEntry {
public:
    // XP2 declaration 0x2a4f050
    SparseComponentIDGridEntry(unsigned int uiID, GameCore::Map::SparseComponentIDGrid * pkGrid);
private:
    unsigned int m_uiID;  // 0x0
    GameCore::Map::SparseComponentIDGrid * m_pkGrid;  // 0x8
};

} // namespace xp2::GameCore::Map
