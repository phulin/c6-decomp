#include "GameCore/Map/InitializationParameters.inl"
#include "GameCore/Map/Landmass/Instance.hpp"
#include "RecycledIDContainer.inl"
#include "Data/TypedVariantManager.hpp"
#include "AutoVariable/Functions.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Functions.hpp"
#include "FAutoVariableAccess.inl"
#include "FAutoVariableConstructor.inl"
#include "FAutoVariableDestructor.inl"
#include "GameCore/Map/Instance.hpp"
#include "FAutoArchiveClassContainer.inl"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Context/Instance.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/FeatureTypes.hpp"
#include "GameCore/Formation/Movement.hpp"
#include "GameCore/Game/Functions.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Cache/Map/Instance.hpp"
#include "GameCore/Cache/Map/Plot/Instance.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/TerrainClass.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Instance.inl"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Map/Area/Builder.hpp"
#include "GameCore/Map/Area/Container.hpp"
#include "GameCore/Map/CityContainer.hpp"
#include "GameCore/Map/CityPlots.hpp"
#include "GameCore/Map/Continent/Instance.hpp"
#include "GameCore/Map/Feature/Instance.hpp"
#include "GameCore/Map/FeatureLayout.hpp"
#include "GameCore/Map/FeaturePlots.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/InitializationParameters.hpp"
#include "GameCore/Map/InstanceValues.hpp"
#include "GameCore/Map/Landmass/Builder.hpp"
#include "GameCore/Map/Landmass/Container.hpp"
#include "GameCore/Map/IInstance.inl"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.inl"
#include "GameCore/Map/Player/Visibility/Manager.hpp"
#include "GameCore/Map/Region/Builder.hpp"
#include "GameCore/Map/Region/Container.hpp"
#include "GameCore/Map/Resource/Builder.hpp"
#include "GameCore/Map/Route/Manager.hpp"
#include "GameCore/Map/Route/Builder.hpp"
#include "GameCore/Map/StartPositioner.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/Map/UnitContainer.inl"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Pathfinder/Instance.hpp"
#include "GameCore/Player/ComponentID.inl"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Trade/Movement.hpp"
#include "GameCore/Types/Functions.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameEffects/PlotYieldData.hpp"
#include "Platform/Memory.hpp"
#include "Serialization/FieldStreams.inl"
#include "Serialization/IStream.hpp"
#include "Serialization/IStream.inl"
#include "Serialization/OStream.hpp"
#include "Serialization/OStream.inl"
#include "GameCore/Definition/AiScoutUse.hpp"
#include "GameCore/Definition/Resolution.hpp"
#include "GameCore/Definition/UnitOperation.hpp"
#include "GameCore/Definition/Discussion.hpp"
#include "au/GameCore/Map/Instance.cpp.h"

// Linux XP2 RVA 0x2a47f30
void GameCore::Map::Instance::Setup() {
}

namespace GameCore::Map {
const int CurrentVersion = 4;
}

namespace GameCore::Map {

// Linux XP2 RVA 0x2a47590
Instance::Instance(GameCore::Game::Instance * pkParent)
    : IInstance(pkParent),
      m_syncArchive(*this, AutoVariableString("Map"), AutoVariable::GetSyncManager()),
      m_iLandPlots(AutoVariableString("m_iLandPlots"), m_syncArchive, 0, false),
      m_iOwnedPlots(AutoVariableString("m_iOwnedPlots"), m_syncArchive, 0, false),
      m_iNaturalWonderCount(AutoVariableString("m_iNaturalWonderCount"), m_syncArchive, 0, false),
      m_aiResourceCount(AutoVariableString("m_aiResourceCount"), m_syncArchive),
      m_aiLandResourceCount(AutoVariableString("m_aiLandResourceCount"), m_syncArchive),
      m_aPlots(AutoVariableString("m_aPlots"), m_syncArchive),
      m_kUnits(AutoVariableString("m_kUnits"), m_syncArchive), m_pkValues(nullptr) {
    {
        GameCore::Player::ComponentID componentID(GameCore::PlayerTypes(-1), 0,
            GameCore::Player::ComponentID::MAP_INSTANCE);
        m_syncArchive.SetID(componentID.GetBits());
    }
    m_pkValues = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Core/Common/Map_Instance.cpp",
        225, 51, 0) InstanceValues(this);
}

