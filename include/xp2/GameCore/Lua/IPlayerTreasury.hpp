#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/ScopedInstance.hpp"

namespace xp2::GameCore::Lua {

class IPlayerTreasury : public GameCore::Lua::ScopedInstance<xp2::Type<"GameCore::Lua::IPlayerTreasury, GameCore::Player::Treasury">> {
public:
    // XP2 declaration 0x2cd6250
    static const char * GetTypeName();
    // XP2 declaration 0x2cddb50
    // DWARF: static void PushMethods(lua_State * L, int t);
    static void PushMethods(xp2::Type<"lua_State"> * L, int t);
protected:
    // XP2 declaration 0x2cddd20
    // DWARF: static int32 lChangeGoldBalanceByPercentage(lua_State * L);
    static int32_t lChangeGoldBalanceByPercentage(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2cddd90
    // DWARF: static void HandleMissingInstance(lua_State * L);
    static void HandleMissingInstance(xp2::Type<"lua_State"> * L);
protected:
    // XP2 declaration 0x2cddda0
    // DWARF: static int32 lGetGoldYield(lua_State * L);
    static int32_t lGetGoldYield(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cdddb0
    // DWARF: static int32 lGetGoldBalance(lua_State * L);
    static int32_t lGetGoldBalance(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cdddc0
    // DWARF: static int32 lSetGoldBalance(lua_State * L);
    static int32_t lSetGoldBalance(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cdddd0
    // DWARF: static int32 lChangeGoldBalance(lua_State * L);
    static int32_t lChangeGoldBalance(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cddde0
    // DWARF: static int32 lGetTotalMaintenance(lua_State * L);
    static int32_t lGetTotalMaintenance(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cdddf0
    // DWARF: static int32 lGetBuildingMaintenance(lua_State * L);
    static int32_t lGetBuildingMaintenance(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cdde00
    // DWARF: static int32 lGetDistrictMaintenance(lua_State * L);
    static int32_t lGetDistrictMaintenance(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cdde10
    // DWARF: static int32 lGetUnitMaintenance(lua_State * L);
    static int32_t lGetUnitMaintenance(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cdde20
    // DWARF: static int32 lGetWMDMaintenance(lua_State * L);
    static int32_t lGetWMDMaintenance(xp2::Type<"lua_State"> * L);
};

} // namespace xp2::GameCore::Lua
