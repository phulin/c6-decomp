#include "GameCore/PlayerCulture/Reflection/SlotValuePair.hpp"
#include "Types/LinearAlloc/DefaultInline.inl"
#include "GameCore/PlotCoord.hpp"
#include "Types/Vector.inl"
#include "GameCore/Map/Region/Chokepoint.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Region/RegionSplitter.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/Pathfinder/Instance.hpp"
#include "GameCore/Map/Hexspace/Functions.hpp"
#include "Hex/Functions.hpp"
#include "HEXVec.hpp"

#include <algorithm>
#include <cstdlib>

namespace GameCore::Map::Region {

// Linux XP2 RVA 0x2d02c00
void Chokepoint::Initialize(GameCore::IDType iID, const GameCore::PlotCoord & endPointA, const GameCore::PlotCoord & endPointB) {
    m_initialized = true;
    m_id = iID;
    m_endPoints.resize(2);
    m_endPoints[0] = endPointA;
    m_endPoints[1] = endPointB;

    GameCore::PlotCoord a(GameCore::Map::Hexspace::PlotXToX(endPointA), endPointA.y);
    GameCore::PlotCoord b(GameCore::Map::Hexspace::PlotXToX(endPointB), endPointB.y);
    if (a.x > b.x || (a.x == b.x && a.y > b.y)) std::swap(a, b);

    const auto d = b - a;
    int steps = std::max(std::abs(d.x), std::max(std::abs(d.y), std::abs(d.x + d.y)));

    HEXVec difference(static_cast<float>(d.x), static_cast<float>(d.y));
    HEXVec step(difference.x / steps, difference.y / steps);
    HEXVec point(static_cast<float>(a.x), static_cast<float>(a.y));
    auto & chokepoints = m_chokepoints;
    if (steps <= 0) return;
    for (int i = 0; i < steps; ++i) {
        point.x += step.x;
        point.y += step.y;
        point.z = -point.x - point.y;

        HEXVec rounded = Hex::Round(HEXVec(point));
        GameCore::PlotCoord tile(
            GameCore::Map::Hexspace::XToPlotX(static_cast<int>(rounded.x), static_cast<int>(rounded.y)),
            static_cast<int>(rounded.y));
        if (tile != endPointA && tile != endPointB) {
            const auto it = std::find(chokepoints.begin(), chokepoints.end(), tile);
            if (it == chokepoints.end()) chokepoints.push_back(tile);
        }
    }
}

// Linux XP2 RVA 0x2d02ed0
bool Chokepoint::JoinRegion(GameCore::IDType region) {
    if (m_joinedAreas.size() == 2) return false;

    const auto it = std::find(m_joinedAreas.begin(), m_joinedAreas.end(), region);
    if (it == m_joinedAreas.end()) m_joinedAreas.push_back(region);
    return true;
}

// Linux XP2 RVA 0x2d03030
bool Chokepoint::Contains(const GameCore::PlotCoord & test) const {
    for (const GameCore::PlotCoord & it : m_chokepoints) {
        if (it == test) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2d02970
void Chokepoint::Reset() { Uninitialize(); }

} // namespace GameCore::Map::Region

namespace GameCore::Map::Region {

// Linux XP2 RVA 0x2d02b70
Chokepoint::Chokepoint() : m_initialized(false), m_id(~0u) {}

// Linux XP2 RVA 0x2d02bd0
Chokepoint::~Chokepoint() = default;

} // namespace GameCore::Map::Region

namespace GameCore::Map {

// Linux XP2 RVA 0x2d02ec0
void Region::Chokepoint::SetID(GameCore::IDType iID) {
    m_id = iID;
}

// Linux XP2 RVA 0x2d063d0
GameCore::IDType Region::Chokepoint::GetID() const {
    return m_id;
}

// Linux XP2 RVA 0x2d06460
uint Region::Chokepoint::NumRegions() const {
    return m_joinedAreas.size();
}

} // namespace GameCore::Map

namespace GameCore::Map {

// Linux XP2 RVA 0x2d071d0
const GameCore::PlotCoord & Region::Chokepoint::GetStart() const {
    return m_endPoints[0];
}

// Linux XP2 RVA 0x2d071e0
const GameCore::PlotCoord & Region::Chokepoint::GetEnd() const {
    return m_endPoints[1];
}

} // namespace GameCore::Map

namespace GameCore::Map::Region {

// Linux XP2 RVA 0x2d02e90
void Chokepoint::Uninitialize() {
    m_initialized = false;
    m_id = ~0u;
    m_endPoints.clear();
    m_joinedAreas.clear();
    m_chokepoints.clear();
}

// Linux XP2 RVA 0x2127eb0
GameCore::IDType Chokepoint::GetFront() const {
    return m_joinedAreas[0];
}

// Linux XP2 RVA 0x2127ec0
GameCore::IDType Chokepoint::GetBack() const {
    return m_joinedAreas[1];
}

} // namespace GameCore::Map::Region
