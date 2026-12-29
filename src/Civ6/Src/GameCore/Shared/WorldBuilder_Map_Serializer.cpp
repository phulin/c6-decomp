#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/MapAccess.inl"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Manager.h"
#include "Reconstruction/inc/GameCore/WorldBuilder/Map/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Map_Manager.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Player_Serializer.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_SerializationDatabase.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.hpp"
#include "Reconstruction/inc/Data/TypedVariantManager.hpp"
#include "EASTL/list.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Configuration.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Area_Builder.h"
#include "Civ6/Src/GameCore/Core/Common/Feature_Instance.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.parts/InitializationParameters.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstanceIsPlot.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstancePlotXY.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Map_Visibility_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Manager.parts/VisibilityUpdates.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/TerrainAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Map.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Resource_Builder.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Start_Positioner.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Terrain_Manager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "CivTech/Libs/FileSystem/Common/Path_Buffer.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/String/Buffer.inl"
#include "CivTech/Libs/String/Common/String_Base.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/MapChanges.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Blackboard.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Gossip_Manager.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Trade_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.h"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Route.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.inl"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.parts/CoreComponentContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/GameValues.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/PlayerAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.parts/PlayerID.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Parameters.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EngineUtilityAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Logging.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EditGame.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/ScriptSystem.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.parts/Instance.inl"
#include "Reconstruction/src/GameCore/Definition/DefinitionCollectionWithTypeIndexIterators.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.parts/Volcano.inl"
#include "Reconstruction/src/GameCore/Map/PlotIndex.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/ContinentAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/GeographyAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/FeatureAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/LandmassAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/RiverAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/ImprovementOwner.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/UnitCount.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/RouteType.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.parts/InstanceDistrictValue.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Sparse_Plot_Vector.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_StartRegion.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Terrain_Manager.parts/CoastalLowlandDataHandler.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.parts/UnitContainer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Shared/Random.inl"
#include "Reconstruction/src/GameCore/Types/Functions.inl"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Command_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Manager.parts/Manager.inl"
#include "Reconstruction/src/MSVC2012.inl"
#include "CivTech/Libs/Platform/Common/Platform_Atomics.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "CivTech/Libs/String/Common/String_Palette.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_BlockAllocator.parts/BlockAllocator.inl"
#include "CivTech/Libs/Types/Types_List.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Map.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Globals.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Area.parts/Boundaries.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Area_Builder.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.parts/Eruption.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.parts/Ice.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Feature_Instance.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.parts/IRiverDataModel.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedRiver.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_RandomEvents.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.h"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Start_Positioner.parts/StartPosInfo.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Start_Positioner.parts/StartPositioner.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Terrain_Manager.parts/CoastalLowlandDataHandler.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Terrain_Manager.parts/CoastalLowlandDataModel.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Terrain_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Reconstruction/auto/GameCore/Utilities/Functions.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.parts/ChangedObjectEntry.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.parts/ValueChangeHandler.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.parts/ValueChangedEntry.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.parts/ValueEntry.inl"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Mod_Manager.parts/CommonData.auto.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Mod_Manager.parts/MapSettings.auto.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Mod_Manager.parts/MetaData.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantType.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.parts/CoordRange.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.parts/Coordinates.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.parts/Hexspace_Functions.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.parts/Direction.auto.inl"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Map_Serializer.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/Core/Common/Map_CityContainer.h"
#include "Civ6/Src/GameCore/Core/Common/Map_CityPlots.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributesWorking.inl"
#include "Civ6/Src/GameCore/XP2/Common/Route_Builder.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributesWonder.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributesAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributes.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributes.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Plot_Reflection.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"

namespace Platform {
int _stricmp(const char*, const char*);
int strcmp(const char*, const char*);
double strtod(const char*, char**);
long strtol(const char*, char**, int);
}

