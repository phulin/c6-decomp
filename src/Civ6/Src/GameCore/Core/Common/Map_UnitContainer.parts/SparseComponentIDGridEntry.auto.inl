#pragma once
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
inline uint GameCore::Map::SparseComponentIDGridEntry::GetID() const {
    return m_uiID;
}
namespace GameCore::Map {
inline GameCore::Map::SparseComponentIDGrid * SparseComponentIDGridEntry::GetGrid() const { return m_pkGrid; }
}
namespace GameCore::Map {
inline SparseComponentIDGridEntry::SparseComponentIDGridEntry(uint id, GameCore::Map::SparseComponentIDGrid * grid)
    : m_uiID(id), m_pkGrid(grid) {}
}
