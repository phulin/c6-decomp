#include "Data/TypedVariantManager.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Functions.hpp"
#include "FAutoVariableAccess.inl"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Cache/Map/Instance.hpp"
#include "GameCore/Cache/Map/Plot/Instance.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/TerrainClass.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Map/Area/Builder.hpp"
#include "GameCore/Map/Area/Container.hpp"
#include "GameCore/Map/CityContainer.hpp"
#include "GameCore/Map/CityPlots.hpp"
#include "GameCore/Map/Continent/Instance.hpp"
#include "GameCore/Map/FeaturePlots.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/InitializationParameters.hpp"
#include "GameCore/Map/InstanceValues.hpp"
#include "GameCore/Map/Landmass/Builder.hpp"
#include "GameCore/Map/Landmass/Container.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Manager.hpp"
#include "GameCore/Map/Region/Builder.hpp"
#include "GameCore/Map/Region/Container.hpp"
#include "GameCore/Map/Resource/Builder.hpp"
#include "GameCore/Map/Route/Builder.hpp"
#include "GameCore/Map/StartPositioner.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/Pathfinder/Instance.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameEffects/PlotYieldData.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"

// Linux XP2 RVA 0x2a47f30
void GameCore::Map::Instance::Setup() {
}

namespace GameCore::Map {

// Linux XP2 RVA 0x2a48070
GameCore::Map::CityPlots & Instance::GetCityPlots() { return m_pkValues->m_kCityPlots; }

// Linux XP2 RVA 0x2a48080
GameCore::Map::FeaturePlots & Instance::EditFeaturePlots() { return m_pkValues->m_kFeaturePlots; }

// Linux XP2 RVA 0x2a48090
GameCore::Map::Player::Visibility::Manager & Instance::EditPlayerVisibility() { return m_pkValues->m_kPlayerVisibility; }

// Linux XP2 RVA 0x2a480a0
GameCore::Map::Area::Builder & Instance::GetAreaBuilder() { return m_pkValues->m_kAreaBuilder; }

// Linux XP2 RVA 0x2a480c0
GameCore::Map::Region::Builder & Instance::GetRegionBuilder() { return m_pkValues->m_kRegionBuilder; }

// Linux XP2 RVA 0x2a480d0
GameCore::Map::StartPositioner & Instance::GetStartPositioner() { return m_pkValues->m_kStartPositioner; }

// Linux XP2 RVA 0x2a48370
GameCore::Map::Continent::Instance * Instance::GetContinentInUse(GameCore::ContinentTypes type) {
    if (type == GameCore::ContinentTypes{-1}) return nullptr;
    auto it = EditContinents().begin();
    while (it != EditContinents().end()) {
        if (it->GetContinentType() == type) return &*it;
        ++it;
    }
    return nullptr;
}

// Linux XP2 RVA 0x2a483e0
GameCore::Map::Continent::Instance * Instance::AddContinentInUse(GameCore::ContinentTypes type) {
    if (type == GameCore::ContinentTypes{-1}) return nullptr;
    if (auto* existing = GetContinentInUse(type)) return existing;
    Continent::Instance entry;
    entry.SetContinentType(type);
    EditContinents().push_back(entry);
    return &EditContinents()[EditContinents().size() - 1];
}

// Linux XP2 RVA 0x2a485f0
GameCore::Map::Player::Visibility::Manager & Instance::GetPlayerVisibility() { return m_pkValues->m_kPlayerVisibility; }

// Linux XP2 RVA 0x2a48730
const GameCore::Map::Player::Visibility::Manager & Instance::GetPlayerVisibility() const { return m_pkValues->m_kPlayerVisibility; }

// Linux XP2 RVA 0x2a48760
const GameCore::Map::CityContainer & Instance::GetCities() const { return m_pkValues->m_kCities; }

// Linux XP2 RVA 0x2a48770
GameCore::Map::CityContainer & Instance::EditCities() { return m_pkValues->m_kCities; }

// Linux XP2 RVA 0x2a48800
GameCore::Map::Terrain::Builder & Instance::GetTerrainBuilder() { return m_pkValues->m_kTerrainBuilder; }

// Linux XP2 RVA 0x2a48810
const GameCore::Map::Terrain::Builder & Instance::GetTerrainBuilder() const { return m_pkValues->m_kTerrainBuilder; }

// Linux XP2 RVA 0x2a48850
const GameCore::Map::Area::Builder & Instance::GetAreaBuilder() const { return m_pkValues->m_kAreaBuilder; }

// Linux XP2 RVA 0x2a48870
const GameCore::Map::Region::Builder & Instance::GetRegionBuilder() const { return m_pkValues->m_kRegionBuilder; }

// Linux XP2 RVA 0x2a48880
const GameCore::Map::StartPositioner & Instance::GetStartPositioner() const { return m_pkValues->m_kStartPositioner; }

// Linux XP2 RVA 0x2a48890
const GameCore::Map::CityPlots & Instance::GetCityPlots() const { return m_pkValues->m_kCityPlots; }

// Linux XP2 RVA 0x2a488c0
const GameCore::Map::FeaturePlots & Instance::GetFeaturePlots() const { return m_pkValues->m_kFeaturePlots; }

// Linux XP2 RVA 0x2a496d0
bool Instance::IsKindOf(uint uiType) const { return uiType == 0; }

// Linux XP2 RVA 0x2a496e0
bool Instance::IsFinalKindOf(uint uiType) const { return uiType == 0; }

} // namespace GameCore::Map

