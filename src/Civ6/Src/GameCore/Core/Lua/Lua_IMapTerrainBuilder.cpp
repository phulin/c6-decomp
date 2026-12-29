#include "Civ6/Src/GameCore/Core/Lua/Lua_IMapTerrainBuilder.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Continent.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Map.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/Core/Lua/Lua_IMapPlot.h"
#include "Reconstruction/inc/GameCore/Lua/Utility/Functions.hpp"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Map_Generator.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstance.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "CivTech/Libs/Lua/Lua_Types.parts/Table.inl"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedInstance.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Terrain_Manager.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/MapChanges.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/Shared/Reflection_BaseInstance.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.inl"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.parts/CoreComponentContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Parameters.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Configuration.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EngineUtilityAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Logging.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EditGame.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/ScriptSystem.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Continent.parts/Continent.inl"
#include "Reconstruction/src/GameCore/Definition/DefinitionCollectionWithTypeIndexIterators.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.parts/DroughtID.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/ClimateDataModel.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/Drought.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/ManagerResourceModel.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/OneOff.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/ResourceModel.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Civ6/Src/GameCore/Shared/Lua_StaticInstance.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.parts/Volcano.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.parts/Functions.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstanceIsPlot.inl"
#include "Reconstruction/src/GameCore/Map/PlotIndex.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstancePlotXY.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/ContinentAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/GeographyAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/FeatureAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/LandmassAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/RiverAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/ImprovementOwner.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/TerrainAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/UnitCount.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/RouteType.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Sparse_Plot_Vector.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Terrain_Manager.parts/CoastalLowlandDataHandler.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.parts/UnitContainer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.parts/OneOffID.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "Civ6/Src/GameCore/Shared/Random.inl"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_BlockAllocator.parts/BlockAllocator.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Globals.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Continent.parts/Continent.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.parts/PropertyManagerAccessor.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Map.parts/Map.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.parts/DroughtID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/AtmosphereModel.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/ClimateData.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/ClimateDataHandler.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/ClimateDataModel.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/Drought.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/DroughtModel.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/OneOff.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/OneOffModel.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/ResourceModel.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/SeaLevelModel.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/Storm.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/StormModel.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.parts/Eruption.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.parts/Ice.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.parts/Manager.auto.inl"
#include "Reconstruction/auto/GameCore/Map/Functions.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.parts/IRiverDataModel.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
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
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.parts/Instance.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.h"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Terrain_Manager.parts/CoastalLowlandDataHandler.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Terrain_Manager.parts/CoastalLowlandDataModel.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Terrain_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.parts/StormID.auto.inl"
#include "CivTech/Libs/Lua/Lua_Types.h"
#include "Civ6/Src/GameCore/Core/Lua/Lua_IMapTerrainBuilder.inl"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2ccd730
void IMapTerrainBuilder::RegisterMembers(lua_State * L) {
    RegisterMethod(L, lSetTerrainType, "SetTerrainType");
    RegisterMethod(L, lSetFeatureType, "SetFeatureType");
    RegisterMethod(L, lSetMultiPlotFeatureType, "SetMultiPlotFeatureType");
    RegisterMethod(L, lCanHaveFeature, "CanHaveFeature");
    RegisterMethod(L, lGetFeaturePlacementPlotList, "GetFeaturePlacementPlotList");
    RegisterMethod(L, lGetAdjacentFeatureCount, "GetAdjacentFeatureCount");
    RegisterMethod(L, lGetInlandCorner, "GetInlandCorner");
    RegisterMethod(L, lSetNEOfRiver, "SetNEOfRiver");
    RegisterMethod(L, lSetWOfRiver, "SetWOfRiver");
    RegisterMethod(L, lSetNWOfRiver, "SetNWOfRiver");
    RegisterMethod(L, lSetNEOfCliff, "SetNEOfCliff");
    RegisterMethod(L, lSetWOfCliff, "SetWOfCliff");
    RegisterMethod(L, lSetNWOfCliff, "SetNWOfCliff");
    RegisterMethod(L, lSetContinentType, "SetContinentType");
    RegisterMethod(L, lGetRandomNumber, "GetRandomNumber");
    RegisterMethod(L, lGetFractalFlags, "GetFractalFlags");
    RegisterMethod(L, lAnalyzeChokepoints, "AnalyzeChokepoints");
    RegisterMethod(L, lStampContinents, "StampContinents");
    RegisterMethod(L, lAddCoastalLowland, "AddCoastalLowland");
    RegisterMethod(L, lAddIce, "AddIce");
    RegisterMethod(L, lGenerateFloodplains, "GenerateFloodplains");
}

