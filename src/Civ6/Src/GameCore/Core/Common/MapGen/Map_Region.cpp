#include <algorithm>

#include "CivTech/Libs/Math/Common/Math_Hex.h"

#include "CivTech/Libs/Math/Common/Math_HexGrid.h"

#include "CivTech/Libs/Math/SSE/Math_Scalar_SSE.h"

#include "CivTech/Libs/Math/Common/Math_Scalar.h"

#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"

#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.h"

#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"

#include "CivTech/Libs/AutoVariable/FAutoVariable.h"

#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.h"

#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.h"

#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"

#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"

#include "CivTech/Libs/String/Common/String_Base.h"

#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/String/Common/String_Buffer.h"

#include "CivTech/Libs/Types/Types_Array.h"

#include "CivTech/Libs/Types/Types_Vector.h"

#include "CivTech/Libs/Types/Types_Pair.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"

#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"

#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"

#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/MapGen/Region_Container.h"

#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"

#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Instance.h"

#include "Civ6/Src/GameCore/Shared/GameAttribute.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"

#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"

#include "Civ6/Src/GameCore/Shared/Reflection_BaseInstance.h"

#include "CivTech/Libs/Localization/include/Localization.h"

#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"

#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"

#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"

#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"

#include "CivTech/Libs/Types/Types_FastDelegate.h"

#include "CivTech/Libs/AutoVariable/FAutoArchive.h"

#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"

#include "CivTech/Libs/Types/Types_BlockAllocator.h"

#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.h"

namespace Serialization {

static const int CurrentVersion = 1;

} // namespace Serialization

#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerCulture_Reflection.h"

#include "Civ6/Src/GameCore/Core/Common/Map_Utility.h"

#include <cstdlib>

#include "CivTech/Libs/Types/Types_BaseMath.h"

namespace Serialization {

// Linux XP2 RVA 0x2d027d0
OStream& operator<<(OStream& stream, const GameCore::Map::Region::Instance& value) {
    stream << CurrentVersion;
    stream << value.m_id;
    stream << value.m_plotCount;
    stream << value.m_chokepoint;
    stream << value.m_area;
    stream << value.m_joinedRegions;
    return stream;
}

// Linux XP2 RVA 0x2d02830
IStream& operator>>(IStream& stream, GameCore::Map::Region::Instance& value) {
    int version;
    stream >> version;
    stream >> value.m_id;
    stream >> value.m_plotCount;
    stream >> value.m_chokepoint;
    stream >> value.m_area;
    stream >> value.m_joinedRegions;
    return stream;
}

// Linux XP2 RVA 0x2d028a0
OStream& operator<<(OStream& stream, const GameCore::Map::Region::Chokepoint& value) {
    stream << CurrentVersion;
    stream << value.m_id;
    stream << value.m_initialized;
    stream << value.m_endPoints;
    stream << value.m_chokepoints;
    stream << value.m_joinedAreas;
    return stream;
}

// Linux XP2 RVA 0x2d02900
IStream& operator>>(IStream& stream, GameCore::Map::Region::Chokepoint& value) {
    value.Reset();
    int version;
    stream >> version;
    stream >> value.m_id;
    stream >> value.m_initialized;
    stream >> value.m_endPoints;
    stream >> value.m_chokepoints;
    stream >> value.m_joinedAreas;
    return stream;
}

} // namespace Serialization

namespace GameCore::Map::Region {

// Linux XP2 RVA 0x2d02980
Instance::Instance() : m_plotCount(0), m_chokepoint(false), m_area(~0u), m_eContinentType(static_cast<ContinentTypes>(-1)) {
    m_joinedRegions.reserve(4);
}

} // namespace GameCore::Map::Region

namespace GameCore::Map {

// Linux XP2 RVA 0x2d029f0
void Region::Instance::Initialize(GameCore::IDType id) {
    m_id = id;
}

} // namespace GameCore::Map

namespace GameCore::Map::Region {

Chokepoint::~Chokepoint() = default;

} // namespace GameCore::Map::Region

// Linux XP2 RVA 0x2d02890
void GameCore::Map::Region::Instance::Reset() {
}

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
    for (const auto& link : m_joinedRegions) {
        if (GameCore::Context::Globals::GetMap()->GetRegions().GetChokepoint(link)->Contains(plot)) {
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

// Linux XP2 RVA 0x2d02b60
GameCore::IDType Region::Instance::GetLink(uint link) const {
    return m_joinedRegions[link];
}

} // namespace GameCore::Map

namespace GameCore::Map::Region {

// Linux XP2 RVA 0x2d02b70
Chokepoint::Chokepoint() : m_initialized(false), m_id(~0u) {}

Instance::~Instance() = default;

} // namespace GameCore::Map::Region

void GameCore::Map::Region::Instance::Uninitialize() {
}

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

// Linux XP2 RVA 0x2d02e90
void Chokepoint::Uninitialize() {
    m_initialized = false;
    m_id = ~0u;
    m_endPoints.clear();
    m_joinedAreas.clear();
    m_chokepoints.clear();
}

// Linux XP2 RVA 0x2d02970
void Chokepoint::Reset() { Uninitialize(); }

} // namespace GameCore::Map::Region

namespace GameCore::Map {

// Linux XP2 RVA 0x2d02ec0
void Region::Chokepoint::SetID(GameCore::IDType iID) {
    m_id = iID;
}

} // namespace GameCore::Map

namespace GameCore::Map::Region {

// Linux XP2 RVA 0x2d02ed0
bool Chokepoint::JoinRegion(GameCore::IDType region) {
    if (m_joinedAreas.size() == 2) return false;

    const auto it = std::find(m_joinedAreas.begin(), m_joinedAreas.end(), region);
    if (it == m_joinedAreas.end()) m_joinedAreas.push_back(region);
    return true;
}

} // namespace GameCore::Map::Region

// Linux XP2 RVA 0x2d03240

namespace GameCore {

template TPlotCoord2<int> TPlotCoord2<int>::operator-(TPlotCoord2<int>) const;

} // namespace GameCore
