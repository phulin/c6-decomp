#include "FAutoVariableAccess.inl"
#include "Platform/Memory.hpp"
#include "GameCore/Cache/Map/Instance.hpp"
#include "GameCore/Map/Functions.hpp"
#include "GameCore/Map/Instance.hpp"

namespace GameCore::Cache::Map {

// Linux XP2 RVA 0x27226f0
const GameCore::Cache::Map::Player::Visibility::Instance & Instance::GetPlayerVisibility(GameCore::PlayerTypes ePlayer) const {
    return m_kPlayerVisibility.GetVisibility(ePlayer);
}

// Linux XP2 RVA 0x2722760
GameCore::Cache::Map::Player::Visibility::Instance & Instance::EditPlayerVisibility(GameCore::PlayerTypes ePlayer) {
    return m_kPlayerVisibility.EditVisibility(ePlayer);
}

// Linux XP2 RVA 0x27c3b20
const GameCore::Map::Area::Container & Instance::GetAreas() const {
    return GameCore::Map::GetInstance().GetAreas();
}

// Linux XP2 RVA 0x27c3b40
GameCore::Map::Area::Container & Instance::EditAreas() {
    return GameCore::Map::EditInstance().EditAreas();
}

// Linux XP2 RVA 0x27c3ba0
const GameCore::Map::Landmass::Container & Instance::GetLandmasses() const {
    return GameCore::Map::GetInstance().GetLandmasses();
}

// Linux XP2 RVA 0x27c3bc0
GameCore::Map::Landmass::Container & Instance::EditLandmasses() {
    return GameCore::Map::EditInstance().EditLandmasses();
}

} // namespace GameCore::Cache::Map

#include "GameCore/Map/UnitContainer.hpp"
#include "GameCore/Map/Reflection/Resources1.hpp"
#include "GameCore/Map/Reflection/Counts1.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Cache/Context/Functions.hpp"
#include "GameCore/Cache/Map/Functions.hpp"
#include "GameCore/Cache/City/EventStream/Entry.hpp"
#include "GameCore/Cache/Context/Instance.hpp"
#include "GameCore/Cache/District/EventStream/Entry.hpp"
#include "GameCore/Cache/Game/Instance.hpp"
#include "GameCore/Cache/Map/Component/IInstance.hpp"
#include "GameCore/Cache/Map/EventStream/PlotEntry.hpp"
#include "GameCore/Cache/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Cache/Map/Player/Visibility/Manager.inl"
#include "GameCore/Cache/Map/Plot/Instance.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Map/Area/Container.hpp"
#include "GameCore/Map/Landmass/Container.hpp"
#include "GameCore/Map/Reflection/Constants1.hpp"
#include "GameCore/Map/Region/Container.hpp"
#include "GameCore/PlotCoord.hpp"

