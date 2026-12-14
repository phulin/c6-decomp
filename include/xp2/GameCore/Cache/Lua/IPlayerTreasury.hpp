#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/ScopedVirtualInstance.hpp"

namespace xp2::GameCore::Cache::Lua {

class IPlayerTreasury : public GameCore::Lua::ScopedVirtualInstance<xp2::Type<"GameCore::Cache::Lua::IPlayerTreasury, GameCore::Cache::Player::Treasury">> {
public:
    // XP2 declaration 0x279e970
    static const char * GetTypeName();
    // XP2 declaration 0x27a9300
    // DWARF: static void Register(lua_State * L);
    static void Register(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a9370
    // DWARF: static void HandleMissingInstance(lua_State * L);
    static void HandleMissingInstance(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a9380
    // DWARF: virtual void PushMethods(lua_State * L, int t);
    virtual void PushMethods(xp2::Type<"lua_State"> * L, int t);
protected:
    // XP2 declaration 0x27a9580
    // DWARF: static int32 lCanAfford(lua_State * L);
    static int32_t lCanAfford(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x27a9610
    IPlayerTreasury();
protected:
    // XP2 declaration 0x27a9630
    // DWARF: static int32 lGetGoldYield(lua_State * L);
    static int32_t lGetGoldYield(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a9640
    // DWARF: static int32 lGetGoldYieldToolTip(lua_State * L);
    static int32_t lGetGoldYieldToolTip(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a9650
    // DWARF: static int32 lGetGoldBalance(lua_State * L);
    static int32_t lGetGoldBalance(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a9660
    // DWARF: static int32 lGetTotalMaintenance(lua_State * L);
    static int32_t lGetTotalMaintenance(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a9670
    // DWARF: static int32 lGetTotalMaintenanceToolTip(lua_State * L);
    static int32_t lGetTotalMaintenanceToolTip(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a9680
    // DWARF: static int32 lGetBuildingMaintenance(lua_State * L);
    static int32_t lGetBuildingMaintenance(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a9690
    // DWARF: static int32 lGetDistrictMaintenance(lua_State * L);
    static int32_t lGetDistrictMaintenance(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a96a0
    // DWARF: static int32 lGetUnitMaintenance(lua_State * L);
    static int32_t lGetUnitMaintenance(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a96b0
    // DWARF: static int32 lGetMaintDiscountPerUnit(lua_State * L);
    static int32_t lGetMaintDiscountPerUnit(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a96c0
    // DWARF: static int32 lGetWMDMaintenance(lua_State * L);
    static int32_t lGetWMDMaintenance(xp2::Type<"lua_State"> * L);
};

} // namespace xp2::GameCore::Cache::Lua
