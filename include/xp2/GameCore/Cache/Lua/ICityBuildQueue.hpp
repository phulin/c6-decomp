#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/ScopedVirtualInstance.hpp"

namespace xp2::GameCore::Cache::Lua {

class ICityBuildQueue : public GameCore::Lua::ScopedVirtualInstance<xp2::Type<"GameCore::Cache::Lua::ICityBuildQueue, GameCore::Cache::City::BuildQueue">> {
public:
    // XP2 declaration 0x2773e30
    static const char * GetTypeName();
    // XP2 declaration 0x2773eb0
    // DWARF: static void Register(lua_State * L);
    static void Register(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2773f20
    // DWARF: static void HandleMissingInstance(lua_State * L);
    static void HandleMissingInstance(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2773f30
    // DWARF: virtual void PushMethods(lua_State * L, int t);
    virtual void PushMethods(xp2::Type<"lua_State"> * L, int t);
protected:
    // XP2 declaration 0x2774360
    // DWARF: static int32 lGetCity(lua_State * L);
    static int32_t lGetCity(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2774390
    // DWARF: static int32 lGetProductionYield(lua_State * L);
    static int32_t lGetProductionYield(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27743c0
    // DWARF: static int32 lGetPreviousProductionTypeHash(lua_State * L);
    static int32_t lGetPreviousProductionTypeHash(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27743f0
    // DWARF: static int32 lGetCurrentProductionTypeHash(lua_State * L);
    static int32_t lGetCurrentProductionTypeHash(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2774420
    // DWARF: static int32 lCanProduce(lua_State * L);
    static int32_t lCanProduce(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27748d0
    // DWARF: static int32 lGetTurnsLeft(lua_State * L);
    static int32_t lGetTurnsLeft(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2774990
    // DWARF: static int32 lHasProductionProgress(lua_State * L);
    static int32_t lHasProductionProgress(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27749f0
    // DWARF: static int32 lHasBeenPlaced(lua_State * L);
    static int32_t lHasBeenPlaced(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2774a50
    // DWARF: static int32 lGetConstructionsAtLocation(lua_State * L);
    static int32_t lGetConstructionsAtLocation(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2774b40
    // DWARF: static int32 lGetConstructionPlot(lua_State * L);
    static int32_t lGetConstructionPlot(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2774ba0
    // DWARF: static int32 lGetNumEntriesOfProductionTypeHash(lua_State * L);
    static int32_t lGetNumEntriesOfProductionTypeHash(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2774c00
    // DWARF: static int32 lGetUnitProgress(lua_State * L);
    static int32_t lGetUnitProgress(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2774c50
    // DWARF: static int32 lGetBuildingProgress(lua_State * L);
    static int32_t lGetBuildingProgress(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2774ca0
    // DWARF: static int32 lGetDistrictProgress(lua_State * L);
    static int32_t lGetDistrictProgress(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2774cf0
    // DWARF: static int32 lGetProjectProgress(lua_State * L);
    static int32_t lGetProjectProgress(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2774d40
    // DWARF: static int32 lGetUnitCost(lua_State * L);
    static int32_t lGetUnitCost(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2774d90
    // DWARF: static int32 lGetUnitCorpsCost(lua_State * L);
    static int32_t lGetUnitCorpsCost(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2774de0
    // DWARF: static int32 lGetUnitArmyCost(lua_State * L);
    static int32_t lGetUnitArmyCost(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2774e30
    // DWARF: static int32 lGetBuildingCost(lua_State * L);
    static int32_t lGetBuildingCost(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2774e80
    // DWARF: static int32 lGetDistrictCost(lua_State * L);
    static int32_t lGetDistrictCost(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2774ed0
    // DWARF: static int32 lGetProjectCost(lua_State * L);
    static int32_t lGetProjectCost(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2774f20
    // DWARF: static int32 lGetCurrentProductionTypeModifier(lua_State * L);
    static int32_t lGetCurrentProductionTypeModifier(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2774f50
    // DWARF: static int32 lGetSize(lua_State * L);
    static int32_t lGetSize(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2774f80
    // DWARF: static int32 lGetAt(lua_State * L);
    static int32_t lGetAt(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x27753a0
    ICityBuildQueue();
};

} // namespace xp2::GameCore::Cache::Lua