// Linux XP2 RVA 0x2cce190
int32 IMapTerrainBuilder::lSetNEOfCliff(lua_State* L) {
    auto* plot = IMapPlot::GetInstance(L, 1, true);
    const bool cliff = lua_toboolean(L, 2);
    Context::Globals::EditMap()->GetTerrainBuilder().SetNEOfCliff(plot, cliff);
    return 0;
}

// Linux XP2 RVA 0x2cce1e0
int32 IMapTerrainBuilder::lSetWOfCliff(lua_State* L) {
    auto* plot = IMapPlot::GetInstance(L, 1, true);
    const bool cliff = lua_toboolean(L, 2);
    Context::Globals::EditMap()->GetTerrainBuilder().SetWOfCliff(plot, cliff);
    return 0;
}

// Linux XP2 RVA 0x2cce230
int32 IMapTerrainBuilder::lSetNWOfCliff(lua_State* L) {
    auto* plot = IMapPlot::GetInstance(L, 1, true);
    const bool cliff = lua_toboolean(L, 2);
    Context::Globals::EditMap()->GetTerrainBuilder().SetNWOfCliff(plot, cliff);
    return 0;
}

// Linux XP2 RVA 0x2cce3b0
int32 IMapTerrainBuilder::lAnalyzeChokepoints(lua_State* L) {
    Context::Globals::EditMap()->GetTerrainBuilder().AnalyzeChokepoints();
    return 0;
}

// Linux XP2 RVA 0x2cce3d0
int32 IMapTerrainBuilder::lStampContinents(lua_State* L) {
    Context::Globals::EditMap()->GetTerrainBuilder().StampContinents();
    return 0;
}

// Linux XP2 RVA 0x2ccde10
int32 IMapTerrainBuilder::lGetInlandCorner(lua_State* L) {
    const auto* plot = IMapPlot::GetInstance(L, 1, true);
    const auto* corner = Context::Globals::EditMap()->GetTerrainBuilder().GetInlandCorner(plot);
    IMapPlot::Push(L, const_cast<Map::Plot::Instance*>(corner));
    return 1;
}

// Linux XP2 RVA 0x2cce280
int32 IMapTerrainBuilder::lSetContinentType(lua_State* L) {
    auto* plot = IMapPlot::GetInstance(L, 1, true);
    const auto type = ContinentTypes(luaL_checkinteger(L, 2));
    Context::Globals::EditMap()->GetTerrainBuilder().SetContinentType(plot, type);
    return 0;
}

// Linux XP2 RVA 0x2cce320
int32 IMapTerrainBuilder::lGetFractalFlags(lua_State* L) {
    const int flags = Context::Globals::GetMap()->GetTerrainBuilder().GetFractalFlags();
    lua_createtable(L, 0, 2);
    if (flags & 1) {
        lua_pushboolean(L, true);
        lua_setfield(L, -2, "FRAC_WRAP_X");
    }
    if (flags & 2) {
        lua_pushboolean(L, true);
        lua_setfield(L, -2, "FRAC_WRAP_Y");
    }
    return 1;
}

// Linux XP2 RVA 0x2cce3f0
int32 IMapTerrainBuilder::lAddCoastalLowland(lua_State* L) {
    const int plot = luaL_checkinteger(L, 1);
    const auto type = CoastalLowlandTypes(luaL_checkinteger(L, 2));
    Map::Terrain::Manager::Edit().EditCoastalLowlands().AddCoastalLowland(plot, type);
    return 0;
}

// Linux XP2 RVA 0x2cce440
int32 IMapTerrainBuilder::lAddIce(lua_State* L) {
    const int plot = luaL_checkinteger(L, 1);
    const auto event = RandomEventTypes(luaL_checkinteger(L, 2));
    Map::Feature::Manager::Edit().AddIce(plot, event);
    return 0;
}

// Linux XP2 RVA 0x2cce480
int32 IMapTerrainBuilder::lGenerateFloodplains(lua_State* L) {
    const bool riversStartInland = lua_toboolean(L, 1);
    const int minimum = luaL_checkinteger(L, 2);
    const int maximum = luaL_checkinteger(L, 3);
    Map::River::Manager::Edit().GenerateFloodplains(riversStartInland, minimum, maximum, nullptr);
    return 0;
}

