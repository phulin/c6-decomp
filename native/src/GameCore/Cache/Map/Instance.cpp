#include "GameCore/Cache/Map/Instance.hpp"
#include "GameCore/Cache/City/EventStream/Entry.hpp"
#include "GameCore/Cache/Context/Instance.hpp"
#include "GameCore/Cache/District/EventStream/Entry.hpp"
#include "GameCore/Cache/Game/Instance.hpp"
#include "GameCore/Cache/Map/Component/IInstance.hpp"
#include "GameCore/Cache/Map/EventStream/PlotEntry.hpp"
#include "GameCore/Cache/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Cache/Map/Plot/Instance.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Map/Area/Container.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Landmass/Container.hpp"
#include "GameCore/Map/Reflection/Constants1.hpp"
#include "GameCore/Map/Region/Container.hpp"
#include "GameCore/PlotCoord.hpp"

namespace GameCore::Cache::Map {

// Linux XP2 RVA 0x27226f0
const GameCore::Cache::Map::Player::Visibility::Instance & Instance::GetPlayerVisibility(GameCore::PlayerTypes ePlayer) const {
    return m_kPlayerVisibility.GetVisibility(ePlayer);
}

// Linux XP2 RVA 0x2722700
const GameCore::Cache::Map::Player::Visibility::Manager & Instance::GetPlayerVisibility() const {
    return m_kPlayerVisibility;
}

// Linux XP2 RVA 0x2722760
GameCore::Cache::Map::Player::Visibility::Instance & Instance::EditPlayerVisibility(GameCore::PlayerTypes ePlayer) {
    return m_kPlayerVisibility.EditVisibility(ePlayer);
}

// Linux XP2 RVA 0x2722770
GameCore::Cache::Map::Player::Visibility::Manager & Instance::EditPlayerVisibility() {
    return m_kPlayerVisibility;
}

// Linux XP2 RVA 0x2799360
const GameCore::Cache::Map::CityPlots & Instance::GetCityPlots() const {
    return m_kCityPlots;
}

// Linux XP2 RVA 0x27c2ee0
bool Instance::IsKindOf(uint uiType) const {
    return uiType == 0x49ec56a8;
}

// Linux XP2 RVA 0x27c2ef0
bool Instance::IsFinalKindOf(uint uiType) const {
    return uiType == 0x49ec56a8;
}

// Linux XP2 RVA 0x27c3940
void Instance::Get(GameCore::Map::Reflection::Counts1 * pkData, bool bOnlyChanged) const {
    *pkData = m_kCounts;
}

// Linux XP2 RVA 0x27c3950
void Instance::Get(GameCore::Map::Reflection::Resources1 * pkData, bool bOnlyChanged) const {
    pkData->m_aiLandResourceCount = m_kResources.m_aiLandResourceCount;
    pkData->m_aiResourceCount = m_kResources.m_aiResourceCount;
}

// Linux XP2 RVA 0x27c3ab0
int Instance::GetResourceCount(GameCore::ResourceTypes eIndex) const {
    return m_kResources.m_aiResourceCount[unsigned(eIndex)];
}

// Linux XP2 RVA 0x27c3ac0
int Instance::GetLandResourceCount(GameCore::ResourceTypes eIndex) const {
    return m_kResources.m_aiLandResourceCount[unsigned(eIndex)];
}

// Linux XP2 RVA 0x27c3c40
void Instance::RegisterComponents() {
    if (m_pkParent) EditParent().EditParent().RegisterComponents(0x9946ba81);
}

// Linux XP2 RVA 0x27c42d0
const GameCore::Cache::Map::UnitContainer & Instance::GetUnits() const {
    return m_kUnits;
}

// Linux XP2 RVA 0x27c42e0
GameCore::Cache::Map::UnitContainer & Instance::EditUnits() {
    return m_kUnits;
}

// Linux XP2 RVA 0x27c42f0
const GameCore::Cache::Map::CityContainer & Instance::GetCities() const {
    return m_kCities;
}

// Linux XP2 RVA 0x27c4300
GameCore::Cache::Map::CityContainer & Instance::EditCities() {
    return m_kCities;
}

// Linux XP2 RVA 0x27c4310
int Instance::GetLandPlotCount() const {
    return m_kCounts.m_iLandPlots;
}

// Linux XP2 RVA 0x27c4320
int Instance::GetOwnedPlotCount() const {
    return m_kCounts.m_iOwnedPlots;
}

// Linux XP2 RVA 0x27c4330
int Instance::GetNaturalWonderCount() const {
    return m_kCounts.m_iNaturalWonderCount;
}

} // namespace GameCore::Cache::Map
