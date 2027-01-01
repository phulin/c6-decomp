#include "Civ6/Src/GameCore/Core/Cache/Cache_Map_Utility.h"

#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.h"

#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"

#include "Civ6/Src/GameCore/Shared/GameAttribute.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/MapChanges.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"

#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"

#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"

#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"

#include "CivTech/Libs/Localization/include/Localization.h"

#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"

#include "CivTech/Libs/AutoVariable/FAutoVariable.h"

#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.h"

#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"

#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"

#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.h"

#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"

#include "CivTech/Libs/Types/Types_BaseMath.h"

#include "CivTech/Libs/AutoVariable/FAutoArchive.h"

#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"

#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Types/Types_BlockAllocator.h"

#include "CivTech/Libs/Types/Types_Vector.h"

#include "CivTech/Libs/Types/Types_Pair.h"

#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"

#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"

#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Landmass.h"

#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"

#include <algorithm>

namespace GameCore::Map {

 class Instance;

} // namespace GameCore::Map

#include "Civ6/Src/GameCore/XP2/Common/MapGen/Area_Builder.h"

#include "Civ6/Src/GameCore/Core/Common/MapGen/Area_Container.h"

#include "Civ6/Src/GameCore/Core/Common/Map_CityContainer.h"

#include "Civ6/Src/GameCore/Core/Common/Map_CityPlots.h"

#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Continent.h"

#include "Civ6/Src/GameCore/Core/Common/Map_FeaturePlots.h"

#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"

#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"

#include "Civ6/Src/GameCore/XP2/Common/MapGen/Landmass_Builder.h"

#include "Civ6/Src/GameCore/Core/Common/MapGen/Landmass_Container.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Manager.h"

#include "Civ6/Src/GameCore/XP2/Common/MapGen/Region_Builder.h"

#include "Civ6/Src/GameCore/Core/Common/MapGen/Region_Container.h"

#include "Civ6/Src/GameCore/XP2/Common/MapGen/Resource_Builder.h"

#include "Civ6/Src/GameCore/XP2/Common/Route_Builder.h"

#include "Civ6/Src/GameCore/XP2/Common/MapGen/Start_Positioner.h"

#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"

namespace GameCore::Map {

class InstanceValues {
public:
    GameCore::Map::Player::Visibility::Manager m_kPlayerVisibility;
    GameCore::Map::Terrain::Builder m_kTerrainBuilder;
    GameCore::Map::Improvement::Builder m_kImprovementBuilder;
    GameCore::Map::Improvement::Yields m_kImprovementYields;
    GameCore::Map::Resource::Builder m_kResourceBuilder;
    GameCore::Map::Route::Builder m_kRouteBuilder;
    GameCore::Map::Area::Container m_kAreas;
    GameCore::Map::Area::Builder m_kAreaBuilder;
    GameCore::Map::Landmass::Container m_kLandmasses;
    GameCore::Map::Landmass::Builder m_kLandmassBuilder;
    GameCore::Map::Region::Container m_kRegions;
    GameCore::Map::Region::Builder m_kRegionBuilder;
    GameCore::Map::StartPositioner m_kStartPositioner;
    GameCore::Map::Continent::ContVector m_kContinents;
    GameCore::Map::CityPlots m_kCityPlots;
    GameCore::Map::FeaturePlots m_kFeaturePlots;
    GameCore::Map::CityContainer m_kCities;
    // XP2 declaration 0x2a47330
    InstanceValues(GameCore::Map::Instance * pkParent);
};

} // namespace GameCore::Map

#include "Civ6/Src/GameCore/Shared/Reflection_BaseInstance.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"

#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_StartRegion.h"

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Area.h"

#include "Civ6/Src/GameCore/XP2/Common/MapGen/MapAnalysis.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_ILogging.h"

#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"

#include "Civ6/Src/GameCore/Core/Common/Map_Utility.h"

#include "CivTech/Libs/DataVariant/Data_Variant.h"

#include "Civ6/Src/GameCore/Core/Common/Context_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

#include "Civ6/Src/GameCore/XP2/Common/Formation_Movement.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"

