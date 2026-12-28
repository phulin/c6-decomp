#include "RecycledIDContainer.inl"
#include "GameCore/IndexList.inl"
#include "ASL/StdLib/Sort.inl"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Cache/Map/Instance.hpp"
#include "GameCore/Cache/Map/Plot/Instance.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/TerrainClass.hpp"
#include "GameCore/Map/CityContainer.hpp"
#include "GameCore/Map/Functions.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Route/Builder.hpp"
#include "GameCore/Pathfinder/Instance.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameEffects/PlotYieldData.hpp"
#include "GameCore/Map/Area/Container.inl"
#include "GameCore/Map/Area/Instance.inl"
#include "GameCore/Map/Instance.hpp"
#include "au/GameCore/Map/Area/Container.cpp.h"



namespace GameCore::Map::Area {


} // namespace GameCore::Map::Area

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
