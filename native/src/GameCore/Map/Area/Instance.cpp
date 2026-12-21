#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/IndexList.inl"
#include <algorithm>
#include <cstring>
#include <numeric>
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Map/Functions.hpp"
#include "GameCore/Map/Area/Instance.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Cache/Map/Instance.hpp"
#include "GameCore/Cache/Map/Plot/Instance.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/TerrainClass.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Map/CityContainer.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Route/Builder.hpp"
#include "GameCore/Pathfinder/Instance.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameEffects/PlotYieldData.hpp"

namespace GameCore::Map::Area {

// Linux XP2 RVA 0x2d01470
void Instance::Initialize(uint iID, bool bWater) {
    Reset();
    m_iID = iID;
    m_bWater = bWater;
}

// Linux XP2 RVA 0x2d01490
void Instance::Uninitialize() { Reset(); }

} // namespace GameCore::Map::Area

namespace GameCore::Map::Area {

// Linux XP2 RVA 0x2d01350
Instance::Instance() = default;

// Linux XP2 RVA 0x2d01420
Instance::~Instance() = default;

} // namespace GameCore::Map::Area

namespace GameCore::Map {

// Linux XP2 RVA 0x2003570
int Area::Instance::GetID() const {
    return m_iID;
}

// Linux XP2 RVA 0x2cc5470
bool Area::Instance::IsWater() const {
    return m_bWater;
}

// Linux XP2 RVA 0x2bd0eb0
bool Area::Instance::IsMountains() const {
    return m_bMountains;
}

// Linux XP2 RVA 0x2d01530
void Area::Instance::SetMountains(bool bValue) {
    m_bMountains = bValue;
}

// Linux XP2 RVA 0x2cc5480
bool Area::Instance::IsCanyons() const {
    return m_bCanyons;
}

// Linux XP2 RVA 0x2d01540
void Area::Instance::SetCanyons(bool bValue) {
    m_bCanyons = bValue;
}

// Linux XP2 RVA 0x2127c30
int Area::Instance::GetPlotCount() const {
    return m_iPlotCount;
}

// Linux XP2 RVA 0x2d014f0
void Area::Instance::ChangePlotCount(int iChange) {
    m_iPlotCount += iChange;
}

// Linux XP2 RVA 0x2127c40
int Area::Instance::GetCoastalPlotCount() const {
    return m_iCoastalPlotCount;
}

// Linux XP2 RVA 0x2d01500
void Area::Instance::ChangeCoastalPlotCount(int iChange) {
    m_iCoastalPlotCount += iChange;
}

// Linux XP2 RVA 0x2cc5520
int Area::Instance::GetCoastalHillMountainCount() const {
    return m_iCoastalHillMtnCount;
}

// Linux XP2 RVA 0x2d01510
void Area::Instance::ChangeCoastalHillMountainCount(int iChange) {
    m_iCoastalHillMtnCount += iChange;
}

// Linux XP2 RVA 0x2cc5460
int Area::Instance::GetRiverEdgeCount() const {
    return m_iRiverEdgeCount;
}

// Linux XP2 RVA 0x2d01520
void Area::Instance::ChangeRiverEdgeCount(int iChange) {
    m_iRiverEdgeCount += iChange;
}

// Linux XP2 RVA 0x2cc54c0
int Area::Instance::GetResourceCount(GameCore::ResourceTypes eResource) const {
    return m_aiResourceCount[static_cast<uint>(eResource)];
}

// Linux XP2 RVA 0x2d01550
void Area::Instance::ChangeResourceCount(GameCore::ResourceTypes eResource, int iChange) {
    if (eResource != GameCore::ResourceTypes::NO_RESOURCE)
        m_aiResourceCount[static_cast<uint>(eResource)] += iChange;
}

// Linux XP2 RVA 0x2cc5500
int Area::Instance::GetTotalNaturalWonders() const {
    return m_iNaturalWonderCount;
}

// Linux XP2 RVA 0x2d015e0
void Area::Instance::ChangeNaturalWonderCount(int iChange) {
    m_iNaturalWonderCount += iChange;
}

// Linux XP2 RVA 0x2cc54e0
int Area::Instance::GetImprovementCount(GameCore::ImprovementTypes eImprovement) const {
    return m_aiImprovementCount[static_cast<uint>(eImprovement)];
}

// Linux XP2 RVA 0x2d01570
void Area::Instance::ChangeImprovementCount(GameCore::ImprovementTypes eImprovement, int iChange) {
    if (eImprovement != GameCore::ImprovementTypes::NO_IMPROVEMENT)
        m_aiImprovementCount[static_cast<uint>(eImprovement)] += iChange;
}

// Linux XP2 RVA 0x2cc5510
const GameCore::Map::Area::Boundaries & Area::Instance::GetBoundaries() const {
    return m_Boundaries;
}

// Linux XP2 RVA 0x2d015f0
void Area::Instance::SetBoundaries(const GameCore::Map::Area::Boundaries & newBoundaries) {
    m_Boundaries = newBoundaries;
}

} // namespace GameCore::Map