#include "Civ6/Src/GameCore/Core/Cache/Cache_Map_Instance.h"

#include "Civ6/Src/GameCore/Core/Cache/Cache_Plot_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TerrainClass.h"

#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"

#include "Civ6/Src/GameCore/Core/Common/Feature_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/Route_Instance.h"

#include "Civ6/Src/GameCore/Shared/Signals.h"

#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"

#include "Civ6/Src/GameCore/XP2/Common/Trade_Movement.h"

#include "Civ6/Src/GameCore/XP2/Common/GameCoreTypes_Conversion.h"

#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_TeleportTo.h"

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_PlotYields.h"

#include "CivTech/Libs/Platform/Common/Platform_Memory.h"

#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiScoutUse.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resolution.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitOperation.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Discussion.h"

#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"

#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"

#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Visibility_Manager.h"

#include "Civ6/Src/GameCore/Shared/Utilities.h"

#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"

#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"

#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Power.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Resources.h"

#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"

#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidResource.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"

#include "Civ6/Src/GameCore/Core/Common/Map_SparseAttributeTable.h"

#include "Civ6/Src/GameCore/Shared/Optional.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"

#include "Civ6/Src/GameCore/Shared/Random.h"

#include "Civ6/Src/GameCore/Shared/SharedParameters.h"

#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"

#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"

#include "CivTech/Libs/FileSystem/Common/Path_Buffer.h"

#include "CivTech/Libs/Platform/Common/Platform_Atomics.h"

#include "CivTech/Libs/Types/Types_FastDelegate.h"

#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"

#include "CivTech/Libs/String/Common/String_Palette.h"

#include "CivTech/Libs/Types/Types_List.h"

#include "Civ6/Src/GameCore/Core/Common/City_CInstance.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Combat.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Gold.h"

#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_BaseHandler.h"

#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.h"

#include "Civ6/Src/GameCore/XP2/Common/Configuration_Map.h"

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"

#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"

#include "CivTech/Libs/Database/include/Database_Interfaces.h"

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgendaForCivic.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Visibility.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Initializer.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_GreatPeoplePoints.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Signals.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"

#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.h"

#include "CivTech/Libs/Serialization/Common/StreamOperators/Stream_TypesContainers.h"

#include "Civ6/Src/GameCore/Shared/Serialization_STL.h"

#include "CivTech/Libs/Serialization/Common/StreamOperators/Stream_TypesArray.h"

#include "CivTech/Libs/AutoVariable/ToString_CommonTypes.h"

#include "Civ6/Src/GameCore/Shared/ToString_Helpers.h"

namespace Serialization {

// Linux XP2 RVA 0x2a46dd0
OStream& operator<<(OStream& stream, const GameCore::Map::Instance& value) {
    value.Write(stream);
    return stream;
}

// Linux XP2 RVA 0x2a46ff0
IStream& operator>>(IStream& stream, GameCore::Map::Instance& value) {
    value.Read(stream);
    return stream;
}

// Linux XP2 RVA 0x2a47240
OStream& operator<<(OStream& stream, const GameCore::Map::PlotVector& plots) {
    stream << GameCore::Map::Plot::Instance::GetSerializationVersion();
    stream << plots.size();
    for (auto it = plots.begin(); it != plots.end(); ++it)
        it->Write(stream);
    return stream;
}

// Linux XP2 RVA 0x2a472c0
IStream& operator>>(IStream& stream, GameCore::Map::PlotVector& plots) {
    int version;
    unsigned int count;
    stream >> version;
    stream >> count;
    plots.resize(count);
    for (unsigned int i = 0; i < count; ++i)
        plots[i].Read(stream, version);
    return stream;
}

} // namespace Serialization

