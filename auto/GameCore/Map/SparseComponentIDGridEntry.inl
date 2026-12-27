#pragma once
#include "GameCore/Map/SparseComponentIDGridEntry.hpp"
#include "GameCore/Map/SparseComponentIDGrid.hpp"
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
