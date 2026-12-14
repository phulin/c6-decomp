#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/ScopedInstance.hpp"

namespace GameCore::Lua {

class ICityBuildQueue : public GameCore::Lua::ScopedInstance<GameCore::Lua::ICityBuildQueue, GameCore::City::BuildQueue> {
public:
    // Linux XP2 RVA 0x2ca30a0
    static const char* GetTypeName() { return "CityBuildQueue"; }
    // XP2 declaration 0x2ca30c0
    static void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x2ca3410
    static int32_t lGetTurnsLeft(lua_State * L);
    // XP2 declaration 0x2ca3430
    static int32_t lCanProduce(lua_State * L);
    // XP2 declaration 0x2ca3450
    static int32_t lGetAvailableProductionTypes(lua_State * L);
    // XP2 declaration 0x2ca3470
    static int32_t lHasProductionProgress(lua_State * L);
    // XP2 declaration 0x2ca3530
    static int32_t lHasBuildingProductionProgress(lua_State * L);
    // XP2 declaration 0x2ca3580
    static int32_t lHasDistrictProductionProgress(lua_State * L);
    // XP2 declaration 0x2ca35d0
    static int32_t lHasBeenPlaced(lua_State * L);
    // XP2 declaration 0x2ca36b0
    static int32_t lHasBuildingBeenPlaced(lua_State * L);
    // XP2 declaration 0x2ca3700
    static int32_t lHasDistrictBeenPlaced(lua_State * L);
    // XP2 declaration 0x2ca3750
    static int32_t lCreateBuilding(lua_State * L);
    // XP2 declaration 0x2ca37d0
    static int32_t lCreateIncompleteBuilding(lua_State * L);
    // XP2 declaration 0x2ca3880
    static int32_t lCreateDistrict(lua_State * L);
    // XP2 declaration 0x2ca3900
    static int32_t lCreateIncompleteDistrict(lua_State * L);
    // XP2 declaration 0x2ca39b0
    static int32_t lRemoveBuilding(lua_State * L);
    // XP2 declaration 0x2ca39f0
    static int32_t lRemoveDistrict(lua_State * L);
    // XP2 declaration 0x2ca3a60
    static int32_t lCurrentlyBuilding(lua_State * L);
    // XP2 declaration 0x2ca3b50
    static int32_t lAddProgress(lua_State * L);
    // XP2 declaration 0x2ca3ba0
    static int32_t lFinishProgress(lua_State * L);
    // XP2 declaration 0x2ca3bd0
    static int32_t lCheckActiveProduction(lua_State * L);
public:
    // Linux XP2 RVA 0x2ca3c00
    static void HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }
};

} // namespace GameCore::Lua