namespace GameCore::Map {

// Linux XP2 RVA 0x2a47330
InstanceValues::InstanceValues(GameCore::Map::Instance * pkParent)
    : m_kAreas(pkParent),
      m_kAreaBuilder(pkParent),
      m_kLandmasses(pkParent),
      m_kLandmassBuilder(pkParent),
      m_kRegions(pkParent),
      m_kRegionBuilder(pkParent),
      m_kStartPositioner(pkParent),
      m_kContinents(),
      m_kCityPlots(pkParent),
      m_kFeaturePlots(pkParent),
      m_kCities(pkParent) {}

// Linux XP2 RVA 0x2a474d0
const GameCore::Map::Instance & GetInstance() {
    return *Context::Globals::GetMap();
}

// Linux XP2 RVA 0x2a474e0
const GameCore::Map::Instance & Get() {
    return *Context::Globals::GetMap();
}

// Linux XP2 RVA 0x2a474f0
const GameCore::Map::IInstance& GetInstance(const GameCore::Interfaces::ICore* pkParent) {
    if (pkParent->IsFinalKindOf(0)) return GetInstance();
    return Cache::Map::GetInstance();
}

// Linux XP2 RVA 0x2a47510
const GameCore::Map::IInstance& Get(const GameCore::Interfaces::ICore* pkParent) {
    if (pkParent->IsFinalKindOf(0)) return Get();
    return Cache::Map::GetInstance();
}

// Linux XP2 RVA 0x2a47530
const GameCore::Map::IInstance& GetInstance(const GameCore::Interfaces::ICore& kParent) {
    if (kParent.IsFinalKindOf(0)) return GetInstance();
    return Cache::Map::GetInstance();
}

// Linux XP2 RVA 0x2a47550
const GameCore::Map::IInstance& Get(const GameCore::Interfaces::ICore& kParent) {
    if (kParent.IsFinalKindOf(0)) return Get();
    return Cache::Map::GetInstance();
}

// Linux XP2 RVA 0x2a47570
GameCore::Map::Instance & EditInstance() {
    return *Context::Globals::EditMap();
}

// Linux XP2 RVA 0x2a47580
GameCore::Map::Instance & Edit() {
    return *Context::Globals::EditMap();
}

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
        C6_GAME_FILE(R"(Core\Common\Map_Instance.cpp)", "Core/Common/Map_Instance.cpp"),
        225, 51, 0) InstanceValues(this);
}

// Linux XP2 RVA 0x2a47950
Instance::~Instance() {
    Uninitialize();
    delete m_pkValues;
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
    m_kConstants.m_iTopLatitude = m_kConstants.m_iTopLatitude < 90 ? m_kConstants.m_iTopLatitude : 90;
    m_kConstants.m_iTopLatitude = m_kConstants.m_iTopLatitude > -90 ? m_kConstants.m_iTopLatitude : -90;
    m_kConstants.m_iBottomLatitude = m_kConstants.m_iBottomLatitude < 90 ? m_kConstants.m_iBottomLatitude : 90;
    m_kConstants.m_iBottomLatitude = m_kConstants.m_iBottomLatitude > -90 ? m_kConstants.m_iBottomLatitude : -90;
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

// Linux XP2 RVA 0x2a480e0
void Instance::DoTurn() {
    for (uint index = 0; index < GetComponentCount(); ++index)
        EditComponentByIndex(index)->DoTurn();
}

} // namespace GameCore::Map

// Linux XP2 RVA 0x2a47f30
void GameCore::Map::Instance::Setup() {
}

