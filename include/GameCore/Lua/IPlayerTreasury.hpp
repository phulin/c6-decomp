#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/ScopedInstance.hpp"

namespace GameCore::Lua {

class IPlayerTreasury : public GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerTreasury, GameCore::Player::Treasury> {
public:
    // Linux XP2 RVA 0x2cd6250
    static const char* GetTypeName() { return "PlayerTreasury"; }
    // XP2 declaration 0x2cddb50
    static void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x2cddd20
    static int32_t lChangeGoldBalanceByPercentage(lua_State * L);
public:
    // Linux XP2 RVA 0x2cddd90
    static void HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }
protected:
    // XP2 declaration 0x2cddda0
    static int32_t lGetGoldYield(lua_State * L);
    // XP2 declaration 0x2cdddb0
    static int32_t lGetGoldBalance(lua_State * L);
    // XP2 declaration 0x2cdddc0
    static int32_t lSetGoldBalance(lua_State * L);
    // XP2 declaration 0x2cdddd0
    static int32_t lChangeGoldBalance(lua_State * L);
    // XP2 declaration 0x2cddde0
    static int32_t lGetTotalMaintenance(lua_State * L);
    // XP2 declaration 0x2cdddf0
    static int32_t lGetBuildingMaintenance(lua_State * L);
    // XP2 declaration 0x2cdde00
    static int32_t lGetDistrictMaintenance(lua_State * L);
    // XP2 declaration 0x2cdde10
    static int32_t lGetUnitMaintenance(lua_State * L);
    // XP2 declaration 0x2cdde20
    static int32_t lGetWMDMaintenance(lua_State * L);
};

} // namespace GameCore::Lua
