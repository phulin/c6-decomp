#include "GameCore/Cache/Lua/ICityBuildQueue.hpp"
#include "Platform/Memory.hpp"
#include "GameCore/Cache/City/BuildQueue.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.inl"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x2773e30
const char * ICityBuildQueue::GetTypeName() { return "CacheCityBuildQueue"; }

// Linux XP2 RVA 0x2773f20
void ICityBuildQueue::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x2773eb0
void ICityBuildQueue::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_ICityBuildQueue.cpp",
            27, 51, 0) ICityBuildQueue());
    }
}

// Linux XP2 RVA 0x2773f30
void ICityBuildQueue::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lGetCity, 0, "lGetCity", 0);
    lua_setfield(L, t, "GetCity");
    hks_pushnamedcclosure(L, lGetProductionYield, 0, "lGetProductionYield", 0);
    lua_setfield(L, t, "GetProductionYield");
    hks_pushnamedcclosure(L, lGetPreviousProductionTypeHash, 0, "lGetPreviousProductionTypeHash", 0);
    lua_setfield(L, t, "GetPreviousProductionTypeHash");
    hks_pushnamedcclosure(L, lGetCurrentProductionTypeHash, 0, "lGetCurrentProductionTypeHash", 0);
    lua_setfield(L, t, "GetCurrentProductionTypeHash");
    hks_pushnamedcclosure(L, lCanProduce, 0, "lCanProduce", 0);
    lua_setfield(L, t, "CanProduce");
    hks_pushnamedcclosure(L, lGetTurnsLeft, 0, "lGetTurnsLeft", 0);
    lua_setfield(L, t, "GetTurnsLeft");
    hks_pushnamedcclosure(L, lHasProductionProgress, 0, "lHasProductionProgress", 0);
    lua_setfield(L, t, "HasProductionProgress");
    hks_pushnamedcclosure(L, lHasBeenPlaced, 0, "lHasBeenPlaced", 0);
    lua_setfield(L, t, "HasBeenPlaced");
    hks_pushnamedcclosure(L, lGetConstructionsAtLocation, 0, "lGetConstructionsAtLocation", 0);
    lua_setfield(L, t, "GetConstructionsAtLocation");
    hks_pushnamedcclosure(L, lGetConstructionPlot, 0, "lGetConstructionPlot", 0);
    lua_setfield(L, t, "GetConstructionPlot");
    hks_pushnamedcclosure(L, lGetNumEntriesOfProductionTypeHash, 0, "lGetNumEntriesOfProductionTypeHash", 0);
    lua_setfield(L, t, "GetNumEntriesOfProductionTypeHash");
    hks_pushnamedcclosure(L, lGetUnitProgress, 0, "lGetUnitProgress", 0);
    lua_setfield(L, t, "GetUnitProgress");
    hks_pushnamedcclosure(L, lGetBuildingProgress, 0, "lGetBuildingProgress", 0);
    lua_setfield(L, t, "GetBuildingProgress");
    hks_pushnamedcclosure(L, lGetDistrictProgress, 0, "lGetDistrictProgress", 0);
    lua_setfield(L, t, "GetDistrictProgress");
    hks_pushnamedcclosure(L, lGetProjectProgress, 0, "lGetProjectProgress", 0);
    lua_setfield(L, t, "GetProjectProgress");
    hks_pushnamedcclosure(L, lGetUnitCost, 0, "lGetUnitCost", 0);
    lua_setfield(L, t, "GetUnitCost");
    hks_pushnamedcclosure(L, lGetUnitCorpsCost, 0, "lGetUnitCorpsCost", 0);
    lua_setfield(L, t, "GetUnitCorpsCost");
    hks_pushnamedcclosure(L, lGetUnitArmyCost, 0, "lGetUnitArmyCost", 0);
    lua_setfield(L, t, "GetUnitArmyCost");
    hks_pushnamedcclosure(L, lGetBuildingCost, 0, "lGetBuildingCost", 0);
    lua_setfield(L, t, "GetBuildingCost");
    hks_pushnamedcclosure(L, lGetDistrictCost, 0, "lGetDistrictCost", 0);
    lua_setfield(L, t, "GetDistrictCost");
    hks_pushnamedcclosure(L, lGetProjectCost, 0, "lGetProjectCost", 0);
    lua_setfield(L, t, "GetProjectCost");
    hks_pushnamedcclosure(L, lGetCurrentProductionTypeModifier, 0, "lGetCurrentProductionTypeModifier", 0);
    lua_setfield(L, t, "GetCurrentProductionTypeModifier");
    hks_pushnamedcclosure(L, lGetSize, 0, "lGetSize", 0);
    lua_setfield(L, t, "GetSize");
    hks_pushnamedcclosure(L, lGetAt, 0, "lGetAt", 0);
    lua_setfield(L, t, "GetAt");
}

} // namespace GameCore::Cache::Lua