namespace GameCore::Map {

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

static __attribute__((always_inline)) PlotVector& EditPlots(FAutoVariable<PlotVector, void>& plots) { return plots.edit(); }

static const PlotVector& GetPlots(const FAutoVariable<PlotVector, void>& plots) { return plots.get(); }

#include "Civ6/Src/GameCore/Core/Common/Map_Instance.inl"

// Linux XP2 RVA 0x2a48250
void Instance::ChangeLandPlotCount(int iChange) {
    m_iLandPlots = m_iLandPlots.get() + iChange;
}

// Linux XP2 RVA 0x2a48290
void Instance::ChangeNaturalWonderCount(int iChange) {
    m_iNaturalWonderCount = m_iNaturalWonderCount.get() + iChange;
}

// Linux XP2 RVA 0x2a482b0
int Instance::GetFeatureCount(GameCore::FeatureTypes eFeature) const {
    eFeature = Types::GetIndex(eFeature);
    if (eFeature != GameCore::FeatureTypes(-1)) {
        int iCount = 0;
        const uint uiPlotCount = GetPlotCount();
        for (uint i = 0; i < uiPlotCount; ++i) {
            const Map::Plot::Instance * pkPlot = GetPlotUnchecked(i);
            const Feature::Instance kFeature = pkPlot->GetFeature();
            if (kFeature.GetType() == eFeature) {
                if (kFeature.GetLayout()) {
                    if (kFeature.GetLayout()->GetLowestPlotIndex() == i) {
                        ++iCount;
                    }
                } else {
                    ++iCount;
                }
            }
        }
        return iCount;
    }
    return 0;
}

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

// Linux XP2 RVA 0x2a48490
bool Instance::RestoreVisualState() {
    bool bResult = true;
    bResult &= GetResourceBuilder().RestoreVisualState();
    bResult &= GetImprovementBuilder().RestoreVisualState();
    bResult &= GetRouteBuilder().RestoreVisualState();
    bResult &= GetStartPositioner().RestoreVisualState();
    return bResult;
}

// Linux XP2 RVA 0x2a48520
bool Instance::RestoreVisibility(Player::Visibility::VisibilityMask ePlotUpdateMask) {
    bool bResult = true;
    ePlotUpdateMask = static_cast<Player::Visibility::VisibilityMask>(ePlotUpdateMask & ~Player::Visibility::VISIBILITY_MASK_RESOURCES);
    auto & kPlayerVisManager = GetPlayerVisibility();
    const PlayerTypes ePlayer = Context::Globals::GetLocalObserver();
    const auto & kPlayerVis = Context::Globals::GetPlayerVisibility(ePlayer);
    const int iNumPlots = GetPlotCount();
    for (int iI = 0; iI < iNumPlots; ++iI) {
        const RevealedState eState = kPlayerVis.GetRevealedState(iI);
        if (eState != RevealedState(0)) {
            kPlayerVisManager.RefreshVisibility(ePlayer, iI, eState, ePlotUpdateMask);
        }
    }
    bResult &= GetResourceBuilder().RestoreVisibility();
    bResult &= GetImprovementBuilder().RestoreVisibility();
    bResult &= GetRouteBuilder().RestoreVisibility();
    return bResult;
}

// Linux XP2 RVA 0x2a48600
bool Instance::SwapVisibility(GameCore::PlayerTypes ePrevPlayer) {
    if (ePrevPlayer == GameCore::PlayerTypes(-1))
        return RestoreVisibility(Player::Visibility::VISIBILITY_MASK_ALL);
    bool bResult = true;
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
        bResult &= GetResourceBuilder().SwapVisibility(ePrevPlayer);
        bResult &= GetImprovementBuilder().SwapVisibility(ePrevPlayer);
        bResult &= GetRouteBuilder().SwapVisibility(ePrevPlayer);
    }
    return bResult;
}

// Linux XP2 RVA 0x2a48730
const GameCore::Map::Player::Visibility::Manager & Instance::GetPlayerVisibility() const { return m_pkValues->m_kPlayerVisibility; }

// Linux XP2 RVA 0x2a485f0
GameCore::Map::Player::Visibility::Manager & Instance::GetPlayerVisibility() { return m_pkValues->m_kPlayerVisibility; }

// Linux XP2 RVA 0x2a48090
GameCore::Map::Player::Visibility::Manager & Instance::EditPlayerVisibility() { return m_pkValues->m_kPlayerVisibility; }

// Linux XP2 RVA 0x2a48740
const GameCore::Map::Player::Visibility::Instance & Instance::GetPlayerVisibility(GameCore::PlayerTypes ePlayer) const {
    return m_pkValues->m_kPlayerVisibility.GetVisibility(ePlayer);
}

// Linux XP2 RVA 0x2a48750
const GameCore::Map::UnitContainer & Instance::GetUnits() const {
    return m_kUnits.get();
}

// Linux XP2 RVA 0x2a48760
const GameCore::Map::CityContainer & Instance::GetCities() const { return m_pkValues->m_kCities; }

// Linux XP2 RVA 0x2a48770
GameCore::Map::CityContainer & Instance::EditCities() { return m_pkValues->m_kCities; }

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

