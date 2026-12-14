#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.hpp"

namespace GameCore::Cache::Lua {

class ICityBuildQueue : public GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityBuildQueue, GameCore::Cache::City::BuildQueue> {
public:
    // Linux XP2 RVA 0x2773e30
    static const char* GetTypeName() { return "CacheCityBuildQueue"; }
    // XP2 declaration 0x2773eb0
    static void Register(lua_State * L);
    // Linux XP2 RVA 0x2773f20
    static void HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }
    // XP2 declaration 0x2773f30
    virtual void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x2774360
    static int32_t lGetCity(lua_State * L);
    // XP2 declaration 0x2774390
    static int32_t lGetProductionYield(lua_State * L);
    // XP2 declaration 0x27743c0
    static int32_t lGetPreviousProductionTypeHash(lua_State * L);
    // XP2 declaration 0x27743f0
    static int32_t lGetCurrentProductionTypeHash(lua_State * L);
    // XP2 declaration 0x2774420
    static int32_t lCanProduce(lua_State * L);
    // XP2 declaration 0x27748d0
    static int32_t lGetTurnsLeft(lua_State * L);
    // XP2 declaration 0x2774990
    static int32_t lHasProductionProgress(lua_State * L);
    // XP2 declaration 0x27749f0
    static int32_t lHasBeenPlaced(lua_State * L);
    // XP2 declaration 0x2774a50
    static int32_t lGetConstructionsAtLocation(lua_State * L);
    // XP2 declaration 0x2774b40
    static int32_t lGetConstructionPlot(lua_State * L);
    // XP2 declaration 0x2774ba0
    static int32_t lGetNumEntriesOfProductionTypeHash(lua_State * L);
    // XP2 declaration 0x2774c00
    static int32_t lGetUnitProgress(lua_State * L);
    // XP2 declaration 0x2774c50
    static int32_t lGetBuildingProgress(lua_State * L);
    // XP2 declaration 0x2774ca0
    static int32_t lGetDistrictProgress(lua_State * L);
    // XP2 declaration 0x2774cf0
    static int32_t lGetProjectProgress(lua_State * L);
    // XP2 declaration 0x2774d40
    static int32_t lGetUnitCost(lua_State * L);
    // XP2 declaration 0x2774d90
    static int32_t lGetUnitCorpsCost(lua_State * L);
    // XP2 declaration 0x2774de0
    static int32_t lGetUnitArmyCost(lua_State * L);
    // XP2 declaration 0x2774e30
    static int32_t lGetBuildingCost(lua_State * L);
    // XP2 declaration 0x2774e80
    static int32_t lGetDistrictCost(lua_State * L);
    // XP2 declaration 0x2774ed0
    static int32_t lGetProjectCost(lua_State * L);
    // XP2 declaration 0x2774f20
    static int32_t lGetCurrentProductionTypeModifier(lua_State * L);
    // XP2 declaration 0x2774f50
    static int32_t lGetSize(lua_State * L);
    // XP2 declaration 0x2774f80
    static int32_t lGetAt(lua_State * L);
public:
    // XP2 declaration 0x27753a0
    ICityBuildQueue();
};

} // namespace GameCore::Cache::Lua