namespace GameCore::Map::Area {

// Linux XP2 RVA 0x2cc5490
bool Instance::HasNoFlatCoast() const {
    return GetCoastalPlotCount() == GetCoastalHillMountainCount();
}

// Linux XP2 RVA 0x2d014a0
int Instance::GetTotalResources() const {
    const int * end = m_aiResourceCount.end();
    int total = 0;
    for (const int * value = m_aiResourceCount.begin(); value != end; ++value)
        total += *value;
    return total;
}

// Linux XP2 RVA 0x2d01590
int Instance::GetTotalImprovements() const {
    const int * end = m_aiImprovementCount.end();
    int total = 0;
    for (const int * value = m_aiImprovementCount.begin(); value != end; ++value)
        total += *value;
    return total;
}

// Linux XP2 RVA 0x2d01600
void Instance::GetTopAndBottomLatitudes(int * piTopLatitude, int * piBottomLatitude) const {
    const auto* map = Context::Globals::GetMap();
    const int height = map->GetGridHeight();
    const bool vertical = !map->IsWrapX() && map->IsWrapY();
    const int top = vertical ? m_Boundaries.m_iEastEdge : m_Boundaries.m_iNorthEdge;
    const int bottom = vertical ? m_Boundaries.m_iWestEdge : m_Boundaries.m_iSouthEdge;
    int topPercent = top * 100;
    int bottomPercent = bottom * 100;
    topPercent /= height;
    bottomPercent /= height;
    const int north = map->GetTopLatitude();
    const int south = map->GetBottomLatitude();
    const int span = north - south;
    const int topLatitude = std::abs(topPercent * span / 100 + south);
    const int bottomLatitude = std::abs(bottomPercent * span / 100 + south);
    if (piTopLatitude) *piTopLatitude = topLatitude;
    if (piBottomLatitude) *piBottomLatitude = bottomLatitude;
}

// Linux XP2 RVA 0x2d016f0
int Instance::GetAreaMaxLatitude() const {
    int top, bottom;
    GetTopAndBottomLatitudes(&top, &bottom);
    return top <= bottom ? bottom : top;
}

// Linux XP2 RVA 0x2d01710
int Instance::GetAreaMinLatitude() const {
    int top, bottom;
    GetTopAndBottomLatitudes(&top, &bottom);
    return std::min(bottom, top);
}

} // namespace GameCore::Map::Area

namespace GameCore::Map::Area {

// Linux XP2 RVA 0x2d011d0
void Instance::Reset() {
    m_bWater = false;
    m_bMountains = false;
    m_bCanyons = false;
    auto * const resetFields = &m_iPlotCount;
    auto * const yieldModifiers = m_aaiYieldRateModifier;
    std::memset(resetFields, 0,
                sizeof(m_iPlotCount) * 10 + sizeof(m_aiUnitsPerPlayer) * 4);
    std::for_each(yieldModifiers, yieldModifiers + 64,
                  [](GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<
                      GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>& modifiers) {
                      modifiers.Reset(0);
                  });
    std::fill_n(m_aiRevealedPlotCount, 64, 0);
    m_aiResourceCount.clear();
    m_aiImprovementCount.clear();
    m_Boundaries.m_iNorthEdge = m_Boundaries.m_iSouthEdge = 0;
    m_Boundaries.m_iEastEdge = m_Boundaries.m_iWestEdge = 0;
    if (const auto count = Definitions::GetResourceDefinitions().GetCount()) {
        m_aiResourceCount.clear();
        m_aiResourceCount.resize(count, 0);
    }
    if (const auto count = Definitions::GetImprovementDefinitions().GetCount()) {
        m_aiImprovementCount.clear();
        m_aiImprovementCount.resize(count, 0);
    }
}

} // namespace GameCore::Map::Area