namespace GameCore::Map {

// Linux XP2 RVA 0x2a49780
const GameCore::Map::Plot::Instance * Instance::GetPlotUnchecked(int iIndex) const {
    return &m_aPlots.get()[iIndex];
}

// Linux XP2 RVA 0x2a48740
const GameCore::Map::Player::Visibility::Instance & Instance::GetPlayerVisibility(GameCore::PlayerTypes ePlayer) const {
    return m_pkValues->m_kPlayerVisibility.GetVisibility(ePlayer);
}

// Linux XP2 RVA 0x2a48750
const GameCore::Map::UnitContainer & Instance::GetUnits() const {
    return m_kUnits.get();
}

// Linux XP2 RVA 0x2a488d0
GameCore::Map::UnitContainer & Instance::EditUnits() {
    return m_kUnits.edit();
}

// Linux XP2 RVA 0x2a48780
const GameCore::Map::Area::Container & Instance::GetAreas() const {
    return m_pkValues->m_kAreas;
}

// Linux XP2 RVA 0x2a48790
GameCore::Map::Area::Container & Instance::EditAreas() {
    return m_pkValues->m_kAreas;
}

// Linux XP2 RVA 0x2a487a0
const GameCore::Map::Continent::ContVector & Instance::GetContinents() const {
    return m_pkValues->m_kContinents;
}

// Linux XP2 RVA 0x2a487b0
GameCore::Map::Continent::ContVector & Instance::EditContinents() {
    return m_pkValues->m_kContinents;
}

// Linux XP2 RVA 0x2a487c0
const GameCore::Map::Landmass::Container & Instance::GetLandmasses() const {
    return m_pkValues->m_kLandmasses;
}

// Linux XP2 RVA 0x2a487d0
GameCore::Map::Landmass::Container & Instance::EditLandmasses() {
    return m_pkValues->m_kLandmasses;
}

// Linux XP2 RVA 0x2a487e0
const GameCore::Map::Region::Container & Instance::GetRegions() const {
    return m_pkValues->m_kRegions;
}

// Linux XP2 RVA 0x2a487f0
GameCore::Map::Region::Container & Instance::EditRegions() {
    return m_pkValues->m_kRegions;
}

// Linux XP2 RVA 0x2a49790
int Instance::GetLandPlotCount() const {
    return m_iLandPlots.get();
}

// Linux XP2 RVA 0x2a497a0
int Instance::GetOwnedPlotCount() const {
    return m_iOwnedPlots.get();
}

// Linux XP2 RVA 0x2a497b0
int Instance::GetNaturalWonderCount() const {
    return m_iNaturalWonderCount.get();
}

// Linux XP2 RVA 0x2a48960
GameCore::Game::Instance * Instance::GetGame() const {
    return static_cast<GameCore::Game::Instance*>(m_pkParent);
}

// Linux XP2 RVA 0x2a48500
GameCore::Map::Improvement::Builder & Instance::GetImprovementBuilder() {
    return m_pkValues->m_kImprovementBuilder;
}

// Linux XP2 RVA 0x2a48820
const GameCore::Map::Improvement::Builder & Instance::GetImprovementBuilder() const {
    return m_pkValues->m_kImprovementBuilder;
}

// Linux XP2 RVA 0x2a484f0
GameCore::Map::Resource::Builder & Instance::GetResourceBuilder() {
    return m_pkValues->m_kResourceBuilder;
}

// Linux XP2 RVA 0x2a48830
const GameCore::Map::Resource::Builder & Instance::GetResourceBuilder() const {
    return m_pkValues->m_kResourceBuilder;
}

// Linux XP2 RVA 0x2a48510
GameCore::Map::Route::Builder & Instance::GetRouteBuilder() {
    return m_pkValues->m_kRouteBuilder;
}

// Linux XP2 RVA 0x2a48840
const GameCore::Map::Route::Builder & Instance::GetRouteBuilder() const {
    return m_pkValues->m_kRouteBuilder;
}

// Linux XP2 RVA 0x2a480b0
GameCore::Map::Landmass::Builder & Instance::GetLandmassBuilder() {
    return m_pkValues->m_kLandmassBuilder;
}

// Linux XP2 RVA 0x2a48860
const GameCore::Map::Landmass::Builder & Instance::GetLandmassBuilder() const {
    return m_pkValues->m_kLandmassBuilder;
}

// Linux XP2 RVA 0x2a488a0
GameCore::Map::Improvement::Yields & Instance::GetImprovementYields() {
    return m_pkValues->m_kImprovementYields;
}

// Linux XP2 RVA 0x2a488b0
const GameCore::Map::Improvement::Yields & Instance::GetImprovementYields() const {
    return m_pkValues->m_kImprovementYields;
}

// Linux XP2 RVA 0x2a48970
const GameCore::Game::Instance & Instance::GetParent() const {
    return *static_cast<GameCore::Game::Instance*>(m_pkParent);
}

// Linux XP2 RVA 0x2a48950
GameCore::Game::Instance & Instance::EditParent() {
    return *static_cast<GameCore::Game::Instance*>(m_pkParent);
}

} // namespace GameCore::Map