namespace GameCore::Cache::Map {

// Linux XP2 RVA 0x2722700
const GameCore::Cache::Map::Player::Visibility::Manager & Instance::GetPlayerVisibility() const {
    return m_kPlayerVisibility;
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
    EditParent().EditParent().RegisterComponents(0x9946ba81);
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

namespace GameCore::Cache::Map {

// Linux XP2 RVA 0x27c4240
const GameCore::Cache::Map::Plot::Instance * Instance::GetPlot(int iIndex) const {
    if (iIndex < 0 || !m_aPlots || iIndex >= int(GetPlotCount())) return nullptr;
    return m_aPlots + iIndex;
}

// Linux XP2 RVA 0x27c42b0
const GameCore::Cache::Map::Plot::Instance * Instance::GetPlotUnchecked(int iIndex) const {
    return m_aPlots ? m_aPlots + iIndex : nullptr;
}

// Linux XP2 RVA 0x27c3d20
const GameCore::Cache::Map::Plot::Instance * Instance::GetPlot(int iX, int iY) const {
    if (iX == PlotCoord::INVALID_COORD || iY == PlotCoord::INVALID_COORD) return nullptr;
    const int x = CoordRange(iX, GetGridWidth(), IsWrapX());
    const int y = CoordRange(iY, GetGridHeight(), IsWrapY());
    return IsPlot(x, y) ? m_aPlots + GetPlotIndex(x, y) : nullptr;
}

// Linux XP2 RVA 0x27c3e80
const GameCore::Cache::Map::Plot::Instance * Instance::GetPlot(const GameCore::PlotCoord & kLocation) const {
    if (kLocation.x == PlotCoord::INVALID_COORD || kLocation.y == PlotCoord::INVALID_COORD) return nullptr;
    const int x = CoordRange(kLocation.x, GetGridWidth(), IsWrapX());
    const int y = CoordRange(kLocation.y, GetGridHeight(), IsWrapY());
    return IsPlot(x, y) ? m_aPlots + GetPlotIndex(x, y) : nullptr;
}

// Linux XP2 RVA 0x27c3f60
const GameCore::Cache::Map::Plot::Instance * Instance::GetPlotCheckInvalid(int iX, int iY) const {
    if (iX == PlotCoord::INVALID_COORD || iY == PlotCoord::INVALID_COORD) return nullptr;
    return m_aPlots + GetPlotIndex(iX, iY);
}

// Linux XP2 RVA 0x27c3fd0
const GameCore::Cache::Map::Plot::Instance * Instance::GetPlotCheckInvalid(const GameCore::PlotCoord & kLocation) const {
    if (kLocation.x == PlotCoord::INVALID_COORD || kLocation.y == PlotCoord::INVALID_COORD) return nullptr;
    return m_aPlots + GetPlotIndex(kLocation.x, kLocation.y);
}

// Linux XP2 RVA 0x27c4030
const GameCore::Cache::Map::Plot::Instance * Instance::GetPlotUnchecked(int iX, int iY) const {
    return m_aPlots + GetPlotIndex(iX, iY);
}

// Linux XP2 RVA 0x27c4080
const GameCore::Cache::Map::Plot::Instance * Instance::GetPlotUnchecked(const GameCore::PlotCoord & kLocation) const {
    return m_aPlots + GetPlotIndex(kLocation.x, kLocation.y);
}

// Linux XP2 RVA 0x27c3ae0
int Instance::GetFeatureCount(GameCore::FeatureTypes eFeature) const {
    return GameCore::Map::GetInstance().GetFeatureCount(eFeature);
}

// Linux XP2 RVA 0x27c3b60
const GameCore::Map::Continent::ContVector & Instance::GetContinents() const {
    return GameCore::Map::GetInstance().GetContinents();
}

// Linux XP2 RVA 0x27c3b80
GameCore::Map::Continent::ContVector & Instance::EditContinents() {
    return GameCore::Map::EditInstance().EditContinents();
}

// Linux XP2 RVA 0x27c3be0
const GameCore::Map::Region::Container & Instance::GetRegions() const {
    return GameCore::Map::GetInstance().GetRegions();
}

// Linux XP2 RVA 0x27c3c00
GameCore::Map::Region::Container & Instance::EditRegions() {
    return GameCore::Map::EditInstance().EditRegions();
}

// Linux XP2 RVA 0x27c41f0
GameCore::Cache::Map::Plot::Instance * Instance::EditPlot(int iIndex) {
    if (iIndex < 0 || !m_aPlots || iIndex >= int(GetPlotCount())) return nullptr;
    return m_aPlots + iIndex;
}

// Linux XP2 RVA 0x27c4290
GameCore::Cache::Map::Plot::Instance * Instance::EditPlotUnchecked(int iIndex) {
    return m_aPlots ? m_aPlots + iIndex : nullptr;
}

// Linux XP2 RVA 0x27c3c70
GameCore::Cache::Map::Plot::Instance * Instance::EditPlot(int iX, int iY) {
    if (iX == PlotCoord::INVALID_COORD || iY == PlotCoord::INVALID_COORD) return nullptr;
    const int x = CoordRange(iX, GetGridWidth(), IsWrapX());
    const int y = CoordRange(iY, GetGridHeight(), IsWrapY());
    return IsPlot(x, y) ? m_aPlots + GetPlotIndex(x, y) : nullptr;
}

// Linux XP2 RVA 0x27c3dd0
GameCore::Cache::Map::Plot::Instance * Instance::EditPlot(const GameCore::PlotCoord & kLocation) {
    if (kLocation.x == PlotCoord::INVALID_COORD || kLocation.y == PlotCoord::INVALID_COORD) return nullptr;
    const int x = CoordRange(kLocation.x, GetGridWidth(), IsWrapX());
    const int y = CoordRange(kLocation.y, GetGridHeight(), IsWrapY());
    return IsPlot(x, y) ? m_aPlots + GetPlotIndex(x, y) : nullptr;
}

// Linux XP2 RVA 0x27c3f30
GameCore::Cache::Map::Plot::Instance * Instance::EditPlotCheckInvalid(int iX, int iY) {
    if (iX == PlotCoord::INVALID_COORD || iY == PlotCoord::INVALID_COORD) return nullptr;
    return m_aPlots + GetPlotIndex(iX, iY);
}

// Linux XP2 RVA 0x27c3f90
GameCore::Cache::Map::Plot::Instance * Instance::EditPlotCheckInvalid(const GameCore::PlotCoord & kLocation) {
    if (kLocation.x == PlotCoord::INVALID_COORD || kLocation.y == PlotCoord::INVALID_COORD) return nullptr;
    return m_aPlots + GetPlotIndex(kLocation.x, kLocation.y);
}

// Linux XP2 RVA 0x27c4010
GameCore::Cache::Map::Plot::Instance * Instance::EditPlotUnchecked(int iX, int iY) {
    return m_aPlots + GetPlotIndex(iX, iY);
}

// Linux XP2 RVA 0x27c4050
GameCore::Cache::Map::Plot::Instance * Instance::EditPlotUnchecked(const GameCore::PlotCoord & kLocation) {
    return m_aPlots + GetPlotIndex(kLocation.x, kLocation.y);
}

// Linux XP2 RVA 0x27c3c20
const GameCore::Cache::Game::Instance & Instance::GetParent() const {
    return *static_cast<GameCore::Cache::Game::Instance*>(m_pkParent);
}

// Linux XP2 RVA 0x27c3c30
GameCore::Cache::Game::Instance & Instance::EditParent() {
    return *static_cast<GameCore::Cache::Game::Instance*>(m_pkParent);
}

// Linux XP2 RVA 0x271c900
const GameCore::Cache::Map::Plot::Instance * Instance::GetPlotByIndex(int iIndex) const {
    if (iIndex < 0 || !m_aPlots || iIndex >= int(GetPlotCount())) return nullptr;
    return m_aPlots + iIndex;
}

// Linux XP2 RVA 0x2799020
const GameCore::Cache::Map::Plot::Instance * Instance::GetPlotFromDelta(GameCore::PlotCoord kLoc, int iDX, int iDY) const {
    return static_cast<const Plot::Instance*>(GameCore::Map::IInstance::GetPlotFromDelta(kLoc, iDX, iDY));
}

// Linux XP2 RVA 0x2799080
const GameCore::Cache::Map::Plot::Instance * Instance::GetPlotFromDeltaWithRangeCheck(GameCore::PlotCoord kLoc, int iDX, int iDY, int iRange) const {
    return static_cast<const Plot::Instance*>(GameCore::Map::IInstance::GetPlotFromDeltaWithRangeCheck(kLoc, iDX, iDY, iRange));
}

// Linux XP2 RVA 0x27990d0
const GameCore::Cache::Map::Plot::Instance * Instance::GetAdjacentPlot(int iX, int iY, GameCore::DirectionTypes eDirection) const {
    return static_cast<const Plot::Instance*>(GameCore::Map::IInstance::GetAdjacentPlot(iX, iY, eDirection));
}

// Linux XP2 RVA 0x2796030
const GameCore::Cache::Map::Plot::Instance * Instance::GetAdjacentPlot(const GameCore::PlotCoord & kLocation, GameCore::DirectionTypes eDirection) const {
    return static_cast<const Plot::Instance*>(GameCore::Map::IInstance::GetAdjacentPlot(kLocation, eDirection));
}

} // namespace GameCore::Cache::Map

namespace GameCore::Cache::Map {

// Linux XP2 RVA 0x27c3b00
const Instance& GetInstance() {
    return Context::GetMap();
}

// Linux XP2 RVA 0x27c3930
void Instance::Get(GameCore::Map::Reflection::Constants1 * pkData) const {
    *pkData = m_kConstants;
}

// Linux XP2 RVA 0x27c3880
void Instance::Update(const GameCore::Cache::City::EventStream::Entry & kEventEntry) {
    if (kEventEntry.m_kCommon.m_eCommand != City::EventStream::Command::CREATE) return;
    const auto& values = kEventEntry.m_kCommon.m_kValues;
    if (auto* plot = EditPlot(values.m_kConstants.m_kLocation)) {
        auto& attributes = plot->EditCityAttributes();
        attributes.SetPlayer(values.m_kVariants.m_eOwner);
        attributes.SetOwningCity(values.m_kConstants.m_id);
    }
}

// Linux XP2 RVA 0x27c38d0
void Instance::Update(const GameCore::Cache::District::EventStream::Entry & kEventEntry) {
    using Command = District::EventStream::Command;
    if (kEventEntry.m_eCommand != Command::CREATE && kEventEntry.m_eCommand != Command::UPDATE) return;
    if (auto* plot = EditPlot(kEventEntry.m_kConstants.m_kLocation)) {
        auto& attributes = plot->EditCityAttributes();
        attributes.SetPlayer(kEventEntry.m_kVariants.m_eOwner);
        attributes.SetDistrict(kEventEntry.m_kConstants.m_id);
    }
}

} // namespace GameCore::Cache::Map

namespace GameCore::Cache::Map {

// Linux XP2 RVA 0x27c2f00
Instance::Instance(GameCore::Cache::Game::Instance* pkParent)
    : GameCore::Map::IInstance(pkParent), m_kUnits(), m_kCities(this),
      m_uiAllocatedGidSize(0), m_aPlots(nullptr), m_kCityPlots(this) {}

// Linux XP2 RVA 0x27c3030
// Linux XP2 RVA 0x27c3100
Instance::~Instance() {
    delete[] m_aPlots;
    m_aPlots = nullptr;
}

// Linux XP2 RVA 0x27c34d0
void Instance::Uninitialize() {
    m_kUnits.Uninitialize();
    m_kCities.Uninitialize();
    m_kCityPlots.Uninitialize();
    m_kPlayerVisibility.Uninitialize();
    delete[] m_aPlots;
    m_aPlots = nullptr;
    m_uiAllocatedGidSize = 0;
}

// Linux XP2 RVA 0x27c3470
void Instance::Fill(const GameCore::Map::Instance * pkMap, GameCore::Map::Reflection::Constants1 * pkData) {
    *pkData = pkMap->m_kConstants;
}

// Linux XP2 RVA 0x27c3480
void Instance::Fill(const GameCore::Map::Instance * pkMap, GameCore::Map::Reflection::Counts1 * pkData, bool) {
    pkData->m_iLandPlots = pkMap->m_iLandPlots.get();
    pkData->m_iOwnedPlots = pkMap->m_iOwnedPlots.get();
    pkData->m_iNaturalWonderCount = pkMap->m_iNaturalWonderCount.get();
}

// Linux XP2 RVA 0x27c34a0
void Instance::Fill(const GameCore::Map::Instance * pkMap, GameCore::Map::Reflection::Resources1 * pkData, bool) {
    pkData->m_aiResourceCount = pkMap->m_aiResourceCount.get();
    pkData->m_aiLandResourceCount = pkMap->m_aiLandResourceCount.get();
}

} // namespace GameCore::Cache::Map

namespace GameCore::Cache::Map {

// Linux XP2 RVA 0x27c3120
void Instance::Initialize(const GameCore::Map::Instance* map, bool initializeChildren) {
    Fill(map, &m_kConstants);
    Fill(map, &m_kCounts, false);
    Fill(map, &m_kResources, false);
    if (m_uiAllocatedGidSize != uint(m_kConstants.m_iGridSize) || !m_aPlots) {
        m_uiAllocatedGidSize = m_kConstants.m_iGridSize;
        delete[] m_aPlots;
        constexpr const char* source =
            "../../Public/Mac/../../../Civ6/Src/GameCore/Core/Cache/Cache_Map_Instance.cpp";
        m_aPlots = new (Platform::GetMemBlockType(), source, 71, 19, 0) Plot::Instance[m_kConstants.m_iGridSize];
    }
    if (!initializeChildren) return;

    m_kCityPlots.Initialize();
    for (int i = 0; i < m_kConstants.m_iGridSize; ++i)
        m_aPlots[i].Initialize(map->GetPlot(i), true);

    m_kUnits.GameCore::Map::UnitContainer::Initialize(m_kConstants.m_iGridWidth, m_kConstants.m_iGridHeight);
    m_kUnits.AddLayer(0);
    const auto& units = map->GetUnits();
    for (int layer = 0; layer < units.GetLayerCount(); ++layer) {
        m_kUnits.AddLayer(units.GetLayerIndexID(layer));
        for (int y = 0; y < m_kConstants.m_iGridHeight; ++y)
            for (int x = 0; x < m_kConstants.m_iGridWidth; ++x)
                m_kUnits.Initialize(x, y, units.GetUnitsByIndex(x, y, layer), layer);
    }
    m_kPlayerVisibility.Initialize(m_kConstants.m_iGridHeight * m_kConstants.m_iGridWidth,
                                   m_kConstants.m_iGridWidth);
    m_kPlayerVisibility.Initialize(GameCore::Context::Globals::GetPlayerVisibility(), initializeChildren);
    InitializeComponents();
}

// Linux XP2 RVA 0x27c3580
void Instance::Update(const GameCore::Map::Instance * pkMap, bool bUpdateChildObjects, bool bSyncCheck) {
    Fill(pkMap, &m_kCounts, false);
    Fill(pkMap, &m_kResources, false);
    if (bUpdateChildObjects) {
        for (int i = 0; i < m_kConstants.m_iGridSize; ++i)
            m_aPlots[i].Update(pkMap->GetPlot(i), true);

        const auto& units = pkMap->GetUnits();
        for (int layer = 0; layer < units.GetLayerCount(); ++layer) {
            m_kUnits.AddLayer(units.GetLayerIndexID(layer));
            for (int y = 0; y < m_kConstants.m_iGridHeight; ++y)
                for (int x = 0; x < m_kConstants.m_iGridWidth; ++x)
                    m_kUnits.Update(x, y, units.GetUnitsByIndex(x, y, layer), layer, bSyncCheck);
        }

        m_kPlayerVisibility.Update(GameCore::Context::Globals::GetPlayerVisibility(), bUpdateChildObjects);
        for (uint i = 0; i < GetComponentCount(); ++i)
            static_cast<GameCore::Cache::Map::Component::IInstance *>(EditComponentByIndex(i))->UpdateCache(true, false);
    }
}

// Linux XP2 RVA 0x27c3980
void Instance::InitPlots() {
    if (!m_aPlots) {
        const int count = GetPlotCount();
        if (!count) return;
        constexpr const char* source =
            "../../Public/Mac/../../../Civ6/Src/GameCore/Core/Cache/Cache_Map_Instance.cpp";
        m_aPlots = new (Platform::GetMemBlockType(), source, 280, 51, 0)
            Plot::Instance[count];
    }
}

// Linux XP2 RVA 0x27c3760
void Instance::Update(const EventStream::PlotEntry& event, const Plot::Instance& plot) {
    const int previous = int(plot.GetResourceType());
    const int current = event.m_kVariants.m_eResourceType;
    if (previous == current) {
        if (previous == -1) return;
        const int delta = event.m_kVariants.m_iResourceNum - plot.GetResourceCount();
        if (!delta) return;
        m_kResources.m_aiResourceCount[previous] += delta;
        if (!plot.IsWater()) m_kResources.m_aiLandResourceCount[current] += delta;
        return;
    }
    if (previous != -1) {
        m_kResources.m_aiResourceCount[previous] -= plot.GetResourceCount();
        if (!plot.IsWater()) m_kResources.m_aiLandResourceCount[previous] -= plot.GetResourceCount();
    }
    if (current != -1) {
        m_kResources.m_aiResourceCount[current] += event.m_kVariants.m_iResourceNum;
        if (!plot.IsWater()) m_kResources.m_aiLandResourceCount[current] += event.m_kVariants.m_iResourceNum;
    }
}

} // namespace GameCore::Cache::Map
