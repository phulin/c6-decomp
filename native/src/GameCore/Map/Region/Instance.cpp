#include "Types/Vector.inl"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Region/RegionSplitter.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/Pathfinder/Instance.hpp"
#include "GameCore/Map/Region/Instance.hpp"
#include "GameCore/PlotCoord.hpp"

// Linux XP2 RVA 0x2d02890
void GameCore::Map::Region::Instance::Reset() {
}

// Linux XP2 RVA 0x2d02a00
void GameCore::Map::Region::Instance::Uninitialize() {
}

// Linux XP2 RVA 0x2002a60
GameCore::IDType GameCore::Map::Region::Instance::GetID() const {
    return m_id;
}

// Linux XP2 RVA 0x2127a80
int GameCore::Map::Region::Instance::GetPlotCount() const {
    return m_plotCount;
}

namespace GameCore::Map::Region {

// Linux XP2 RVA 0x2d029e0
Instance::~Instance() = default;

} // namespace GameCore::Map::Region

namespace GameCore::Map {

// Linux XP2 RVA 0x2d029f0
void Region::Instance::Initialize(GameCore::IDType id) {
    m_id = id;
}

// Linux XP2 RVA 0x2d02a10
void Region::Instance::ChangePlotCount(int delta) {
    m_plotCount += delta;
}

// Linux XP2 RVA 0x2127a70
GameCore::IDType Region::Instance::GetArea() const {
    return m_area;
}

// Linux XP2 RVA 0x2d02a20
void Region::Instance::SetArea(GameCore::IDType area) {
    m_area = area;
}

// Linux XP2 RVA 0x2127e90
GameCore::Map::Region::Instance::const_iterator Region::Instance::begin() const {
    return m_joinedRegions.begin();
}

// Linux XP2 RVA 0x2127ea0
GameCore::Map::Region::Instance::const_iterator Region::Instance::end() const {
    return m_joinedRegions.end();
}

} // namespace GameCore::Map

namespace GameCore::Map {

// Linux XP2 RVA 0x2d02b60
GameCore::IDType Region::Instance::GetLink(uint link) const {
    return m_joinedRegions[link];
}

} // namespace GameCore::Map

namespace GameCore::Map::Region {

// Linux XP2 RVA 0x2d02980
Instance::Instance() : m_plotCount(0), m_chokepoint(false), m_area(~0u), m_eContinentType(ContinentTypes{-1}) {
    m_joinedRegions.reserve(4);
}

void Instance::SetID(IDType id) { m_id = id; }

} // namespace GameCore::Map::Region
