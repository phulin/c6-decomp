#pragma once
#include "GameCore/Map/Region/RegionSplitter.hpp"
#include "HEXVec_i.inl"
namespace GameCore::Map::Region {
inline RegionSplitter::~RegionSplitter() = default;
}
namespace GameCore::Map::Region {
inline void RegionSplitter::SetFloodfillSeedLocation(
    uint nPosition, HEXVec_i hiSeed, MarkGrid &kGrid, uint8 mMark) {
    m_aStack[nPosition] = hiSeed;
    kGrid.GetValue(hiSeed).mMark = mMark;
}
}
namespace GameCore::Map {
inline HEXVec_i Region::RegionSplitter::ToHexFromGrid(FGXInt2 i2Pos) {
    return m_kTerrainGrid.ToHexFromGrid(i2Pos);
}
}