// Linux XP2 RVA 0x2a47950
Instance::~Instance() {
    Uninitialize();
    delete m_pkValues;
}

// Linux XP2 RVA 0x2a46df0
bool Instance::Write(Serialization::OStream & saveTo) const {
    saveTo << CurrentVersion;
    saveTo << GetGridWidth();
    saveTo << GetGridHeight();
    saveTo << GetTopLatitude();
    saveTo << GetBottomLatitude();
    saveTo << IsWrapX();
    saveTo << IsWrapY();
    saveTo << GetMapSize();
    saveTo << m_iLandPlots;
    saveTo << m_iOwnedPlots;
    saveTo << m_iNaturalWonderCount;
    Serialization::WriteIndexHashArray(saveTo, &m_aiResourceCount.get().front(),
        Definitions::GetResourceDefinitions());
    Serialization::WriteIndexHashArray(saveTo, &m_aiLandResourceCount.get().front(),
        Definitions::GetResourceDefinitions());
    saveTo << GetPlayerVisibility();
    saveTo << GetAreas();
    saveTo << GetLandmasses();
    saveTo << GetRegions();
    saveTo << GetContinents();
    saveTo << GetFeaturePlots();
    saveTo << m_aPlots.get();
    saveTo << GetUnits();
    return WriteComponents(saveTo);
}

// Linux XP2 RVA 0x2a47010
bool Instance::Read(Serialization::IStream & loadFrom) {
    int version;
    loadFrom >> version;
    InitializationParameters params(0, 0, 90, -90, true, false, MapSizeTypes::NO_MAPSIZE);
    loadFrom >> params.m_iGridWidth;
    loadFrom >> params.m_iGridHeight;
    loadFrom >> params.m_iTopLatitude;
    loadFrom >> params.m_iBottomLatitude;
    loadFrom >> params.m_bWrapX;
    loadFrom >> params.m_bWrapY;
    Initialize(params);
    if (version == 1) {
        int ignored = 0;
        loadFrom >> ignored;
        loadFrom >> ignored;
    }
    loadFrom >> m_kConstants.m_eMapSizeType;
    loadFrom >> m_iLandPlots;
    loadFrom >> m_iOwnedPlots;
    loadFrom >> m_iNaturalWonderCount;
    Serialization::ReadIndexHashArray(loadFrom, &m_aiResourceCount.edit().front(),
        Definitions::GetResourceDefinitions());
    Serialization::ReadIndexHashArray(loadFrom, &m_aiLandResourceCount.edit().front(),
        Definitions::GetResourceDefinitions());
    loadFrom >> EditPlayerVisibility();
    loadFrom >> EditAreas();
    loadFrom >> EditLandmasses();
    loadFrom >> EditRegions();
    loadFrom >> EditContinents();
    if (version >= 3) loadFrom >> EditFeaturePlots();
    loadFrom >> m_aPlots.edit();
    loadFrom >> EditUnits();
    if (version >= 4) return ReadComponents(loadFrom);
    return true;
}

// Linux XP2 RVA 0x2a47c00
void Instance::Initialize(const InitializationParameters & kParams) {
    InitializeUtilities();
    Reset(kParams);
    InitPlots();
    const uint width = GetGridWidth();
    const uint height = GetGridHeight();
    EditUnits().Initialize(width, height);
    EditUnits().AddLayer(0);
    InitializeComponents();
    GameCore::Game::GetInstance().GetSignals().OnMapInitialized.Dispatch(this);
}

