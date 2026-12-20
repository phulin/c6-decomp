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

namespace GameCore::Map {

// Linux XP2 RVA 0x2cfbce0
const GameCore::Map::FloatCoord & RegionCell::Center() const {
    return m_hexCoord;
}

// Linux XP2 RVA 0x2cfc6d0
GameCore::FixedPoint RegionCell::Radius() const {
    return m_radius;
}

// Linux XP2 RVA 0x2cfbcf0
void RegionCell::AddFace(uint face) {
    m_regionFaces.push_back(static_cast<int>(face));
}

// Linux XP2 RVA 0x2cfbdf0
void RegionCell::LinkTo(uint cell) {
    m_linkedCells.push_back(static_cast<int>(cell));
}

// Linux XP2 RVA 0x2cfc6c0
uint RegionCell::Order() const {
    return m_linkedCells.size();
}

// Linux XP2 RVA 0x2cfc720
int RegionCell::GetLink(uint link) const {
    return m_linkedCells[link];
}

// Linux XP2 RVA 0x2cfc730
void RegionCell::MakeRegionNode() {
    m_isRegion = true;
}

// Linux XP2 RVA 0x2cfc500
bool RegionCell::IsRegion() const {
    return m_isRegion;
}

// Linux XP2 RVA 0x2cfc4f0
bool RegionCell::IsChokePoint() const {
    return m_isChokePoint;
}

// Linux XP2 RVA 0x2cfc790
void RegionCell::MarkPruned() {
    m_hasBeenPruned = true;
}

// Linux XP2 RVA 0x2cfc780
bool RegionCell::HasBeenPruned() const {
    return m_hasBeenPruned;
}

} // namespace GameCore::Map
