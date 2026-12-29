#include "Civ6/Src/GameCore/Core/Common/MapGen/Area_Container.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "au/Serialization/GameCore/Map/Area/Container.cpp.h"

namespace Serialization {

static const int CurrentVersion_Map_Area_Container = 1;

// Linux XP2 RVA 0x2cec530
OStream& operator<<(OStream& stream, const GameCore::Map::Area::Container& value) {
    stream << CurrentVersion_Map_Area_Container;
    stream << value.m_kAreas;
    return stream;
}

// Linux XP2 RVA 0x2cec560
IStream& operator>>(IStream& stream, GameCore::Map::Area::Container& value) {
    int version;
    stream >> version;
    stream >> value.m_kAreas;
    return stream;
}

} // namespace Serialization

#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Reconstruction/src/ASL/StdLib/Sort.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TerrainClass.h"
#include "Civ6/Src/GameCore/Core/Common/Map_CityContainer.h"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/XP2/Common/Route_Builder.h"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_TeleportTo.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_PlotYields.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Area_Container.parts/Container.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Area.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "au/GameCore/Map/Area/Container.cpp.h"

namespace GameCore::Map {

// Linux XP2 RVA 0x2cec590
Area::Container::Container(GameCore::Map::Instance * pkParent) : m_pkParent(pkParent) {}

// Linux XP2 RVA 0x2cec7d0
const GameCore::Map::Area::Instance * Area::Container::Get(int iID) const {
    return m_kAreas.Find(iID);
}

} // namespace GameCore::Map

namespace GameCore::Map {

// Linux XP2 RVA 0x2cec830
const GameCore::Map::Area::Instance * Area::Container::First(int * pIterIdx, bool bRev) const {
    return bRev ? m_kAreas.EndIndex(pIterIdx) : m_kAreas.BeginIndex(pIterIdx);
}

// Linux XP2 RVA 0x2cec870
const GameCore::Map::Area::Instance * Area::Container::Next(int * pIterIdx, bool bRev) const {
    return bRev ? m_kAreas.PrevIndex(pIterIdx) : m_kAreas.NextIndex(pIterIdx);
}

} // namespace GameCore::Map

namespace GameCore::Map::Area {

// Linux XP2 RVA 0x2cec7f0
GameCore::Map::Area::Instance * Container::Add() {
    Instance* entry = nullptr;
    const auto id = m_kAreas.Add(&entry);
    entry->SetID(id);
    return entry;
}

// Linux XP2 RVA 0x2cec5c0
int Container::GetLandCount() const {
    int count = 0;
    for (auto it = m_kAreas.Begin(); it != m_kAreas.End(); ++it)
        if (!(*it).IsWater()) ++count;
    return count;
}

// Linux XP2 RVA 0x2cec700
int Container::GetCountOfSize(int iPlotCount, bool bMustBeLand) const {
    int count = 0;
    for (auto area : m_kAreas)
        if (area.GetPlotCount() >= iPlotCount && (!bMustBeLand || !area.IsWater())) ++count;
    return count;
}

// Linux XP2 RVA 0x2cec8b0
const GameCore::Map::Area::Instance * Container::FindBiggestArea(bool bWater) const {
    const Instance* largest = nullptr;
    int size = 0;
    for (auto it = m_kAreas.Begin(); it != m_kAreas.End(); ++it) {
        const Instance* area = &*it;
        if (area->IsWater() != bWater) continue;
        const int plots = area->GetPlotCount();
        largest = plots > size ? area : largest;
        size = plots >= size ? plots : size;
    }
    return largest;
}

// Linux XP2 RVA 0x2cec970
int Container::GetSizeNthSmallest(int n, bool bMustBeLand) {
    if (n > static_cast<int>(m_kAreas.Size())) return -1;

    eastl::vector<int> aSizes;
    aSizes.reserve(m_kAreas.Size());
    for (auto& kArea : m_kAreas) {
        if (bMustBeLand && kArea.IsWater()) continue;
        aSizes.push_back(kArea.GetPlotCount());
    }
    if (n > static_cast<int>(aSizes.size())) return -1;

    ASL::StdLib::Sort::sort(aSizes.begin(), aSizes.end(),
        // Linux XP2 RVA 0x2cecfe0
        [](int a, int b) { return a > b; });
    return aSizes[n - 1];
}

// Linux XP2 RVA 0x2cecaf0
void Container::Clear() {
    m_kAreas.Clear();
}

} // namespace GameCore::Map::Area

namespace GameCore::Map::Area {
Container::~Container() = default;
}
