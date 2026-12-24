#include "GameCore/Map/SparseComponentIDGridEntry.hpp"
#include "AutoVariableString.hpp"
#include "GameCore/Map/IInstance.hpp"
#include "GameCore/Map/SparseComponentIDGrid.hpp"
#include "GameCore/Map/UnitContainer.hpp"

// Linux XP2 RVA 0x2a4ec80
uint GameCore::Map::SparseComponentIDGridEntry::GetID() const {
    return m_uiID;
}

namespace GameCore::Map {

// Linux XP2 RVA 0x27c4550
GameCore::Map::SparseComponentIDGrid * SparseComponentIDGridEntry::GetGrid() const { return m_pkGrid; }

// Linux XP2 RVA 0x2a4f050
SparseComponentIDGridEntry::SparseComponentIDGridEntry(uint id, GameCore::Map::SparseComponentIDGrid * grid)
    : m_uiID(id), m_pkGrid(grid) {}

} // namespace GameCore::Map