namespace GameCore::Map {

// Linux XP2 RVA 0x2a496f0
GameCore::Map::Plot::Instance * Instance::EditPlot(int iIndex) {
    if (static_cast<uint>(iIndex) >= m_aPlots.get().size()) return nullptr;
    return &m_aPlots.edit()[iIndex];
}

// Linux XP2 RVA 0x2a49730
const GameCore::Map::Plot::Instance * Instance::GetPlot(int iIndex) const {
    if (static_cast<uint>(iIndex) >= m_aPlots.get().size()) return nullptr;
    return &m_aPlots.get()[iIndex];
}

// Linux XP2 RVA 0x2a49760
GameCore::Map::Plot::Instance * Instance::EditPlotUnchecked(int iIndex) {
    return &m_aPlots.edit()[iIndex];
}

// Linux XP2 RVA 0x2a48980
GameCore::Map::Plot::Instance * Instance::EditPlot(int iX, int iY) {
    if (iX == PlotCoord::INVALID_COORD || iY == PlotCoord::INVALID_COORD) return nullptr;
    const int x = CoordRange(iX, GetGridWidth(), IsWrapX());
    const int y = CoordRange(iY, GetGridHeight(), IsWrapY());
    if (!IsPlot(x, y)) return nullptr;
    return &m_aPlots.edit()[GetPlotIndex(x, y)];
}

// Linux XP2 RVA 0x2a48a30
const GameCore::Map::Plot::Instance * Instance::GetPlot(int iX, int iY) const {
    if (iX == PlotCoord::INVALID_COORD || iY == PlotCoord::INVALID_COORD) return nullptr;
    const int x = CoordRange(iX, GetGridWidth(), IsWrapX());
    const int y = CoordRange(iY, GetGridHeight(), IsWrapY());
    if (!IsPlot(x, y)) return nullptr;
    return &m_aPlots.get()[GetPlotIndex(x, y)];
}

// Linux XP2 RVA 0x2a48ba0
const GameCore::Map::Plot::Instance * Instance::GetPlot(const GameCore::PlotCoord & kLocation) const {
    if (kLocation.x == PlotCoord::INVALID_COORD || kLocation.y == PlotCoord::INVALID_COORD) return nullptr;
    const int x = CoordRange(kLocation.x, GetGridWidth(), IsWrapX());
    const int y = CoordRange(kLocation.y, GetGridHeight(), IsWrapY());
    if (!IsPlot(x, y)) return nullptr;
    return &m_aPlots.get()[GetPlotIndex(x, y)];
}

// Linux XP2 RVA 0x2a48c50
GameCore::Map::Plot::Instance * Instance::EditPlotCheckInvalid(int iX, int iY) {
    if (iX == PlotCoord::INVALID_COORD || iY == PlotCoord::INVALID_COORD) return nullptr;
    return &m_aPlots.edit()[GetPlotIndex(iX, iY)];
}

// Linux XP2 RVA 0x2a48ca0
const GameCore::Map::Plot::Instance * Instance::GetPlotCheckInvalid(int iX, int iY) const {
    if (iX == PlotCoord::INVALID_COORD) return nullptr;
    if (iY == PlotCoord::INVALID_COORD) return nullptr;
    return &m_aPlots.get()[GetPlotIndex(iX, iY)];
}

// Linux XP2 RVA 0x2a48cd0
GameCore::Map::Plot::Instance * Instance::EditPlotCheckInvalid(const GameCore::PlotCoord & kLocation) {
    if (kLocation.x == PlotCoord::INVALID_COORD || kLocation.y == PlotCoord::INVALID_COORD) return nullptr;
    return &m_aPlots.edit()[GetPlotIndex(kLocation.x, kLocation.y)];
}

// Linux XP2 RVA 0x2a48d20
const GameCore::Map::Plot::Instance * Instance::GetPlotCheckInvalid(const GameCore::PlotCoord & kLocation) const {
    if (kLocation.x == PlotCoord::INVALID_COORD) return nullptr;
    if (kLocation.y == PlotCoord::INVALID_COORD) return nullptr;
    return &m_aPlots.get()[GetPlotIndex(kLocation.x, kLocation.y)];
}

// Linux XP2 RVA 0x2a48d60
GameCore::Map::Plot::Instance * Instance::EditPlotUnchecked(int iX, int iY) {
    return &m_aPlots.edit()[GetPlotIndex(iX, iY)];
}

// Linux XP2 RVA 0x2a48db0
const GameCore::Map::Plot::Instance * Instance::GetPlotUnchecked(int iX, int iY) const {
    return &m_aPlots.get()[GetPlotIndex(iX, iY)];
}

// Linux XP2 RVA 0x2a48dd0
GameCore::Map::Plot::Instance * Instance::EditPlotUnchecked(const GameCore::PlotCoord & kLocation) {
    return &m_aPlots.edit()[GetPlotIndex(kLocation.x, kLocation.y)];
}

// Linux XP2 RVA 0x2a48e10
const GameCore::Map::Plot::Instance * Instance::GetPlotUnchecked(const GameCore::PlotCoord & kLocation) const {
    return &m_aPlots.get()[GetPlotIndex(kLocation.x, kLocation.y)];
}

// Linux XP2 RVA 0x2a48250
void Instance::ChangeLandPlotCount(int iChange) {
    m_iLandPlots = m_iLandPlots.get() + iChange;
}

// Linux XP2 RVA 0x2a48270
void Instance::ChangeOwnedPlots(int iChange) {
    m_iOwnedPlots = m_iOwnedPlots.get() + iChange;
}

// Linux XP2 RVA 0x2a48290
void Instance::ChangeNaturalWonderCount(int iChange) {
    m_iNaturalWonderCount = m_iNaturalWonderCount.get() + iChange;
}

// Linux XP2 RVA 0x2a48ae0
GameCore::Map::Plot::Instance * Instance::EditPlot(const GameCore::PlotCoord & kLocation) {
    if (kLocation.x == PlotCoord::INVALID_COORD || kLocation.y == PlotCoord::INVALID_COORD) return nullptr;
    const int x = CoordRange(kLocation.x, GetGridWidth(), IsWrapX());
    const int y = CoordRange(kLocation.y, GetGridHeight(), IsWrapY());
    if (!IsPlot(x, y)) return nullptr;
    return &m_aPlots.edit()[GetPlotIndex(x, y)];
}

} // namespace GameCore::Map

