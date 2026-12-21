#include <algorithm>

#include "GameCore/Context/Globals.hpp"
#include "Types/Vector.inl"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Region/Chokepoint.hpp"
#include "GameCore/Map/Region/Container.hpp"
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

// Linux XP2 RVA 0x2d02a30
bool Region::Instance::IsChokepoint(const GameCore::PlotCoord & plot) const {
    auto link = m_joinedRegions.begin();
    const auto end = m_joinedRegions.end();
    for (; link != end; ++link) {
        if (GameCore::Context::Globals::GetMap()->GetRegions().GetChokepoint(*link)->Contains(plot)) {
            return true;
        }
    }
    return false;
}

// Linux XP2 RVA 0x2d02aa0
void Region::Instance::JoinTo(GameCore::IDType region) {
    if (std::find(m_joinedRegions.begin(), m_joinedRegions.end(), region) == m_joinedRegions.end()) {
        m_joinedRegions.push_back(region);
    }
}

// Linux XP2 RVA 0x2d02b00
void Region::Instance::BreakLinkTo(GameCore::IDType region) {
    auto newEnd = std::remove(m_joinedRegions.begin(), m_joinedRegions.end(), region);
    const uint newSize = newEnd - m_joinedRegions.begin();
    m_joinedRegions.resize(newSize);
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

} // namespace GameCore::Map::Region