namespace GameCore::WorldBuilder::Map {

// Linux XP2 RVA 0x2d630a0
bool WriteMap(IDatabasePtr pkDatabase, const GameCore::Map::Instance* pkMap) {
    {
        Database::QueryPtr pQuery(pkDatabase->Query(
            "INSERT INTO Map (ID, Width, Height, TopLatitude, BottomLatitude, WrapX, WrapY, MapSizeType) VALUES (?,?,?,?,?,?,?,?)",
            -1));
        if (pQuery) {
            pQuery->BindText(1, "Default", -1);
            pQuery->Bind(2, pkMap->GetGridWidth());
            pQuery->Bind(3, pkMap->GetGridHeight());
            pQuery->Bind(4, pkMap->GetTopLatitude());
            pQuery->Bind(5, pkMap->GetBottomLatitude());
            pQuery->Bind(6, static_cast<int>(pkMap->IsWrapX()));
            pQuery->Bind(7, static_cast<int>(pkMap->IsWrapY()));
            pQuery->BindText(8, Types::GetName(pkMap->GetMapSize()), -1);
            pQuery->Execute();
        }
    }
    {
        Database::QueryPtr pQuery(pkDatabase->Query("INSERT INTO MapAttributes (Name, Value) VALUES (?,?)", -1));
        if (pQuery) {
            const auto& config = *Context::Globals::GetConfiguration();
            const auto& mapConfig = config.GetMapConfiguration();
            ::String::Buffer<260, ::String::ASCII> script;
            if (mapConfig.GetScript(script.GetBufferWriter(), script.GetBufferSize())) {
                pQuery->BindText(1, "MapScript", -1);
                pQuery->BindText(2, script.c_str(), -1);
                pQuery->Execute();
                pQuery->Reset();
            }
            if (config.GetRuleSet()) {
                pQuery->BindText(1, "Ruleset", -1);
                pQuery->BindText(2, config.GetRuleSet(), -1);
                pQuery->Execute();
                pQuery->Reset();
            }
        }
    }
    return true;
}

// Linux XP2 RVA 0x2d636d0
static void ApplyMapAttribute(GameCore::Configuration::Game::Instance& kConfig,
                              const char* pszName, const char*) {
    (void)kConfig.EditMapConfiguration();
    if (Platform::_stricmp(pszName, "MapScript"))
        (void)Platform::_stricmp(pszName, "Ruleset");
}

// Linux XP2 RVA 0x2d635a0
bool ReadMapConfiguration(GameCore::WorldBuilder::IDatabasePtr pkDatabase,
                          GameCore::Configuration::Game::Instance& kConfig) {
    GameCore::Configuration::Map::Instance& kMapConfig = kConfig.EditMapConfiguration();
    bool bSuccess = false;
    {
        if (Database::QueryPtr pQuery{pkDatabase->Query(
                "SELECT MapSizeType from Map Where ID = ? LIMIT 1", -1)}) {
            pQuery->BindText(1, "Default", -1);
            if (pQuery->Step()) {
                int i = 0;
                kMapConfig.SetMapSize(static_cast<GameCore::MapSizeTypes>(
                    GameCore::Utilities::MakeHash(pQuery->GetText(i++))));
                bSuccess = true;
            }
        }
    }
    Database::QueryPtr pQuery(pkDatabase->Query(
        "SELECT Name, Value from MapAttributes", -1));
    while (pQuery && pQuery->Step()) {
        int i = 0;
        ApplyMapAttribute(kConfig, pQuery->GetText(i++), pQuery->GetText(i++));
    }
    return bSuccess;
}

// Linux XP2 RVA 0x2d63580
static void ApplyMapAttribute(GameCore::Map::Instance*, const char* pszName, const char* pszValue) {
    ApplyMapAttribute(*Context::Globals::EditConfiguration(), pszName, pszValue);
}

// Linux XP2 RVA 0x2d63370
bool ReadMap(IDatabasePtr pkDatabase, GameCore::Map::Instance* pkMap) {
    bool bSuccess = false;
    Context::Globals::EditConfiguration()->EditMapConfiguration().SetWorldBuilder(true);
    {
        Database::QueryPtr pQuery(pkDatabase->Query(
            "SELECT Width, Height, TopLatitude, BottomLatitude, WrapX, WrapY, MapSizeType from Map Where ID = ? LIMIT 1",
            -1));
        if (pQuery) {
            pQuery->BindText(1, "Default", -1);
            if (pQuery->Step()) {
                GameCore::Map::InitializationParameters parameters(0, 0, 90, -90, true, false, MapSizeTypes(-1));
                parameters.m_iGridWidth = pQuery->GetInt(0);
                parameters.m_iGridHeight = pQuery->GetInt(1);
                parameters.m_iTopLatitude = pQuery->GetInt(2);
                parameters.m_iBottomLatitude = pQuery->GetInt(3);
                parameters.m_bWrapX = pQuery->GetBool(4);
                parameters.m_bWrapY = pQuery->GetBool(5);
                parameters.m_eMapSize =
                    Types::GetIndex(static_cast<MapSizeTypes>(Utilities::MakeHash(pQuery->GetText(6))));
                pkMap->Initialize(parameters);
                Context::Globals::EditPlayerVisibility().DisableVisibilityUpdateMessages(true);
                bSuccess = true;
            }
        }
    }
    Database::QueryPtr pQuery(pkDatabase->Query("SELECT Name, Value from MapAttributes", -1));
    if (pQuery) {
        while (pQuery->Step()) {
            int i = 0;
            ApplyMapAttribute(pkMap, pQuery->GetText(i++), pQuery->GetText(i++));
        }
    }
    return bSuccess;
}

// Linux XP2 RVA 0x2d66930
static bool IsNumber(const char* text, bool* isReal) {
    const uint length = String::Length(text);
    bool foundPoint = false;
    for (uint i = 0; i < length; ++i) {
        const char c = text[i];
        if (!foundPoint && c == '.')
            foundPoint = true;
        else if (!(i == 0 && (c == '+' || c == '-')) && (c < '0' || c > '9'))
            return false;
    }
    *isReal = foundPoint;
    return true;
}

// Linux XP2 RVA 0x2d65940
static void ReadProperty(Data::TypedVariant& value, const char* text, const char*) {
    if (Platform::strcmp(text, "true") == 0) {
        value.Set(true);
    } else if (Platform::strcmp(text, "false") == 0) {
        value.Set(false);
    } else {
        bool isReal = false;
        if (!IsNumber(text, &isReal))
            Data::TypedVariantManager::GetDefault().CreateVariant(value, text);
        else if (isReal)
            value.Set(static_cast<float>(Platform::strtod(text, nullptr)));
        else
            value.Set(static_cast<int>(Platform::strtol(text, nullptr, 10)));
    }
}

// Linux XP2 RVA 0x2d64bb0
bool ReadPlots(IDatabasePtr pkDatabase, GameCore::Map::Instance* pkMap) {
    auto& terrain = pkMap->GetTerrainBuilder();
    {
        Database::QueryPtr pQuery(
            pkDatabase->Query("SELECT ID, TerrainType, ContinentType, IsImpassable from Plots", -1));
        if (pQuery) {
            while (pQuery->Step()) {
                const int index = pQuery->GetInt(0);
                if (auto* plot = pkMap->EditPlot(index)) {
                    terrain.SetTerrainType(
                        plot, Types::GetIndex(static_cast<TerrainTypes>(Utilities::MakeHash(pQuery->GetText(1)))));
                    terrain.SetContinentType(
                        plot, Types::GetIndex(static_cast<ContinentTypes>(Utilities::MakeHash(pQuery->GetText(2)))));
                }
            }
        }
    }
    if (SerializationDatabase::ColumnExists(pkDatabase, "PlotAttributes", "Type")) {
        Database::QueryPtr pQuery(pkDatabase->Query("SELECT ID, Type, Name, Value from PlotAttributes", -1));
        if (pQuery) {
            while (pQuery->Step()) {
                const int index = pQuery->GetInt(0);
                auto* plot = pkMap->EditPlot(index);
                if (!plot) continue;
                const char* type = pQuery->GetText(1);
                if (!type) continue;
                if (Platform::strcmp(type, "Feature") == 0) {
                    const char* name = pQuery->GetText(2);
                    Data::TypedVariant value;
                    ReadProperty(value, pQuery->GetText(3), name);
                    const auto property = GameCore::Map::Properties::Feature;
                    Manager::GetInstance().SetPlotValue(index, property, name, std::move(value));
                } else if (Platform::strcmp(type, "Dynamic") == 0) {
                    const char* name = pQuery->GetText(2);
                    Data::TypedVariant value;
                    ReadProperty(value, pQuery->GetText(3), name);
                    const auto property = GameCore::Map::Properties::Dynamic;
                    Manager::GetInstance().SetPlotValue(index, property, name, std::move(value));
                }
            }
        }
    }
    pkMap->GetAreaBuilder().Recalculate();
    {
        Database::QueryPtr pQuery(pkDatabase->Query(
            "SELECT ID, IsNEOfRiver, IsWOfRiver, IsNWOfRiver, EFlowDirection, SEFlowDirection, SWFlowDirection from PlotRivers",
            -1));
        if (pQuery) {
            pkMap->GetResourceBuilder();
            while (pQuery->Step()) {
                const int index = pQuery->GetInt(0);
                if (auto* plot = pkMap->EditPlot(index)) {
                    const bool isNEOfRiver = pQuery->GetBool(1);
                    const bool isWOfRiver = pQuery->GetBool(2);
                    const bool isNWOfRiver = pQuery->GetBool(3);
                    const auto eastFlow = static_cast<FlowDirectionTypes>(pQuery->GetInt(4));
                    const auto southEastFlow = static_cast<FlowDirectionTypes>(pQuery->GetInt(5));
                    const auto southWestFlow = static_cast<FlowDirectionTypes>(pQuery->GetInt(6));
                    terrain.SetNEOfRiver(plot, isNEOfRiver, southWestFlow);
                    terrain.SetWOfRiver(plot, isWOfRiver, eastFlow);
                    terrain.SetNWOfRiver(plot, isNWOfRiver, southEastFlow);
                }
            }
        }
    }
    {
        Database::QueryPtr pQuery(
            pkDatabase->Query("SELECT ID, IsNEOfCliff, IsWOfCliff, IsNWOfCliff from PlotCliffs", -1));
        if (pQuery) {
            pkMap->GetResourceBuilder();
            while (pQuery->Step()) {
                const int index = pQuery->GetInt(0);
                if (auto* plot = pkMap->EditPlot(index)) {
                    terrain.SetNEOfCliff(plot, pQuery->GetBool(1));
                    terrain.SetWOfCliff(plot, pQuery->GetBool(2));
                    terrain.SetNWOfCliff(plot, pQuery->GetBool(3));
                }
            }
        }
    }
    {
        Database::QueryPtr pQuery(
            pkDatabase->Query("SELECT ID, ResourceType, ResourceCount from PlotResources", -1));
        if (pQuery) {
            auto& resources = pkMap->GetResourceBuilder();
            while (pQuery->Step()) {
                const int index = pQuery->GetInt(0);
                if (auto* plot = pkMap->EditPlot(index)) {
                    resources.SetResourceType(
                        plot, Types::GetIndex(static_cast<ResourceTypes>(Utilities::MakeHash(pQuery->GetText(1)))),
                        pQuery->GetInt(2));
                }
            }
        }
    }
    {
        Database::QueryPtr pQuery(pkDatabase->Query("SELECT ID, FeatureType from PlotFeatures", -1));
        if (pQuery) {
            pkMap->GetResourceBuilder();
            while (pQuery->Step()) {
                const int index = pQuery->GetInt(0);
                if (auto* plot = pkMap->EditPlot(index)) {
                    const auto hash = static_cast<FeatureTypes>(Utilities::MakeHash(pQuery->GetText(1)));
                    if (hash == FeatureTypes(0xa5329cb5)) {
                        // A volcano needs the mountain form of its terrain; coast becomes grassland.
                        const TerrainTypes current = plot->GetTerrainType();
                        if (current <= TerrainTypes(15)) {
                            const uint type = current == TerrainTypes(15) ? 2 : static_cast<uint>(current);
                            terrain.SetTerrainType(plot, static_cast<TerrainTypes>(type + (2 - type % 3)));
                        }
                    }
                    const DirectionTypes direction = plot->GetFeature().GetDirection();
                    terrain.SetFeatureType(plot, Types::GetIndex(hash), direction);
                }
            }
        }
    }
    {
        Database::QueryPtr pQuery(pkDatabase->Query("SELECT ID, Owner from PlotOwners", -1));
        if (pQuery) {
            pkMap->GetRouteBuilder();
            while (pQuery->Step()) {
                const int index = pQuery->GetInt(0);
                if (auto* plot = pkMap->EditPlot(index))
                    plot->SetOwner(Player::Serializer::SerializedIDToPlayerID(pQuery->GetInt(1)), -1);
            }
        }
    }
    {
        Database::QueryPtr pQuery(pkDatabase->Query("SELECT ID, Player from RevealedPlots", -1));
        if (pQuery) {
            pkMap->GetPlayerVisibility();
            while (pQuery->Step()) {
                const int index = pQuery->GetInt(0);
                const PlayerTypes player = Player::Serializer::SerializedIDToPlayerID(pQuery->GetInt(1));
                if (static_cast<uint>(player) < 64 && index < pkMap->GetPlotCount())
                    GameCore::Map::Player::Visibility::Builder::SetRevealed(player, index, true);
            }
        }
    }
    if (SerializationDatabase::ColumnExists(pkDatabase, "PlotAttributes", "Type")) {
        {
            Database::QueryPtr pQuery(
                pkDatabase->Query("SELECT ID, Type, Name, Value from PlotAttributes Where Type = ?", -1));
            if (pQuery) {
                auto& lowlands = GameCore::Map::Terrain::Manager::Edit().EditCoastalLowlands();
                pQuery->BindText(1, "CoastalLowland", -1);
                while (pQuery->Step()) {
                    const int index = pQuery->GetInt(0);
                    auto* plot = pkMap->EditPlot(index);
                    if (!plot) continue;
                    const char* name = pQuery->GetText(2);
                    if (Platform::strcmp(name, "Type") == 0) {
                        const char* type = pQuery->GetText(3);
                        const auto hash = static_cast<CoastalLowlandTypes>(Utilities::MakeHash(type));
                        lowlands.AddCoastalLowland(index, hash);
                    }
                }
                pQuery->Reset();
            }
        }
        {
            Database::QueryPtr pQuery(
                pkDatabase->Query("SELECT ID, Value from PlotAttributes Where Type = ? AND Name = ?", -1));
            if (pQuery) {
                Manager::GetInstance();
                auto& features = GameCore::Map::Feature::Manager::Edit();
                pQuery->BindText(1, "IceLossEvent", -1);
                pQuery->BindText(2, "RandomEventType", -1);
                while (pQuery->Step()) {
                    const int index = pQuery->GetInt(0);
                    const char* type = pQuery->GetText(1);
                    if (!type) continue;
                    const auto hash = static_cast<RandomEventTypes>(Utilities::MakeHash(type));
                    const auto event = Types::GetIndex(hash);
                    if (event != RandomEventTypes(-1)) features.AddIce(index, event);
                }
                pQuery->Reset();
            }
        }
    }
    {
        struct TRiverMetadata {
            int iDatabaseID;
            int iRiverID;
            ::String::Basic szType;
            ::String::Basic szDiscoveringCiv;
            ::String::Basic szCustomName;
        };
        auto& rivers = GameCore::Map::River::Manager::Edit();
        eastl::list<TRiverMetadata> metadata;
        const auto findRiver = [](int id, const eastl::list<TRiverMetadata>& rivers) {
            for (const auto& river : rivers)
                if (river.iDatabaseID == id) return river.iRiverID;
            return id;
        };
        if (SerializationDatabase::TableExists(pkDatabase, "NamedRiver")) {
            Database::QueryPtr pQuery(
                pkDatabase->Query("SELECT ID, Type, DiscoveringCiv, CustomName from NamedRiver", -1));
            if (pQuery) {
                while (pQuery->Step()) {
                    metadata.push_back();
                    int column = 0;
                    metadata.back().iDatabaseID = pQuery->GetInt(column++);
                    metadata.back().szType = pQuery->GetText(column++);
                    metadata.back().szDiscoveringCiv = pQuery->GetText(column++);
                    metadata.back().szCustomName = pQuery->GetText(column++);
                }
                metadata.sort([](const TRiverMetadata& a, const TRiverMetadata& b) {
                    return a.iDatabaseID < b.iDatabaseID;
                });
                uint count = 0;
                count = rivers.GetNumRivers();
                static_cast<void>(count);
                for (auto& data : metadata) {
                    auto* river = rivers.AppendRiver();
                    data.iRiverID = river->GetID();
                    river->SetType(
                        Types::GetIndex(static_cast<NamedRiverTypes>(Utilities::MakeHash(data.szType.c_str()))));
                    if (river->GetType() != NamedRiverTypes(-1) && !data.szDiscoveringCiv.IsEmpty()) {
                        river->SetDiscoveringCiv(
                            static_cast<CivilizationTypes>(Utilities::MakeHash(data.szDiscoveringCiv.c_str())));
                        if (Types::GetIndex(river->GetDiscoveringCiv()) == CivilizationTypes(-1))
                            river->SetDiscoveringCiv(CivilizationTypes(0));
                    }
                    river->SetCustomName(data.szCustomName);
                }
            }
        }
        if (SerializationDatabase::TableExists(pkDatabase, "NamedRiverPlot")) {
            Database::QueryPtr pQuery(
                pkDatabase->Query("SELECT ID, PlotIndex, Edge from NamedRiverPlot", -1));
            if (pQuery) {
                while (pQuery->Step()) {
                    const int river = findRiver(pQuery->GetInt(0), metadata);
                    const int index = pQuery->GetInt(1);
                    const PlotCoord location = pkMap->GetPlotXY(index);
                    if (!pkMap->IsPlot(location)) continue;
                    const int edge = pQuery->GetInt(2);
                    if (static_cast<uint>(edge) < 6)
                        rivers.AddRiverEdge(location,
                                            pkMap->GetAdjacentPlotLocation(location, static_cast<DirectionTypes>(edge)),
                                            river);
                }
            }
        }
    }
    return true;
}

// Linux XP2 RVA 0x2d65ec0
bool ReadStartPositions(IDatabasePtr pkDatabase, GameCore::Map::Instance* pkMap) {
    auto& positions = pkMap->GetStartPositioner();
    const auto getType = [](const char* type) {
        int startType = 0;
        if (type) {
            if (Platform::_stricmp(type, "PLAYER") == 0)
                startType = 1;
            else if (Platform::_stricmp(type, "LEADER") == 0)
                startType = 2;
            else if (Platform::_stricmp(type, "CIV") == 0 || Platform::_stricmp(type, "CIVILIZATION") == 0)
                startType = 3;
            else if (Platform::_stricmp(type, "RANDOM_MAJOR") == 0)
                startType = 4;
            else if (Platform::_stricmp(type, "RANDOM_MINOR") == 0)
                startType = 5;
        }
        return startType;
    };
    const auto apply = [&positions, getType](Database::IDatabaseQuery1* pQuery) {
        const int plot = pQuery->GetInt(0);
        const int type = pQuery->ColumnType(1) == Database::ColumnTypes::COLTYPE_INT ? pQuery->GetInt(1)
                                                                                      : getType(pQuery->GetText(1));
        switch (type) {
        case 0:
            positions.ClearStartPosition(plot);
            break;
        case 1: {
            const auto player = Player::Serializer::SerializedIDToPlayerID(pQuery->GetInt(2));
            positions.SetStartPosition(plot, player);
            break;
        }
        case 2: {
            const auto leader = Types::GetIndex(static_cast<LeaderTypes>(Utilities::MakeHash(pQuery->GetText(2))));
            WorldBuilder::Manager::GetInstance().IsActive();
            if (leader != LeaderTypes(-1)) positions.SetStartPosition(plot, leader);
            break;
        }
        case 3: {
            const auto civilization =
                Types::GetIndex(static_cast<CivilizationTypes>(Utilities::MakeHash(pQuery->GetText(2))));
            WorldBuilder::Manager::GetInstance().IsActive();
            if (civilization != CivilizationTypes(-1)) positions.SetStartPosition(plot, civilization);
            break;
        }
        case 4:
            positions.SetStartPosition(plot, GameCore::Map::StartPosInfo::RandomMajor());
            break;
        case 5:
            positions.SetStartPosition(plot, GameCore::Map::StartPosInfo::RandomMinor());
            break;
        }
    };
    if (SerializationDatabase::TableExists(pkDatabase, "StartPositions")) {
        Database::QueryPtr pQuery(pkDatabase->Query("SELECT Plot, Type, Value from StartPositions", -1));
        if (pQuery) {
            while (pQuery->Step()) apply(pQuery.get());
        }
    } else {
        const auto* config = Context::Globals::GetConfiguration();
        for (int i = 0; i < 64; ++i) {
            const auto& player = config->GetPlayerConfiguration(i);
            if (!player.IsParticipant()) continue;
            const auto location = player.GetStartingPosition();
            if (pkMap->IsPlot(location))
                positions.SetStartPosition(pkMap->GetPlotIndex(location), static_cast<PlayerTypes>(i));
        }
    }
    if (!WorldBuilder::Manager::GetInstance().IsActive()) {
        auto* context = Context::Globals::GetContext();
        if (!context) return true;
        const auto* config = Context::Globals::GetConfiguration();
        if (config) {
            Path::FixedBuffer script;
            config->GetMapConfiguration().GetScript(script.GetBufferWriter(), script.GetBufferSize());
            ::String::Buffer<260, ::String::UTF8> name;
            name.TranslateFrom<::String::WIDE_CHAR>(script.c_str());
            if (auto* database = context->GetConfigurationDatabase()) {
                Database::QueryPtr pQuery(
                    database->Query("SELECT Plot, Type, Value from MapStartPositions where Map = ?", -1));
                if (pQuery) {
                    pQuery->BindText(1, name.c_str(), -1);
                    while (pQuery->Step()) apply(pQuery.get());
                }
            }
            if (auto* database = context->GetGameplayDatabase()) {
                Database::QueryPtr pQuery(
                    database->Query("SELECT Plot, Type, Value from MapStartPositions where Map = ?", -1));
                if (pQuery) {
                    pQuery->BindText(1, name.c_str(), -1);
                    while (pQuery->Step()) apply(pQuery.get());
                }
            }
        }
    }
    return true;
}

// Linux XP2 RVA 0x2d66480
bool Serializer::ReadRequiredConfiguration(
    GameCore::WorldBuilder::IDatabasePtr pkDatabase,
    GameCore::Configuration::Game::Instance& kConfig) {
    return ReadMapConfiguration(pkDatabase, kConfig);
}

// Linux XP2 RVA 0x2d66400
bool Serializer::Read(IDatabasePtr pkDatabase) {
    auto* map = Context::Globals::EditMap();
    const bool result = ReadMap(pkDatabase, map);
    ReadPlots(pkDatabase, map);
    ReadStartPositions(pkDatabase, map);
    if (result) {
        GameCore::Map::River::Manager::Edit().OnPostWorldBuilderMapLoad();
        map->GetTerrainBuilder().AnalyzeChokepoints();
        map->GetCityPlots().RestoreValidDomainData();
    }
    return result;
}

// Linux XP2 RVA 0x2d66490
void Serializer::ReadCityOwnership(IDatabasePtr pkDatabase) {
    auto* map = Context::Globals::EditMap();
    Database::QueryPtr pQuery(pkDatabase->Query("SELECT ID, CityOwner, CityWorking from PlotOwners", -1));
    if (pQuery) {
        while (pQuery->Step()) {
            const int index = pQuery->GetInt(0);
            auto* plot = map->EditPlot(index);
            if (!plot) continue;
            const auto owner = map->GetCities().GetCity(pQuery->GetInt(1));
            if (owner.IsValid() && owner.GetPlayer() == plot->GetOwner())
                map->GetCityPlots().SetPurchasedByCity(plot->GetLocation(), owner.GetPlayer(), owner.GetID());
            const auto working = map->GetCities().GetCity(pQuery->GetInt(2));
            if (working.IsValid() && working.GetPlayer() == owner.GetPlayer())
                plot->EditCityAttributes().SetWorkingCity(working.GetID());
        }
    }
}

// Linux XP2 RVA 0x2d66650
void Serializer::ReadCityDependentAttributes(IDatabasePtr pkDatabase) {
    const auto* config = Context::Globals::GetConfiguration();
    auto* map = Context::Globals::EditMap();
    const auto* keys = config->GetGameValues().GetManager();
    const bool noBarbarians = config->GetGameValues().GetVariant(keys->CreateKey("GAME_NO_BARBARIANS"));
    const bool noGoodyHuts = config->GetGameValues().GetVariant(keys->CreateKey("GAME_NO_GOODY_HUTS"));
    const auto barbarianCamp = static_cast<ImprovementTypes>(Utilities::MakeHash("IMPROVEMENT_BARBARIAN_CAMP"));
    const auto goodyHut = static_cast<ImprovementTypes>(Utilities::MakeHash("IMPROVEMENT_GOODY_HUT"));
    {
        Database::QueryPtr pQuery(
            pkDatabase->Query("SELECT ID, ImprovementType, ImprovementOwner from PlotImprovements", -1));
        if (pQuery) {
            auto& improvements = map->GetImprovementBuilder();
            while (pQuery->Step()) {
                const int index = pQuery->GetInt(0);
                auto* plot = map->EditPlot(index);
                if (!plot) continue;
                const char* typeName = pQuery->GetText(1);
                const auto hash = static_cast<ImprovementTypes>(Utilities::MakeHash(typeName));
                const bool blockedCamp = noBarbarians && hash == barbarianCamp;
                if (noGoodyHuts && hash == goodyHut) continue;
                if (hash == ImprovementTypes(0) || blockedCamp) continue;
                const ImprovementTypes type = Types::GetIndex(hash);
                if (type == ImprovementTypes(-1)) continue;
                const int owner = pQuery->GetInt(2);
                PlayerTypes player;
                if (owner != -1) player = Player::Serializer::SerializedIDToPlayerID(owner);
                else player = PlayerTypes(-1);
                improvements.SetImprovementType(plot, type, player, DirectionTypes(-1), false);
            }
        }
    }
    {
        Database::QueryPtr pQuery(
            pkDatabase->Query("SELECT ID, RouteType, RouteEra, IsRoutePillaged from PlotRoutes", -1));
        if (pQuery) {
            auto& routes = map->GetRouteBuilder();
            while (pQuery->Step()) {
                const int index = pQuery->GetInt(0);
                auto* plot = map->EditPlot(index);
                if (!plot) continue;
                routes.SetRouteType(plot,
                                    Types::GetIndex(static_cast<RouteTypes>(Utilities::MakeHash(pQuery->GetText(1)))),
                                    PlayerTypes(-1));
                int i = 2;
                const EraTypes era = Types::GetIndex(static_cast<EraTypes>(Utilities::MakeHash(pQuery->GetText(i++))));
                static_cast<void>(era);
                routes.SetRoutePillaged(plot, pQuery->GetBool(3));
            }
        }
    }
}

// Linux XP2 RVA 0x2d663a0
bool Serializer::Write(GameCore::WorldBuilder::IDatabasePtr pkDatabase) {
    auto& instance = GameCore::WorldBuilder::Manager::GetInstance();
    auto* map = GameCore::Context::Globals::GetMap();
    GameCore::WorldBuilder::Map::WriteMap(pkDatabase, map);
    GameCore::WorldBuilder::Map::WritePlots(pkDatabase, map);
    if (instance.IsAdvancedMode()) return GameCore::WorldBuilder::Map::WriteStartPositions(pkDatabase, map);
    return true;
}

// Linux XP2 RVA 0x2d66470
bool Serializer::ReadConfiguration(
    GameCore::WorldBuilder::IDatabasePtr pkDatabase,
    GameCore::Configuration::Game::Instance& kConfig) {
    return ReadMapConfiguration(pkDatabase, kConfig);
}

} // namespace GameCore::WorldBuilder::Map