// Linux XP2 RVA 0x2ccd900
int32 IMapTerrainBuilder::lSetTerrainType(lua_State* L) {
    Map::Plot::Instance* plot;
    int nextParam;
    if (IMapPlot::EditPlotInstance(L, &plot, 1, 1, &nextParam)) {
        const auto terrain = TerrainTypes(luaL_checkinteger(L, nextParam));
        Context::Globals::EditMap()->GetTerrainBuilder().SetTerrainType(plot, terrain);
    }
    return 0;
}

// Linux XP2 RVA 0x2ccd960
int32 IMapTerrainBuilder::lSetFeatureType(lua_State* L) {
    auto* plot = IMapPlot::GetInstance(L, 1, true);
    const auto feature = FeatureTypes(luaL_checkinteger(L, 2));
    lua_pushboolean(L, Context::Globals::EditMap()->GetTerrainBuilder().SetFeatureType(
        plot, feature, DirectionTypes(-1)));
    return 1;
}

// Linux XP2 RVA 0x2ccd9c0
int32 IMapTerrainBuilder::lSetMultiPlotFeatureType(lua_State* L) {
    GameCore::Map::Terrain::PlotIndexArray plots;
    if (!lua_istable(L, 1)) {
        lua_pushboolean(L, false);
    } else {
        ::Lua::Table table(L, 1);
        auto it = table.begin();
        while (it != table.end()) {
            int plot = it->second;
            plots.push_back(plot);
            ++it;
        }

        const auto feature = FeatureTypes(luaL_checkinteger(L, 2));
        lua_pushboolean(L, Context::Globals::EditMap()->GetTerrainBuilder().SetMultiTiledFeatureType(
            plots, Map::Terrain::Builder::FeatureParam(feature)));
    }
    return 1;
}

// Linux XP2 RVA 0x2ccdb40
int32 IMapTerrainBuilder::lCanHaveFeature(lua_State* L) {
    auto* plot = IMapPlot::GetInstance(L, 1, true);
    Map::Terrain::Builder::FeatureParam feature(
        FeatureTypes(luaL_checkinteger(L, 2)), DirectionTypes(-1));
    Map::Terrain::Builder::FeatureCheckOptions options;
    if (!GetFeatureParameters(L, 3, feature, options)) {
        options.eCheckMultiTiled = !GameCore::luaL_optbool(L, 3, true);
    }
    lua_pushboolean(L, Context::Globals::GetMap()->GetTerrainBuilder().CanHaveFeature(
        plot, feature, options));
    return 1;
}

