#pragma once
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
inline uint GameCore::Map::SparseComponentIDGrid::GetGridSize() const {
    return m_uiMaxIndex;
}
inline uint GameCore::Map::SparseComponentIDGrid::GetAllocationCount() const {
    return m_uiNumAllocated;
}
inline uint GameCore::Map::SparseComponentIDGrid::GetWidth() const {
    return m_uiWidth;
}
inline uint GameCore::Map::SparseComponentIDGrid::GetHeight() const {
    return m_uiHeight;
}
namespace GameCore::Map {
inline SparseComponentIDGrid::~SparseComponentIDGrid() { Destroy(); }
}
namespace GameCore::Map {
inline SparseComponentIDGrid::SparseComponentIDGrid()
    : m_uiWidth(0), m_uiHeight(0), m_uiMaxIndex(0), m_uiNumAllocated(0),
      m_paEntries(nullptr), m_pkAllocator(nullptr) {}
}
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
namespace GameCore::Map {
inline const GameCore::Map::ComponentIDFixedVector * SparseComponentIDGrid::Get(uint index) const {
    if (index < m_uiMaxIndex && m_paEntries[index]) return m_paEntries[index];
    return nullptr;
}
}
namespace GameCore::Map {
inline bool SparseComponentIDGrid::Add(const GameCore::Player::ComponentID & id, int x, int y) {
    return Add(id, y * m_uiWidth + x);
}
}
