#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/ScopedInstance.hpp"

namespace xp2::GameCore::Lua {

class ICityBuildQueue : public GameCore::Lua::ScopedInstance<xp2::Type<"GameCore::Lua::ICityBuildQueue, GameCore::City::BuildQueue">> {
public:
    // XP2 declaration 0x2ca30a0
    static const char * GetTypeName();
    // XP2 declaration 0x2ca30c0
    // DWARF: static void PushMethods(lua_State * L, int t);
    static void PushMethods(xp2::Type<"lua_State"> * L, int t);
protected:
    // XP2 declaration 0x2ca3410
    // DWARF: static int32 lGetTurnsLeft(lua_State * L);
    static int32_t lGetTurnsLeft(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ca3430
    // DWARF: static int32 lCanProduce(lua_State * L);
    static int32_t lCanProduce(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ca3450
    // DWARF: static int32 lGetAvailableProductionTypes(lua_State * L);
    static int32_t lGetAvailableProductionTypes(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ca3470
    // DWARF: static int32 lHasProductionProgress(lua_State * L);
    static int32_t lHasProductionProgress(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ca3530
    // DWARF: static int32 lHasBuildingProductionProgress(lua_State * L);
    static int32_t lHasBuildingProductionProgress(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ca3580
    // DWARF: static int32 lHasDistrictProductionProgress(lua_State * L);
    static int32_t lHasDistrictProductionProgress(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ca35d0
    // DWARF: static int32 lHasBeenPlaced(lua_State * L);
    static int32_t lHasBeenPlaced(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ca36b0
    // DWARF: static int32 lHasBuildingBeenPlaced(lua_State * L);
    static int32_t lHasBuildingBeenPlaced(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ca3700
    // DWARF: static int32 lHasDistrictBeenPlaced(lua_State * L);
    static int32_t lHasDistrictBeenPlaced(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ca3750
    // DWARF: static int32 lCreateBuilding(lua_State * L);
    static int32_t lCreateBuilding(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ca37d0
    // DWARF: static int32 lCreateIncompleteBuilding(lua_State * L);
    static int32_t lCreateIncompleteBuilding(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ca3880
    // DWARF: static int32 lCreateDistrict(lua_State * L);
    static int32_t lCreateDistrict(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ca3900
    // DWARF: static int32 lCreateIncompleteDistrict(lua_State * L);
    static int32_t lCreateIncompleteDistrict(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ca39b0
    // DWARF: static int32 lRemoveBuilding(lua_State * L);
    static int32_t lRemoveBuilding(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ca39f0
    // DWARF: static int32 lRemoveDistrict(lua_State * L);
    static int32_t lRemoveDistrict(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ca3a60
    // DWARF: static int32 lCurrentlyBuilding(lua_State * L);
    static int32_t lCurrentlyBuilding(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ca3b50
    // DWARF: static int32 lAddProgress(lua_State * L);
    static int32_t lAddProgress(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ca3ba0
    // DWARF: static int32 lFinishProgress(lua_State * L);
    static int32_t lFinishProgress(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ca3bd0
    // DWARF: static int32 lCheckActiveProduction(lua_State * L);
    static int32_t lCheckActiveProduction(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2ca3c00
    // DWARF: static void HandleMissingInstance(lua_State * L);
    static void HandleMissingInstance(xp2::Type<"lua_State"> * L);
};

} // namespace xp2::GameCore::Lua
