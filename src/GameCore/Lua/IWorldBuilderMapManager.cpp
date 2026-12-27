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
