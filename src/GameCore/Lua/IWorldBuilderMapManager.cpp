#include "GameCore/PlotCoordDefault.inl"
#include "GameCore/PlotCoordXY.inl"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Functions.hpp"
#include "GameCore/Cache/Lua/Utility/Functions.hpp"
#include "GameCore/Lua/Utility/Functions.hpp"
#include "GameCore/Map/Functions.hpp"
#include "GameCore/ImprovementTypes.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/ResourceTypes.hpp"
#include "GameCore/FeatureTypes.hpp"
#include "GameCore/WorldBuilder/Map/Functions.hpp"
#include "auto/GameCore/Map/Terrain/Manager.inl"
#include "GameCore/Map/PlotIndex.inl"
#include "GameCore/Map/IInstance.inl"
#include "GameCore/Map/Terrain/Manager.hpp"
#include "GameCore/CoastalLowlandTypes.hpp"
#include "GameCore/ContinentTypes.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Map/Plot/Instance.inl"
#include "GameCore/TerrainTypes.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Map/Resource/Builder.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/Lua/IWorldBuilderMapManager.hpp"
#include "GameCore/WorldBuilder/Map/Manager.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedInstance.inl"
#include "au/GameCore/Lua/IWorldBuilderMapManager.cpp.h"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2d42220
const char * IWorldBuilderMapManager::GetTypeName() { return "WorldBuilderMapManager"; }

// Linux XP2 RVA 0x2d450d0
void IWorldBuilderMapManager::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x2d42240
void IWorldBuilderMapManager::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lSetTerrainType, 0, "lSetTerrainType", 0);
    lua_setfield(L, t, "SetTerrainType");
    hks_pushnamedcclosure(L, lSetContinentType, 0, "lSetContinentType", 0);
    lua_setfield(L, t, "SetContinentType");
    hks_pushnamedcclosure(L, lSetFeatureType, 0, "lSetFeatureType", 0);
    lua_setfield(L, t, "SetFeatureType");
    hks_pushnamedcclosure(L, lSetResourceType, 0, "lSetResourceType", 0);
    lua_setfield(L, t, "SetResourceType");
    hks_pushnamedcclosure(L, lSetImprovementType, 0, "lSetImprovementType", 0);
    lua_setfield(L, t, "SetImprovementType");
    hks_pushnamedcclosure(L, lSetRouteType, 0, "lSetRouteType", 0);
    lua_setfield(L, t, "SetRouteType");
    hks_pushnamedcclosure(L, lEditRiver, 0, "lEditRiver", 0);
    lua_setfield(L, t, "EditRiver");
    hks_pushnamedcclosure(L, lDoesPlotBorderRiver, 0, "lDoesPlotBorderRiver", 0);
    lua_setfield(L, t, "DoesPlotBorderRiver");
    hks_pushnamedcclosure(L, lEditCliff, 0, "lEditCliff", 0);
    lua_setfield(L, t, "EditCliff");
    hks_pushnamedcclosure(L, lSetRevealed, 0, "lSetRevealed", 0);
    lua_setfield(L, t, "SetRevealed");
    hks_pushnamedcclosure(L, lSetAllRevealed, 0, "lSetAllRevealed", 0);
    lua_setfield(L, t, "SetAllRevealed");
    hks_pushnamedcclosure(L, lGetPlotValue, 0, "lGetPlotValue", 0);
    lua_setfield(L, t, "GetPlotValue");
    hks_pushnamedcclosure(L, lSetPlotValue, 0, "lSetPlotValue", 0);
    lua_setfield(L, t, "SetPlotValue");
    hks_pushnamedcclosure(L, lCanPlaceFeature, 0, "lCanPlaceFeature", 0);
    lua_setfield(L, t, "CanPlaceFeature");
    hks_pushnamedcclosure(L, lCanPlaceResource, 0, "lCanPlaceResource", 0);
    lua_setfield(L, t, "CanPlaceResource");
    hks_pushnamedcclosure(L, lCanPlaceImprovement, 0, "lCanPlaceImprovement", 0);
    lua_setfield(L, t, "CanPlaceImprovement");
    hks_pushnamedcclosure(L, lGetFeaturePlacementPlotList, 0, "lGetFeaturePlacementPlotList", 0);
    lua_setfield(L, t, "GetFeaturePlacementPlotList");
    hks_pushnamedcclosure(L, lIsImprovementPlaceable, 0, "lIsImprovementPlaceable", 0);
    lua_setfield(L, t, "IsImprovementPlaceable");
    hks_pushnamedcclosure(L, lIsWonderTooClose, 0, "lIsWonderTooClose", 0);
    lua_setfield(L, t, "IsWonderTooClose");
    hks_pushnamedcclosure(L, lGetContinentPlots, 0, "lGetContinentPlots", 0);
    lua_setfield(L, t, "GetContinentPlots");
    hks_pushnamedcclosure(L, lGetDimensionsFromTiled, 0, "lGetDimensionsFromTiled", 0);
    lua_setfield(L, t, "GetDimensionsFromTiled");
    hks_pushnamedcclosure(L, lLoadPlotsFromTiled, 0, "lLoadPlotsFromTiled", 0);
    lua_setfield(L, t, "LoadPlotsFromTiled");
    hks_pushnamedcclosure(L, lSetImprovementPillaged, 0, "lSetImprovementPillaged", 0);
    lua_setfield(L, t, "SetImprovementPillaged");
    hks_pushnamedcclosure(L, lSetCoastalLowland, 0, "lSetCoastalLowland", 0);
    lua_setfield(L, t, "SetCoastalLowland");
}

} // namespace GameCore::Lua

