#include <algorithm>

#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Region_Container.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Region_Builder.parts/RegionSplitter.hpp"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "au/GameCore/Map/Region/Instance.cpp.h"

namespace GameCore::Map {

// Linux XP2 RVA 0x2d02a10
void Region::Instance::ChangePlotCount(int delta) {
    m_plotCount += delta;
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

} // namespace GameCore::Map

namespace GameCore::Map::Region {

// Linux XP2 RVA 0x2d02980
Instance::Instance() : m_plotCount(0), m_chokepoint(false), m_area(~0u), m_eContinentType(static_cast<ContinentTypes>(-1)) {
    m_joinedRegions.reserve(4);
}

} // namespace GameCore::Map::Region

namespace GameCore::Map::Region {
Instance::~Instance() = default;
}

void GameCore::Map::Region::Instance::Uninitialize() {
}

#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerCulture_Reflection.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/DefaultInline.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Region_Builder.parts/RegionSplitter.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.h"
#include "CivTech/Libs/Math/Common/Math_Hex.h"
#include "CivTech/Libs/Math/Common/Math_Hex.parts/HEXVec.inl"
#include "au/GameCore/Map/Region/Chokepoint.cpp.h"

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

    const HEXVec step = HEXVec(static_cast<float>(d.x), static_cast<float>(d.y)) / steps;
    HEXVec point(static_cast<float>(a.x), static_cast<float>(a.y));
    auto & chokepoints = m_chokepoints;
    for (int i = 0; i < steps; ++i) {
        point.x += step.x;
        point.y += step.y;
        point.z = -point.x - point.y;

        {
            const HEXVec updated(point);
        }
        const HEXVec rounded = Hex::Round(point);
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

} // namespace GameCore::Map::Region

namespace GameCore::Map::Region {

// Linux XP2 RVA 0x2d02b70
Chokepoint::Chokepoint() : m_initialized(false), m_id(~0u) {}

} // namespace GameCore::Map::Region

namespace GameCore::Map {

// Linux XP2 RVA 0x2d02ec0
void Region::Chokepoint::SetID(GameCore::IDType iID) {
    m_id = iID;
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

} // namespace GameCore::Map::Region

namespace GameCore::Map::Region {
Chokepoint::~Chokepoint() = default;
}