// Linux XP2 RVA 0x2a48800
GameCore::Map::Terrain::Builder & Instance::GetTerrainBuilder() { return m_pkValues->m_kTerrainBuilder; }

// Linux XP2 RVA 0x2a48810
const GameCore::Map::Terrain::Builder & Instance::GetTerrainBuilder() const { return m_pkValues->m_kTerrainBuilder; }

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

// Linux XP2 RVA 0x2a480a0
GameCore::Map::Area::Builder & Instance::GetAreaBuilder() { return m_pkValues->m_kAreaBuilder; }

// Linux XP2 RVA 0x2a480b0
GameCore::Map::Landmass::Builder & Instance::GetLandmassBuilder() {
    return m_pkValues->m_kLandmassBuilder;
}

// Linux XP2 RVA 0x2a480c0
GameCore::Map::Region::Builder & Instance::GetRegionBuilder() { return m_pkValues->m_kRegionBuilder; }

// Linux XP2 RVA 0x2a480d0
GameCore::Map::StartPositioner & Instance::GetStartPositioner() { return m_pkValues->m_kStartPositioner; }

// Linux XP2 RVA 0x2a48880
const GameCore::Map::StartPositioner & Instance::GetStartPositioner() const { return m_pkValues->m_kStartPositioner; }

// Linux XP2 RVA 0x2a48070
GameCore::Map::CityPlots & Instance::GetCityPlots() { return m_pkValues->m_kCityPlots; }

// Linux XP2 RVA 0x2a48890
const GameCore::Map::CityPlots & Instance::GetCityPlots() const { return m_pkValues->m_kCityPlots; }

// Linux XP2 RVA 0x2a488a0
GameCore::Map::Improvement::Yields & Instance::GetImprovementYields() {
    return m_pkValues->m_kImprovementYields;
}

// Linux XP2 RVA 0x2a488b0
const GameCore::Map::Improvement::Yields & Instance::GetImprovementYields() const {
    return m_pkValues->m_kImprovementYields;
}

// Linux XP2 RVA 0x2a48080
GameCore::Map::FeaturePlots & Instance::EditFeaturePlots() { return m_pkValues->m_kFeaturePlots; }

// Linux XP2 RVA 0x2a488c0
const GameCore::Map::FeaturePlots & Instance::GetFeaturePlots() const { return m_pkValues->m_kFeaturePlots; }

// Linux XP2 RVA 0x2a488d0
GameCore::Map::UnitContainer & Instance::EditUnits() {
    return m_kUnits.edit();
}

const int CurrentVersion = 4;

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
    bool bResult = true;
    bResult &= WriteComponents(saveTo);
    return bResult;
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
    bool bResult = true;
    if (version >= 4) bResult &= ReadComponents(loadFrom);
    return bResult;
}

// Linux XP2 RVA 0x2a488e0
void Instance::RegisterComponents() {
    Route::Manager::RegisterComponent("Route", Route::Manager::CreateComponent);
    EditParent().EditParent().RegisterComponents(0x9946ba81);
}

// Linux XP2 RVA 0x2a48960
GameCore::Game::Instance * Instance::GetGame() const {
    return static_cast<GameCore::Game::Instance*>(m_pkParent);
}

// Linux XP2 RVA 0x2a48970
const GameCore::Game::Instance & Instance::GetParent() const {
    return *static_cast<GameCore::Game::Instance*>(m_pkParent);
}

// Linux XP2 RVA 0x2a48950
GameCore::Game::Instance & Instance::EditParent() {
    return *static_cast<GameCore::Game::Instance*>(m_pkParent);
}

const GameCore::Map::Area::Builder & Instance::GetAreaBuilder() const { return m_pkValues->m_kAreaBuilder; }

const GameCore::Map::Region::Builder & Instance::GetRegionBuilder() const { return m_pkValues->m_kRegionBuilder; }

const GameCore::Map::Landmass::Builder & Instance::GetLandmassBuilder() const {
    return m_pkValues->m_kLandmassBuilder;
}

void Instance::ChangeOwnedPlots(int iChange) {
    m_iOwnedPlots += iChange;
}

} // namespace GameCore::Map
