#include "GameCore/Lua/ICityBuildQueue.hpp"
#include "GameCore/City/BuildQueue.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedInstance.inl"
#include "GameCore/Lua/Utility/Functions.hpp"
#include "GameCore/PlotCoord.hpp"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2ca30a0
const char * ICityBuildQueue::GetTypeName() { return "CityBuildQueue"; }

// Linux XP2 RVA 0x2ca3c00
void ICityBuildQueue::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x2ca30c0
void ICityBuildQueue::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lGetTurnsLeft, 0, "lGetTurnsLeft", 0);
    lua_setfield(L, t, "GetTurnsLeft");
    hks_pushnamedcclosure(L, lCanProduce, 0, "lCanProduce", 0);
    lua_setfield(L, t, "CanProduce");
    hks_pushnamedcclosure(L, lGetAvailableProductionTypes, 0, "lGetAvailableProductionTypes", 0);
    lua_setfield(L, t, "GetAvailableProductionTypes");
    hks_pushnamedcclosure(L, lHasProductionProgress, 0, "lHasProductionProgress", 0);
    lua_setfield(L, t, "HasProductionProgress");
    hks_pushnamedcclosure(L, lHasBuildingProductionProgress, 0, "lHasBuildingProductionProgress", 0);
    lua_setfield(L, t, "HasBuildingProductionProgress");
    hks_pushnamedcclosure(L, lHasDistrictProductionProgress, 0, "lHasDistrictProductionProgress", 0);
    lua_setfield(L, t, "HasDistrictProductionProgress");
    hks_pushnamedcclosure(L, lHasBeenPlaced, 0, "lHasBeenPlaced", 0);
    lua_setfield(L, t, "HasBeenPlaced");
    hks_pushnamedcclosure(L, lHasBuildingBeenPlaced, 0, "lHasBuildingBeenPlaced", 0);
    lua_setfield(L, t, "HasBuildingBeenPlaced");
    hks_pushnamedcclosure(L, lHasDistrictBeenPlaced, 0, "lHasDistrictBeenPlaced", 0);
    lua_setfield(L, t, "HasDistrictBeenPlaced");
    hks_pushnamedcclosure(L, lCreateBuilding, 0, "lCreateBuilding", 0);
    lua_setfield(L, t, "CreateBuilding");
    hks_pushnamedcclosure(L, lCreateIncompleteBuilding, 0, "lCreateIncompleteBuilding", 0);
    lua_setfield(L, t, "CreateIncompleteBuilding");
    hks_pushnamedcclosure(L, lCreateDistrict, 0, "lCreateDistrict", 0);
    lua_setfield(L, t, "CreateDistrict");
    hks_pushnamedcclosure(L, lCreateIncompleteDistrict, 0, "lCreateIncompleteDistrict", 0);
    lua_setfield(L, t, "CreateIncompleteDistrict");
    hks_pushnamedcclosure(L, lRemoveBuilding, 0, "lRemoveBuilding", 0);
    lua_setfield(L, t, "RemoveBuilding");
    hks_pushnamedcclosure(L, lRemoveDistrict, 0, "lRemoveDistrict", 0);
    lua_setfield(L, t, "RemoveDistrict");
    hks_pushnamedcclosure(L, lCurrentlyBuilding, 0, "lCurrentlyBuilding", 0);
    lua_setfield(L, t, "CurrentlyBuilding");
    hks_pushnamedcclosure(L, lAddProgress, 0, "lAddProgress", 0);
    lua_setfield(L, t, "AddProgress");
    hks_pushnamedcclosure(L, lFinishProgress, 0, "lFinishProgress", 0);
    lua_setfield(L, t, "FinishProgress");
    hks_pushnamedcclosure(L, lCheckActiveProduction, 0, "lCheckActiveProduction", 0);
    lua_setfield(L, t, "CheckActiveProduction");
}

// Linux XP2 RVA 0x2ca3880
int32 ICityBuildQueue::lCreateDistrict(lua_State* L) {
    auto* queue = GetInstance(L, 1, true);
    const auto district = DistrictTypes(lua_tointeger(L, 2));
    PlotCoord location;
    Utility::GetPlotLocation(L, &location, 3, 0, nullptr);
    lua_pushboolean(L, queue->CreateDistrict(district, location, 100));
    return 1;
}

} // namespace GameCore::Lua
