#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.hpp"

namespace GameCore::Cache::Lua {

class IPlayerTreasury : public GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerTreasury, GameCore::Cache::Player::Treasury> {
public:
    // Linux XP2 RVA 0x279e970
    static const char* GetTypeName() { return "CachePlayerTreasury"; }
    // XP2 declaration 0x27a9300
    static void Register(lua_State * L);
    // Linux XP2 RVA 0x27a9370
    static void HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }
    // XP2 declaration 0x27a9380
    virtual void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x27a9580
    static int32_t lCanAfford(lua_State * L);
public:
    // XP2 declaration 0x27a9610
    IPlayerTreasury();
protected:
    // XP2 declaration 0x27a9630
    static int32_t lGetGoldYield(lua_State * L);
    // XP2 declaration 0x27a9640
    static int32_t lGetGoldYieldToolTip(lua_State * L);
    // XP2 declaration 0x27a9650
    static int32_t lGetGoldBalance(lua_State * L);
    // XP2 declaration 0x27a9660
    static int32_t lGetTotalMaintenance(lua_State * L);
    // XP2 declaration 0x27a9670
    static int32_t lGetTotalMaintenanceToolTip(lua_State * L);
    // XP2 declaration 0x27a9680
    static int32_t lGetBuildingMaintenance(lua_State * L);
    // XP2 declaration 0x27a9690
    static int32_t lGetDistrictMaintenance(lua_State * L);
    // XP2 declaration 0x27a96a0
    static int32_t lGetUnitMaintenance(lua_State * L);
    // XP2 declaration 0x27a96b0
    static int32_t lGetMaintDiscountPerUnit(lua_State * L);
    // XP2 declaration 0x27a96c0
    static int32_t lGetWMDMaintenance(lua_State * L);
};

} // namespace GameCore::Cache::Lua
