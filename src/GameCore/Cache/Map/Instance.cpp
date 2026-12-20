#include "GameCore/Cache/Map/Plot/Instance.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Cache/Map/Instance.hpp"

#include "GameCore/Cache/District/EventStream/Entry.hpp"
#include "GameCore/Cache/City/EventStream/Entry.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Cache/Game/Instance.hpp"
#include "GameCore/Cache/Context/Instance.hpp"
#include "GameCore/Cache/Map/Component/IInstance.hpp"

#include "GameCore/Context/Globals.hpp"

namespace GameCore::Cache::Map {

// Linux XP2 RVA 0x27c3b00
const Instance& GetInstance() {
    const auto* map = GameCore::Context::Globals::GetMap();
    if (!map || !map->cache) throw std::logic_error("no current map cache");
    return *map->cache;
}
namespace {

Plot::Instance* at_location(Plot::Instance* plots, const GameCore::Map::IInstance& grid, int x, int y) {
    if (x == -9999 || y == -9999) return nullptr;
    x = GameCore::Map::IInstance::CoordRange(x, grid.GetGridWidth(), grid.IsWrapX());
    y = GameCore::Map::IInstance::CoordRange(y, grid.GetGridHeight(), grid.IsWrapY());
    return plots && grid.IsPlot(x, y) ? plots + grid.GetPlotIndex(x, y) : nullptr;
}

GameCore::Map::Reflection::Constants1 constants(const GameCore::Map::IInstance& grid) {
    return {grid.GetGridWidth(), grid.GetGridHeight(), int(grid.GetPlotCount()),
            grid.GetTopLatitude(), grid.GetBottomLatitude(), GameCore::MapSizeTypes(grid.GetMapSize()),
            grid.IsWrapX(), grid.IsWrapY()};
}

} // namespace

// Linux XP2 RVA 0x271c900
const GameCore::Cache::Map::Plot::Instance * Instance::GetPlotByIndex(int iIndex) const {
    if (iIndex < 0 || !m_aPlots || iIndex >= int(GetPlotCount())) return nullptr;
    return m_aPlots.get() + iIndex;
}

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

// Linux XP2 RVA 0x2796030
const GameCore::Cache::Map::Plot::Instance * Instance::GetAdjacentPlot(const Simulation::PlotCoord & kLocation, GameCore::DirectionTypes eDirection) const {
    const auto* plot = GameCore::Map::IInstance::GetAdjacentPlot(kLocation, int(eDirection));
    return plot && m_aPlots ? m_aPlots.get() + plot->index : nullptr;
}

// Linux XP2 RVA 0x2799020
const GameCore::Cache::Map::Plot::Instance * Instance::GetPlotFromDelta(Simulation::PlotCoord kLoc, int iDX, int iDY) const {
    const auto* plot = GameCore::Map::IInstance::GetPlotFromDelta(kLoc, iDX, iDY);
    return plot && m_aPlots ? m_aPlots.get() + plot->index : nullptr;
}

// Linux XP2 RVA 0x2799080
const GameCore::Cache::Map::Plot::Instance * Instance::GetPlotFromDeltaWithRangeCheck(Simulation::PlotCoord kLoc, int iDX, int iDY, int iRange) const {
    const auto* plot = GameCore::Map::IInstance::GetPlotFromDeltaWithRangeCheck(kLoc, iDX, iDY, iRange);
    return plot && m_aPlots ? m_aPlots.get() + plot->index : nullptr;
}

// Linux XP2 RVA 0x27990d0
const GameCore::Cache::Map::Plot::Instance * Instance::GetAdjacentPlot(int iX, int iY, GameCore::DirectionTypes eDirection) const {
    const auto* plot = GameCore::Map::IInstance::GetAdjacentPlot(iX, iY, int(eDirection));
    return plot && m_aPlots ? m_aPlots.get() + plot->index : nullptr;
}

// Linux XP2 RVA 0x2799360
const GameCore::Cache::Map::CityPlots & Instance::GetCityPlots() const {
    return m_kCityPlots;
}

// Linux XP2 RVA 0x27c2ee0
bool Instance::IsKindOf(unsigned int uiType) const {
    return uiType == 0x49ec56a8;
}

// Linux XP2 RVA 0x27c2ef0
bool Instance::IsFinalKindOf(unsigned int uiType) const {
    return uiType == 0x49ec56a8;
}

// Linux XP2 RVA 0x27c2f00
Instance::Instance(GameCore::Cache::Game::Instance * pkParent)
    : m_pkParent(pkParent) {}

// Linux XP2 RVA 0x27c3030
// Linux XP2 RVA 0x27c3100
Instance::~Instance() {
    m_aPlots.reset();
}

// Linux XP2 RVA 0x27c3120
void Instance::Initialize(const GameCore::Map::Instance * pkMap, bool bInitailizeChildObjects) {
    game_ = &pkMap->game;
    GameCore::Map::Reflection::Constants1 data;
    Fill(pkMap, &data);
    // The host geometry also owns the dense identities used by delta and adjacency lookups.
    static_cast<GameCore::Map::IInstance&>(*this) = pkMap->grid;
    Fill(pkMap, &m_kCounts, false);
    Fill(pkMap, &m_kResources, false);
    if (m_uiAllocatedGidSize != unsigned(data.m_iGridSize) || !m_aPlots) {
        m_uiAllocatedGidSize = data.m_iGridSize;
        m_aPlots.reset();
        m_aPlots = std::make_unique_for_overwrite<GameCore::Cache::Map::Plot::Instance[]>(m_uiAllocatedGidSize);
        for (unsigned i = 0; i < m_uiAllocatedGidSize; ++i) m_aPlots[i].parent = this;
    }
    if (bInitailizeChildObjects) {
        m_kCityPlots.Initialize();
        for (int i = 0; i < data.m_iGridSize; ++i) {
            const auto plot = pkMap->View(i);
            m_aPlots[i].Initialize(&plot, true);
        }
        m_kUnits.Initialize(GetGridWidth(), GetGridHeight());
        m_kUnits.AddLayer(0);
        const auto& units = pkMap->GetUnits();
        for (int layer = 0; layer < units.GetLayerCount(); ++layer) {
            m_kUnits.AddLayer(units.GetLayerIndexID(layer));
            for (int y = 0; y < GetGridHeight(); ++y)
                for (int x = 0; x < GetGridWidth(); ++x)
                    m_kUnits.Initialize(x, y, units.GetUnitsByIndex(x, y, layer), layer);
        }
        m_kPlayerVisibility.Initialize(GetPlotCount(), GetGridWidth());
        m_kPlayerVisibility.Initialize(pkMap->GetPlayerVisibility(), true);
        RegisterComponents();
    }
}

// Linux XP2 RVA 0x27c3470
void Instance::Fill(const GameCore::Map::Instance * pkMap, GameCore::Map::Reflection::Constants1 * pkData) {
    *pkData = constants(pkMap->grid);
}

// Linux XP2 RVA 0x27c3480
void Instance::Fill(const GameCore::Map::Instance * pkMap, GameCore::Map::Reflection::Counts1 * pkData, bool bOnlyChanged) {
    *pkData = {pkMap->GetLandPlotCount(), pkMap->GetOwnedPlotCount(), pkMap->GetNaturalWonderCount()};
}

// Linux XP2 RVA 0x27c34a0
void Instance::Fill(const GameCore::Map::Instance * pkMap, GameCore::Map::Reflection::Resources1 * pkData, bool bOnlyChanged) {
    const auto& resources = pkMap->GetTerrainBuilder().world;
    pkData->m_aiResourceCount.assign(resources.resource_count.data(), resources.resource_count.data() + resources.resource_count.size());
    pkData->m_aiLandResourceCount.assign(resources.land_resource_count.data(), resources.land_resource_count.data() + resources.land_resource_count.size());
}

// Linux XP2 RVA 0x27c34d0
void Instance::Uninitialize() {
    m_kUnits.Uninitialize();
    m_kCities.Uninitialize();
    m_kCityPlots.Uninitialize();
    m_kPlayerVisibility.Uninitialize();
    m_aPlots.reset();
    m_uiAllocatedGidSize = 0;
}

// Linux XP2 RVA 0x27c3580
void Instance::Update(const GameCore::Map::Instance * pkMap, bool bUpdateChildObjects, bool bSyncCheck) {
    Fill(pkMap, &m_kCounts, false);
    Fill(pkMap, &m_kResources, false);
    if (bUpdateChildObjects) {
        for (unsigned i = 0; i < GetPlotCount(); ++i) {
            const auto plot = pkMap->View(i);
            m_aPlots[i].Update(&plot, true);
        }
        const auto& units = pkMap->GetUnits();
        for (int layer = 0; layer < units.GetLayerCount(); ++layer) {
            m_kUnits.AddLayer(units.GetLayerIndexID(layer));
            for (int y = 0; y < GetGridHeight(); ++y)
                for (int x = 0; x < GetGridWidth(); ++x)
                    m_kUnits.Update(x, y, units.GetUnitsByIndex(x, y, layer), layer, bSyncCheck);
        }
        m_kPlayerVisibility.Update(pkMap->GetPlayerVisibility(), true);
        for (unsigned i = 0; i < components.size(); ++i)
            components[i]->UpdateCache(true, false);
    }
}

// Linux XP2 RVA 0x27c3760
void Instance::Update(const GameCore::Cache::Map::EventStream::PlotEntry & kEventData, const GameCore::Cache::Map::Plot::Instance & kPlot) {
    const auto& next = kEventData.m_kVariants;
    const int previous = kPlot.resource;
    const int current = next.m_eResourceType;
    // Both sides of the replacement use the old terrain.
    auto adjust = [&](int type, int change) {
        if (!change) return;
        m_kResources.m_aiResourceCount[type] += change;
        if (!kPlot.IsWater(Simulation::Map::Get(*game_).build.yields.defs))
            m_kResources.m_aiLandResourceCount[type] += change;
    };
    if (previous == current) {
        if (previous != -1) adjust(previous, next.m_iResourceNum - kPlot.resource_count);
        return;
    }
    if (previous != -1) adjust(previous, -int(kPlot.resource_count));
    if (current != -1) adjust(current, next.m_iResourceNum);
}

// Linux XP2 RVA 0x27c3880
void Instance::Update(const GameCore::Cache::City::EventStream::Entry & kEventEntry) {
    const auto& common = kEventEntry.m_kCommon;
    if (common.m_eCommand != GameCore::Cache::City::EventStream::Command::CREATE) return;
    if (auto* plot = EditPlot(common.m_kValues.m_kConstants.m_kLocation)) {
        auto& attributes = plot->EditCityAttributes();
        attributes.SetPlayer(int(common.m_kValues.m_kVariants.m_eOwner));
        attributes.SetOwningCity(common.m_kValues.m_kConstants.m_id);
    }
}

// Linux XP2 RVA 0x27c38d0
void Instance::Update(const GameCore::Cache::District::EventStream::Entry & kEventEntry) {
    using Command = GameCore::Cache::District::EventStream::Command;
    if (kEventEntry.m_eCommand != Command::CREATE && kEventEntry.m_eCommand != Command::UPDATE) return;
    if (auto* plot = EditPlot(kEventEntry.m_kConstants.m_kLocation)) {
        auto& attributes = plot->EditCityAttributes();
        attributes.SetPlayer(int(kEventEntry.m_kVariants.m_eOwner));
        attributes.SetDistrict(kEventEntry.m_kConstants.m_id);
    }
}

// Linux XP2 RVA 0x27c3930
void Instance::Get(GameCore::Map::Reflection::Constants1 * pkData) const {
    *pkData = constants(*this);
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

// Linux XP2 RVA 0x27c3980
void Instance::InitPlots() {
    if (!m_aPlots && GetPlotCount()) {
        m_aPlots = std::make_unique_for_overwrite<GameCore::Cache::Map::Plot::Instance[]>(GetPlotCount());
        for (unsigned i = 0; i < GetPlotCount(); ++i) m_aPlots[i].parent = this;
    }
}

// Linux XP2 RVA 0x27c3ab0
int Instance::GetResourceCount(GameCore::ResourceTypes eIndex) const {
    return m_kResources.m_aiResourceCount[unsigned(eIndex)];
}

// Linux XP2 RVA 0x27c3ac0
int Instance::GetLandResourceCount(GameCore::ResourceTypes eIndex) const {
    return m_kResources.m_aiLandResourceCount[unsigned(eIndex)];
}

// Linux XP2 RVA 0x27c3ae0
int Instance::GetFeatureCount(GameCore::FeatureTypes eFeature) const {
    return Simulation::Map::Get(*game_).GetFeatureCount(unsigned(eFeature));
}

// Linux XP2 RVA 0x27c3b20
const GameCore::Map::Area::Container & Instance::GetAreas() const {
    return Simulation::Map::Get(*game_).GetAreas();
}

// Linux XP2 RVA 0x27c3b40
GameCore::Map::Area::Container & Instance::EditAreas() {
    return Simulation::Map::EditInstance(*game_).EditAreas();
}

// Linux XP2 RVA 0x27c3b60
const eastl::vector<GameCore::Map::Continent::Instance, eastl::allocator> & Instance::GetContinents() const {
    return Simulation::Map::Get(*game_).GetContinents();
}

// Linux XP2 RVA 0x27c3b80
eastl::vector<GameCore::Map::Continent::Instance, eastl::allocator> & Instance::EditContinents() {
    return Simulation::Map::EditInstance(*game_).EditContinents();
}

// Linux XP2 RVA 0x27c3ba0
const GameCore::Map::Landmass::Container & Instance::GetLandmasses() const {
    return Simulation::Map::Get(*game_).GetLandmasses();
}

// Linux XP2 RVA 0x27c3bc0
GameCore::Map::Landmass::Container & Instance::EditLandmasses() {
    return Simulation::Map::EditInstance(*game_).EditLandmasses();
}

// Linux XP2 RVA 0x27c3be0
const GameCore::Map::Region::Container & Instance::GetRegions() const {
    return Simulation::Map::Get(*game_).GetRegions();
}

// Linux XP2 RVA 0x27c3c00
GameCore::Map::Region::Container & Instance::EditRegions() {
    return Simulation::Map::EditInstance(*game_).EditRegions();
}

// Linux XP2 RVA 0x27c3c20
const GameCore::Cache::Game::Instance & Instance::GetParent() const {
    return *m_pkParent;
}

// Linux XP2 RVA 0x27c3c30
GameCore::Cache::Game::Instance & Instance::EditParent() {
    return *m_pkParent;
}

// Linux XP2 RVA 0x27c3c40
void Instance::RegisterComponents() {
    if (m_pkParent) EditParent().EditParent().RegisterComponents(0x9946ba81);
}

// Linux XP2 RVA 0x27c3c70
GameCore::Cache::Map::Plot::Instance * Instance::EditPlot(int iX, int iY) {
    return at_location(m_aPlots.get(), *this, iX, iY);
}

// Linux XP2 RVA 0x27c3d20
const GameCore::Cache::Map::Plot::Instance * Instance::GetPlot(int iX, int iY) const {
    return at_location(m_aPlots.get(), *this, iX, iY);
}

// Linux XP2 RVA 0x27c3dd0
GameCore::Cache::Map::Plot::Instance * Instance::EditPlot(const Simulation::PlotCoord & kLocation) {
    return at_location(m_aPlots.get(), *this, kLocation.x, kLocation.y);
}

// Linux XP2 RVA 0x27c3e80
const GameCore::Cache::Map::Plot::Instance * Instance::GetPlot(const Simulation::PlotCoord & kLocation) const {
    return at_location(m_aPlots.get(), *this, kLocation.x, kLocation.y);
}

// Linux XP2 RVA 0x27c3f30
GameCore::Cache::Map::Plot::Instance * Instance::EditPlotCheckInvalid(int iX, int iY) {
    if (iX == -9999 || iY == -9999) return nullptr;
    return m_aPlots.get() + GetPlotIndex(iX, iY);
}

// Linux XP2 RVA 0x27c3f60
const GameCore::Cache::Map::Plot::Instance * Instance::GetPlotCheckInvalid(int iX, int iY) const {
    if (iX == -9999 || iY == -9999) return nullptr;
    return m_aPlots.get() + GetPlotIndex(iX, iY);
}

// Linux XP2 RVA 0x27c3f90
GameCore::Cache::Map::Plot::Instance * Instance::EditPlotCheckInvalid(const Simulation::PlotCoord & kLocation) {
    if (kLocation.x == -9999 || kLocation.y == -9999) return nullptr;
    return m_aPlots.get() + GetPlotIndex(kLocation.x, kLocation.y);
}

// Linux XP2 RVA 0x27c3fd0
const GameCore::Cache::Map::Plot::Instance * Instance::GetPlotCheckInvalid(const Simulation::PlotCoord & kLocation) const {
    if (kLocation.x == -9999 || kLocation.y == -9999) return nullptr;
    return m_aPlots.get() + GetPlotIndex(kLocation.x, kLocation.y);
}

// Linux XP2 RVA 0x27c4010
GameCore::Cache::Map::Plot::Instance * Instance::EditPlotUnchecked(int iX, int iY) {
    return m_aPlots.get() + GetPlotIndex(iX, iY);
}

// Linux XP2 RVA 0x27c4030
const GameCore::Cache::Map::Plot::Instance * Instance::GetPlotUnchecked(int iX, int iY) const {
    return m_aPlots.get() + GetPlotIndex(iX, iY);
}

// Linux XP2 RVA 0x27c4050
GameCore::Cache::Map::Plot::Instance * Instance::EditPlotUnchecked(const Simulation::PlotCoord & kLocation) {
    return m_aPlots.get() + GetPlotIndex(kLocation.x, kLocation.y);
}

// Linux XP2 RVA 0x27c4080
const GameCore::Cache::Map::Plot::Instance * Instance::GetPlotUnchecked(const Simulation::PlotCoord & kLocation) const {
    return m_aPlots.get() + GetPlotIndex(kLocation.x, kLocation.y);
}

// Linux XP2 RVA 0x27c41f0
GameCore::Cache::Map::Plot::Instance * Instance::EditPlot(int iIndex) {
    if (iIndex < 0 || !m_aPlots || iIndex >= int(GetPlotCount())) return nullptr;
    return m_aPlots.get() + iIndex;
}

// Linux XP2 RVA 0x27c4240
const GameCore::Cache::Map::Plot::Instance * Instance::GetPlot(int iIndex) const {
    if (iIndex < 0 || !m_aPlots || iIndex >= int(GetPlotCount())) return nullptr;
    return m_aPlots.get() + iIndex;
}

// Linux XP2 RVA 0x27c4290
GameCore::Cache::Map::Plot::Instance * Instance::EditPlotUnchecked(int iIndex) {
    return m_aPlots ? m_aPlots.get() + iIndex : nullptr;
}

// Linux XP2 RVA 0x27c42b0
const GameCore::Cache::Map::Plot::Instance * Instance::GetPlotUnchecked(int iIndex) const {
    return m_aPlots ? m_aPlots.get() + iIndex : nullptr;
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

CityPlots& Instance::EditCityPlots() { return m_kCityPlots; }

} // namespace GameCore::Cache::Map