namespace GameCore::Map {

// Linux XP2 RVA 0x2a47a70
void Instance::Uninitialize() {
    UninitializeComponents();
    if (m_aPlots.get().size()) {
        GetCityPlots().Uninitialize();
        EditFeaturePlots().Uninitialize();
    }
    m_aPlots.edit().set_capacity(0);
    GetRegionBuilder().Uninitialize();
    EditRegions().Uninitialize();
    GetStartPositioner().Uninitialize();
    EditPlayerVisibility().Destroy();
}

// Linux XP2 RVA 0x2a47b40
void Instance::Initialize() {
    GetPropertyValueManager()->RegisterKey("Feature");
    InitializationParameters params(0, 0, 90, -90, true, false, MapSizeTypes::NO_MAPSIZE);
    params.m_iGridWidth = GetGridWidth();
    params.m_iGridHeight = GetGridHeight();
    params.m_iTopLatitude = GetTopLatitude();
    params.m_iBottomLatitude = GetBottomLatitude();
    params.m_bWrapX = IsWrapX();
    params.m_bWrapY = IsWrapY();
    params.m_eMapSize = GetMapSize();
    Initialize(params);
}

// Linux XP2 RVA 0x2a47f40
void Instance::InitPlots() {
    if (!m_aPlots.get().size()) {
        if (const int count = GetPlotCount()) m_aPlots.edit().resize(count);
    }
    auto& visibility = EditPlayerVisibility();
    const int width = GetGridWidth();
    const int height = GetGridHeight();
    const bool wrapX = IsWrapX();
    visibility.Initialize(width, height, wrapX, IsWrapY());
    if (!m_aPlots.get().size()) return;
    for (int y = 0; y < GetGridHeight(); ++y)
        for (int x = 0; x < GetGridWidth(); ++x)
            EditPlot(x, y)->Initialize(x, y);
    GetCityPlots().Initialize();
    EditFeaturePlots().Initialize();
}

} // namespace GameCore::Map