// Linux XP2 RVA 0x2ccdc10
int32 IMapTerrainBuilder::lGetFeaturePlacementPlotList(lua_State* L) {
    auto* plot = IMapPlot::GetInstance(L, 1, true);
    Map::Terrain::Builder::FeatureParam feature(
        FeatureTypes(luaL_checkinteger(L, 2)), DirectionTypes(-1));
    Map::Terrain::Builder::FeatureCheckOptions options;
    GetFeatureParameters(L, 3, feature, options);
    GameCore::Map::Terrain::PlotIndexArray plots;
    Map::Get().GetTerrainBuilder().GetFeaturePlacementPlotList(plot, feature, options, plots);
    const int size = plots.size();
    if (size > 0) {
        lua_createtable(L, size, 0);
        int index = 1;
        auto it = plots.begin();
        const auto end = plots.end();
        for (; it != end; ++it) {
            lua_pushinteger(L, *it);
            lua_rawseti(L, -2, index);
            ++index;
        }
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2ccdd40
int32 IMapTerrainBuilder::lGetAdjacentFeatureCount(lua_State* L) {
    lua_State* state = L;
    auto* plot = IMapPlot::GetInstance(L, 1, true);
    const auto feature = FeatureTypes(luaL_checkinteger(L, 2));
    int count = 0;
    if (plot) {
        const auto& map = Context::Globals::GetMap();
        for (int direction = 0; direction < 6; ++direction) {
            const auto location = plot->GetLocation();
            const auto* adjacent = map->GetAdjacentPlot(location, DirectionTypes(direction));
            if (adjacent && adjacent->GetFeatureType() != FeatureTypes(-1)) {
                if (feature == adjacent->GetFeatureType()) ++count;
            }
        }
    }
    lua_pushinteger(state, count);
    return 1;
}

// Linux XP2 RVA 0x2ccde60
int32 IMapTerrainBuilder::lSetNEOfRiver(lua_State* L) {
    auto* plot = IMapPlot::GetInstance(L, 1, true);
    const bool present = lua_toboolean(L, 2);
    const auto flow = FlowDirectionTypes(luaL_checkinteger(L, 3));
    Context::Globals::EditMap()->GetTerrainBuilder().SetNEOfRiver(plot, present, flow);
    if (present) {
        if (lua_gettop(L) >= 4) {
            const int river = luaL_checkinteger(L, 4);
            if (Map::River::Manager::Edit().AddRiver(river)) {
                Map::River::Manager::Edit().AddRiverEdge(
                    plot->GetIndex(), DirectionTypes(3), river);
            }
        }
    } else {
        const int river = Map::River::Manager::Edit().GetRiverIDAtEdge(
            plot->GetIndex(), DirectionTypes(3));
        if (river != -1) {
            Map::River::Manager::Edit().RemoveRiverEdge(
                plot->GetIndex(), DirectionTypes(3), river);
        }
    }
    return 0;
}

// Linux XP2 RVA 0x2ccdf70
int32 IMapTerrainBuilder::lSetWOfRiver(lua_State* L) {
    auto* plot = IMapPlot::GetInstance(L, 1, true);
    const bool present = lua_toboolean(L, 2);
    const auto flow = FlowDirectionTypes(luaL_checkinteger(L, 3));
    Context::Globals::EditMap()->GetTerrainBuilder().SetWOfRiver(plot, present, flow);
    if (present) {
        if (lua_gettop(L) >= 4) {
            const int river = luaL_checkinteger(L, 4);
            if (Map::River::Manager::Edit().AddRiver(river)) {
                Map::River::Manager::Edit().AddRiverEdge(
                    plot->GetIndex(), DirectionTypes(1), river);
            }
        }
    } else {
        const int river = Map::River::Manager::Edit().GetRiverIDAtEdge(
            plot->GetIndex(), DirectionTypes(1));
        if (river != -1) {
            Map::River::Manager::Edit().RemoveRiverEdge(
                plot->GetIndex(), DirectionTypes(1), river);
        }
    }
    return 0;
}

// Linux XP2 RVA 0x2cce080
int32 IMapTerrainBuilder::lSetNWOfRiver(lua_State* L) {
    auto* plot = IMapPlot::GetInstance(L, 1, true);
    const bool present = lua_toboolean(L, 2);
    const auto flow = FlowDirectionTypes(luaL_checkinteger(L, 3));
    Context::Globals::EditMap()->GetTerrainBuilder().SetNWOfRiver(plot, present, flow);
    if (present) {
        if (lua_gettop(L) >= 4) {
            const int river = luaL_checkinteger(L, 4);
            if (Map::River::Manager::Edit().AddRiver(river)) {
                Map::River::Manager::Edit().AddRiverEdge(
                    plot->GetIndex(), DirectionTypes(2), river);
            }
        }
    } else {
        const int river = Map::River::Manager::Edit().GetRiverIDAtEdge(
            plot->GetIndex(), DirectionTypes(2));
        if (river != -1) {
            Map::River::Manager::Edit().RemoveRiverEdge(
                plot->GetIndex(), DirectionTypes(2), river);
        }
    }
    return 0;
}

// Linux XP2 RVA 0x2cce2d0
int32 IMapTerrainBuilder::lGetRandomNumber(lua_State* L) {
    const int maximum = luaL_checkinteger(L, 1);
    const char* reason = luaL_checklstring(L, 2, nullptr);
    const auto value = Map::Generator::GetRandom().Get(maximum, reason);
    lua_pushinteger(L, value);
    return 1;
}

// Linux XP2 RVA 0x2cce4e0
bool IMapTerrainBuilder::GetFeatureParameters(
    lua_State* L, int nextParam, Map::Terrain::Builder::FeatureParam& feature,
    Map::Terrain::Builder::FeatureCheckOptions& options) {
    if (lua_gettop(L) < nextParam || !lua_istable(L, nextParam)) {
        return false;
    }
    bool flag;
    if (GameCore::Lua::Utility::GetTableValue(L, nextParam, "IgnoreExisting", flag)) {
        options.eIgnoreExistingFeature = flag;
    }
    if (GameCore::Lua::Utility::GetTableValue(L, nextParam, "CheckMultiTiled", flag)) {
        options.eCheckMultiTiled = flag;
    }
    if (GameCore::Lua::Utility::GetTableValue(L, nextParam, "DontCheckMultiTiled", flag)) {
        options.eCheckMultiTiled = !flag;
    }
    int value;
    if (GameCore::Lua::Utility::GetTableValue(L, nextParam, "Direction", value)) {
        feature.eDirection = DirectionTypes(value);
    }
    if (GameCore::Lua::Utility::GetTableNumberOrHashValue(L, nextParam, "Feature", value)) {
        feature.eFeature = FeatureTypes(value);
    }
    return true;
}

} // namespace GameCore::Lua
