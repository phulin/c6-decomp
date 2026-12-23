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
#include "GameCore/Map/Area/Container.hpp"
#include "GameCore/Map/Area/Instance.inl"
#include "GameCore/Map/Instance.hpp"

// Linux XP2 RVA 0x2cec5a0
void GameCore::Map::Area::Container::Initialize() {
}

namespace GameCore::Map::Area {

// Linux XP2 RVA 0x2cec5b0
Container::~Container() = default;

} // namespace GameCore::Map::Area

namespace GameCore::Map {

// Linux XP2 RVA 0x2cec590
Area::Container::Container(GameCore::Map::Instance * pkParent) : m_pkParent(pkParent) {}

// Linux XP2 RVA 0x2cc5b20
int Area::Container::GetCount() const {
    return m_kAreas.Size();
}

// Linux XP2 RVA 0x2cec7d0
const GameCore::Map::Area::Instance * Area::Container::Get(int iID) const {
    return m_kAreas.Find(iID);
}

// Linux XP2 RVA 0x2cec7e0
GameCore::Map::Area::Instance * Area::Container::Get(int iID) {
    return m_kAreas.Find(iID);
}

// Linux XP2 RVA 0x2cec820
void Area::Container::Remove(int iID) {
    m_kAreas.Remove(iID);
}

// Linux XP2 RVA 0x2d064d0
const GameCore::Map::Area::AreaArray & Area::Container::GetAreas() const {
    return m_kAreas;
}

// Linux XP2 RVA 0x2cecaf0
void Area::Container::Clear() {
    m_kAreas.Clear();
}

} // namespace GameCore::Map

namespace GameCore::Map {

// Linux XP2 RVA 0x2cec830
const GameCore::Map::Area::Instance * Area::Container::First(int * pIterIdx, bool bRev) const {
    return bRev ? m_kAreas.EndIndex(pIterIdx) : m_kAreas.BeginIndex(pIterIdx);
}

// Linux XP2 RVA 0x2cec850
GameCore::Map::Area::Instance * Area::Container::First(int * pIterIdx, bool bRev) {
    return bRev ? m_kAreas.EndIndex(pIterIdx) : m_kAreas.BeginIndex(pIterIdx);
}

// Linux XP2 RVA 0x2cec870
const GameCore::Map::Area::Instance * Area::Container::Next(int * pIterIdx, bool bRev) const {
    return bRev ? m_kAreas.PrevIndex(pIterIdx) : m_kAreas.NextIndex(pIterIdx);
}

// Linux XP2 RVA 0x2cec890
GameCore::Map::Area::Instance * Area::Container::Next(int * pIterIdx, bool bRev) {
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

// Linux XP2 RVA 0x2cec660
int Container::GetImprovementCount(GameCore::ImprovementTypes eImprovement) const {
    int count = 0;
    for (auto it = m_kAreas.Begin(); it != m_kAreas.End(); ++it)
        count += it->GetImprovementCount(eImprovement);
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
    if (static_cast<int>(m_kAreas.Size()) < n) return -1;

    eastl::vector<int> aSizes;
    aSizes.reserve(m_kAreas.Size());
    for (auto& kArea : m_kAreas) {
        if (bMustBeLand && kArea.IsWater()) continue;
        aSizes.push_back(kArea.GetPlotCount());
    }
    if (static_cast<int>(aSizes.size()) < n) return -1;

    ASL::StdLib::Sort::sort(aSizes.begin(), aSizes.end(),
        // Linux XP2 RVA 0x2cecfe0
        [](int a, int b) { return a > b; });
    return aSizes[n - 1];
}

} // namespace GameCore::Map::Area
