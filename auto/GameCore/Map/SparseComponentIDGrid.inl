#pragma once
#include "GameCore/Map/SparseComponentIDGrid.hpp"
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