// Linux XP2 RVA 0x2a47ca0
void Instance::Reset(const InitializationParameters & kParams) {
    if (m_aPlots.get().size()) {
        GetCityPlots().Uninitialize();
        EditFeaturePlots().Uninitialize();
    }
    m_kConstants.m_iGridWidth = kParams.m_iGridWidth;
    m_kConstants.m_iGridHeight = kParams.m_iGridHeight;
    if (m_kConstants.m_iGridHeight * m_kConstants.m_iGridWidth != m_kConstants.m_iGridSize ||
        !m_aPlots.get().size()) {
        int gridSize = m_kConstants.m_iGridHeight;
        gridSize *= m_kConstants.m_iGridWidth;
        m_kConstants.m_iGridSize = gridSize;
        m_aPlots.edit().set_capacity(0);
        EditPlayerVisibility().Destroy();
    }
    m_iLandPlots = 0;
    m_iOwnedPlots = 0;
    m_iNaturalWonderCount = 0;
    m_kConstants.m_iTopLatitude = kParams.m_iTopLatitude;
    m_kConstants.m_iBottomLatitude = kParams.m_iBottomLatitude;
    m_kConstants.m_iTopLatitude = std::max(-90, (90 > m_kConstants.m_iTopLatitude ? m_kConstants.m_iTopLatitude : 90));
    m_kConstants.m_iBottomLatitude = std::max(-90, (90 > m_kConstants.m_iBottomLatitude ? m_kConstants.m_iBottomLatitude : 90));
    m_kConstants.m_eMapSizeType = kParams.m_eMapSize;
    m_kConstants.m_bWrapX = kParams.m_bWrapX;
    m_kConstants.m_bWrapY = kParams.m_bWrapY;
    const int resourceCount = Definitions::GetResourceDefinitions().GetCount();
    if (resourceCount) {
        m_aiResourceCount.edit().clear();
        m_aiResourceCount.edit().resize(resourceCount, 0);
        m_aiLandResourceCount.edit().clear();
        m_aiLandResourceCount.edit().resize(resourceCount, 0);
    }
    EditAreas().Clear();
    EditLandmasses().Clear();
    EditRegions().Clear();
    EditUnits().Clear();
    EditContinents().clear();
    GetAreaBuilder().Initialize();
    GetLandmassBuilder().Initialize();
    GetRegionBuilder().Uninitialize();
    GetRegionBuilder().Initialize();
    GetStartPositioner().Initialize();
    GameCore::Formation::Movement::GetInstance().Initialize(this);
    GameCore::Trade::Movement::GetInstance().Initialize(this);
}

// Linux XP2 RVA 0x2a480e0
void Instance::DoTurn() {
    for (uint index = 0; index < GetComponentCount(); ++index)
        EditComponentByIndex(index)->DoTurn();
}

// Linux XP2 RVA 0x2a48130
int Instance::GetResourceCount(GameCore::ResourceTypes eResource) const {
    const auto * resource = Definitions::GetResourceDefinitions().Find(static_cast<uint>(eResource));
    if (resource) return m_aiResourceCount.get()[resource->GetCollectionIndex()];
    return 0;
}

// Linux XP2 RVA 0x2a48180
void Instance::ChangeResourceCount(GameCore::ResourceTypes eIndex, int iChange) {
    const uint index = static_cast<uint>(eIndex);
    m_aiResourceCount.edit()[index] = (m_aiResourceCount.get()[index] + iChange);
}

// Linux XP2 RVA 0x2a481c0
int Instance::GetLandResourceCount(GameCore::ResourceTypes eResource) const {
    const auto * resource = Definitions::GetResourceDefinitions().Find(static_cast<uint>(eResource));
    if (resource) return m_aiLandResourceCount.get()[resource->GetCollectionIndex()];
    return 0;
}

// Linux XP2 RVA 0x2a48210
void Instance::ChangeLandResourceCount(GameCore::ResourceTypes eIndex, int iChange) {
    const uint index = static_cast<uint>(eIndex);
    m_aiLandResourceCount.edit()[index] = (m_aiLandResourceCount.get()[index] + iChange);
}

// Linux XP2 RVA 0x2a482b0
int Instance::GetFeatureCount(GameCore::FeatureTypes eFeature) const {
    const auto featureType = Types::GetIndex(eFeature);
    int count = 0;
    if (featureType != GameCore::FeatureTypes(-1)) {
        const int plotCount = GetPlotCount();
        if (plotCount <= 0) return count;
        for (int plotIndex = 0; plotIndex != plotCount; ++plotIndex) {
            const Feature::Instance feature = GetPlotUnchecked(plotIndex)->GetFeature();
            if (feature.GetType() != featureType) continue;
            if (!feature.GetLayout()) {
                ++count;
                continue;
            }
            count += plotIndex == feature.GetLayout()->GetLowestPlotIndex();
        }
        return count;
    }
    return count;
}