namespace GameCore::Lua {

} // namespace GameCore::Lua

namespace GameCore::Lua {

// Linux XP2 RVA 0x2d43470
int32 IWorldBuilderMapManager::lCanPlaceImprovement(lua_State * L) {
    bool result;
    int result2;
    GetInstance(L, 1, true);
    if (lua_gettop(L) >= 4) {
        GameCore::PlotCoord plotCoord;
        int intValue;
        if (GameCore::Cache::Lua::Utility::GetPlotLocation(L, &plotCoord, 2, 3, &intValue)) {
            const auto numberOrHash = GameCore::Lua::Utility::GetNumberOrHash(L, intValue);
            const auto value = lua_gettop(L);
            const auto value2 = lua_gettop(L);
            auto& instance = GameCore::Map::GetInstance();
            auto& improvementBuilder = GameCore::Map::EditInstance().GetImprovementBuilder();
            result = improvementBuilder.CanHaveImprovement(instance.GetPlot(plotCoord), static_cast<GameCore::ImprovementTypes>(numberOrHash), static_cast<GameCore::PlayerTypes>((value > intValue ? lua_tointeger(L, intValue + 1) : -1)), (value2 < (intValue + 2) ? 0 : lua_toboolean(L, intValue + 2)));
        } else {
            result = false;
        }
        result2 = result;
    } else {
        result2 = 0;
    }
    lua_pushboolean(L, result2);
    return 1;
}

// Linux XP2 RVA 0x2d43380
int32 IWorldBuilderMapManager::lCanPlaceResource(lua_State * L) {
    bool result;
    int result2;
    GetInstance(L, 1, true);
    if (lua_gettop(L) >= 3) {
        GameCore::PlotCoord plotCoord;
        const auto value = lua_gettop(L);
        int intValue;
        if (GameCore::Cache::Lua::Utility::GetPlotLocation(L, &plotCoord, 2, 2 - (value == 3), &intValue)) {
            const auto numberOrHash = GameCore::Lua::Utility::GetNumberOrHash(L, intValue);
            const auto value2 = lua_gettop(L);
            auto& instance = GameCore::Map::GetInstance();
            auto& resourceBuilder = instance.GetResourceBuilder();
            result = resourceBuilder.CanHaveResource(instance.GetPlot(plotCoord), static_cast<GameCore::ResourceTypes>(numberOrHash), (value2 > intValue ? lua_toboolean(L, intValue + 1) : 0));
        } else {
            result = false;
        }
        result2 = result;
    } else {
        result2 = 0;
    }
    lua_pushboolean(L, result2);
    return 1;
}

// Linux XP2 RVA 0x2d43800
int32 IWorldBuilderMapManager::lIsWonderTooClose(lua_State * L) {
    int result;
    int result2;
    GetInstance(L, 1, true);
    if (lua_gettop(L) >= 3) {
        GameCore::PlotCoord plotCoord;
        int intValue;
        if (GameCore::Cache::Lua::Utility::GetPlotLocation(L, &plotCoord, 2, 1, &intValue)) {
            const auto numberOrHash = GameCore::Lua::Utility::GetNumberOrHash(L, intValue);
            auto& instance = GameCore::Map::EditInstance();
            auto* plot = instance.EditPlot(plotCoord);
            result = plot && !GameCore::Map::EditInstance().GetTerrainBuilder().NaturalWonderDistanceCheck(plot, static_cast<GameCore::FeatureTypes>(numberOrHash));
        } else {
            result = 0;
        }
        result2 = result;
    } else {
        result2 = 0;
    }
    lua_pushboolean(L, result2);
    return 1;
}

// Linux XP2 RVA 0x2d42f30
int32 IWorldBuilderMapManager::lSetAllRevealed(lua_State * L) {
    GetInstance(L, 1, true);
    lua_pushboolean(L, lua_gettop(L) >= 3 && GameCore::WorldBuilder::Map::Manager::GetInstance().SetAllRevealed(lua_toboolean(L, 2), static_cast<GameCore::PlayerTypes>(lua_tointeger(L, 3))));
    return 1;
}

// Linux XP2 RVA 0x2d45000
int32 IWorldBuilderMapManager::lSetCoastalLowland(lua_State * L) {
    GetInstance(L, 1, true);
    if (lua_gettop(L) >= 2) {
        GameCore::PlotCoord plotCoord;
        const auto value = lua_gettop(L);
        int intValue;
        if (GameCore::Cache::Lua::Utility::GetPlotLocation(L, &plotCoord, 2, 2 - (value == 3), &intValue) && lua_gettop(L) >= intValue) {
            const auto numberOrHash = GameCore::Lua::Utility::GetNumberOrHash(L, intValue);
            auto& coastalLowlands = GameCore::Map::Terrain::Manager::Edit().EditCoastalLowlands();
            auto& instance = GameCore::Map::GetInstance();
            coastalLowlands.AddCoastalLowland(instance.GetPlotIndex(plotCoord), static_cast<GameCore::CoastalLowlandTypes>(numberOrHash));
        }
    }
    lua_pushboolean(L, 0);
    return 1;
}

// Linux XP2 RVA 0x2d42790
int32 IWorldBuilderMapManager::lSetContinentType(lua_State * L) {
    int result;
    GetInstance(L, 1, true);
    if (lua_gettop(L) >= 2) {
        GameCore::PlotCoord plotCoord;
        int intValue;
        result = GameCore::Cache::Lua::Utility::GetPlotLocation(L, &plotCoord, 2, 1, &intValue) && GameCore::WorldBuilder::Map::Manager::GetInstance().SetContinent(static_cast<GameCore::ContinentTypes>(GameCore::Lua::Utility::GetNumberOrHash(L, intValue)), plotCoord);
    } else {
        result = 0;
    }
    lua_pushboolean(L, result);
    return 1;
}

// Linux XP2 RVA 0x2d42960
int32 IWorldBuilderMapManager::lSetResourceType(lua_State * L) {
    bool result;
    int result2;
    GetInstance(L, 1, true);
    if (lua_gettop(L) >= 3) {
        GameCore::PlotCoord plotCoord;
        const auto value = lua_gettop(L);
        int intValue;
        if (GameCore::Cache::Lua::Utility::GetPlotLocation(L, &plotCoord, 2, 2 - (value == 3), &intValue)) {
            const auto numberOrHash = GameCore::Lua::Utility::GetNumberOrHash(L, intValue);
            const auto value2 = lua_gettop(L);
            auto& instance = GameCore::WorldBuilder::Map::Manager::GetInstance();
            result = instance.SetResource(static_cast<GameCore::ResourceTypes>(numberOrHash), (value2 > intValue ? lua_tointeger(L, intValue + 1) : -1), plotCoord);
        } else {
            result = false;
        }
        result2 = result;
    } else {
        result2 = 0;
    }
    lua_pushboolean(L, result2);
    return 1;
}

} // namespace GameCore::Lua
