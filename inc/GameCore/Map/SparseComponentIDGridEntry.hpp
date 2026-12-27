#pragma once

#include "Libraries.hpp"

namespace GameCore::Map { class SparseComponentIDGrid; }

#include "uint.hpp"

namespace GameCore::Map {

struct SparseComponentIDGridEntry {
    uint m_uiID;
    GameCore::Map::SparseComponentIDGrid * m_pkGrid;
    SparseComponentIDGridEntry();
    // XP2 declaration 0x2a4f050
    SparseComponentIDGridEntry(uint uiID, GameCore::Map::SparseComponentIDGrid * pkGrid);
    // XP2 declaration 0x2a4ec80
    uint GetID() const;
    // XP2 declaration 0x27c4550
    GameCore::Map::SparseComponentIDGrid * GetGrid() const;
};

} // namespace GameCore::Map
