#include "GameCore/Map/RegionCell.hpp"
#include "GameCore/Map/MapAnalysis.hpp"
#include "GameCore/Map/Region/RegionSplitter.hpp"

namespace GameCore::Map {

// Linux XP2 RVA 0x2cf4dc0
RegionCell::RegionCell(GameCore::Map::RegionCell && other) {
    *this = std::move(other);
}

} // namespace GameCore::Map

namespace GameCore::Map {

// Linux XP2 RVA 0x2cf4d20
RegionCell::RegionCell() = default;

} // namespace GameCore::Map
