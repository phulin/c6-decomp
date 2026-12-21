#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Region/AreaContinentPair.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/Pathfinder/Instance.hpp"
#include "GameCore/Map/Region/RegionSplitter.hpp"
#include "Hex/DynamicHexGrid.inl"
#include "Types/DynamicArray.inl"

// Linux XP2 RVA 0x2d075e0
GameCore::Map::Region::RegionSplitter::MarkData::MarkData() : mMark(254) {}

// Linux XP2 RVA 0x2d090a0
GameCore::Map::Region::RegionSplitter::MarkData::MarkData(uint8 mark) : mMark(mark) {}

namespace GameCore::Map::Region {

// Linux XP2 RVA 0x2d07140
RegionSplitter::~RegionSplitter() = default;

} // namespace GameCore::Map::Region

namespace GameCore::Map {

// Linux XP2 RVA 0x2d06b00
HEXVec_i Region::RegionSplitter::ToHexFromGrid(FGXInt2 i2Pos) {
    return m_kTerrainGrid.ToHexFromGrid(i2Pos);
}

} // namespace GameCore::Map