// Linux XP2 RVA 0x2a48520
bool Instance::RestoreVisibility(Player::Visibility::VisibilityMask ePlotUpdateMask) {
    auto & visibility = GetPlayerVisibility();
    const auto observer = Context::Globals::GetLocalObserver();
    const auto & observerVisibility = Context::Globals::GetPlayerVisibility(observer);
    const int plotCount = GetPlotCount();
    if (plotCount > 0) {
        ePlotUpdateMask = static_cast<Player::Visibility::VisibilityMask>(
            ePlotUpdateMask & ~Player::Visibility::VISIBILITY_MASK_RESOURCES);
        for (int plotIndex = 0; plotIndex < plotCount; ++plotIndex) {
            const auto revealedState = observerVisibility.GetRevealedState(plotIndex);
            if (revealedState != GameCore::RevealedState(0))
                visibility.RefreshVisibility(observer, plotIndex, revealedState, ePlotUpdateMask);
        }
    }
    bool restored = GetResourceBuilder().RestoreVisibility();
    restored &= GetImprovementBuilder().RestoreVisibility();
    restored &= GetRouteBuilder().RestoreVisibility();
    return restored;
}

// Linux XP2 RVA 0x2a48600
bool Instance::SwapVisibility(GameCore::PlayerTypes ePrevPlayer) {
    if (ePrevPlayer == GameCore::PlayerTypes(-1))
        return RestoreVisibility(Player::Visibility::VISIBILITY_MASK_ALL);
    auto & visibility = GetPlayerVisibility();
    const auto observer = Context::Globals::GetLocalObserver();
    if (observer != ePrevPlayer) {
        const auto & observerVisibility = Context::Globals::GetPlayerVisibility(observer);
        const auto & previousVisibility = Context::Globals::GetPlayerVisibility(ePrevPlayer);
        const int plotCount = GetPlotCount();
        for (int plotIndex = 0; plotIndex < plotCount; ++plotIndex) {
            const auto revealedState = observerVisibility.GetRevealedState(plotIndex);
            if (revealedState != previousVisibility.GetRevealedState(plotIndex))
                visibility.RefreshVisibility(observer, plotIndex, revealedState,
                    Player::Visibility::VISIBILITY_MASK_ALL);
        }
        bool swapped = GetResourceBuilder().SwapVisibility(ePrevPlayer);
        swapped &= GetImprovementBuilder().SwapVisibility(ePrevPlayer);
        swapped &= GetRouteBuilder().SwapVisibility(ePrevPlayer);
        return swapped;
    }
    return true;
}

// Linux XP2 RVA 0x2a488e0
void Instance::RegisterComponents() {
    Route::Manager::RegisterComponent("Route", Route::Manager::CreateComponent);
    EditParent().EditParent().RegisterComponents(0x9946ba81);
}

} // namespace GameCore::Map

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
    if (type == static_cast<GameCore::ContinentTypes>(-1)) return nullptr;
    auto it = EditContinents().begin();
    while (it != EditContinents().end()) {
        if (it->GetContinentType() == type) return &*it;
        ++it;
    }
    return nullptr;
}

// Linux XP2 RVA 0x2a483e0
GameCore::Map::Continent::Instance * Instance::AddContinentInUse(GameCore::ContinentTypes type) {
    if (type == static_cast<GameCore::ContinentTypes>(-1)) return nullptr;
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
    if (IsPlot(x, y)) return &m_aPlots.edit()[GetPlotIndex(x, y)];
    return nullptr;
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

// Linux XP2 RVA 0x2a48490
bool Instance::RestoreVisualState() {
    bool bResult = GetResourceBuilder().RestoreVisualState();
    bResult &= GetImprovementBuilder().RestoreVisualState();
    bResult &= GetRouteBuilder().RestoreVisualState();
    bResult &= GetStartPositioner().RestoreVisualState();
    return bResult;
}

} // namespace GameCore::Map

#include "AutoVariableBodies.hpp"
