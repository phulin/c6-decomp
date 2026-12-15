#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Lua/ScopedInstance.hpp"

namespace GameCore::Lua {

class IPlayerTreasury : public GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerTreasury, GameCore::Player::Treasury> {
public:
    static const char* GetTypeName();
    static void PushMethods(lua_State * L, int t);
protected:
    static int32_t lChangeGoldBalanceByPercentage(lua_State * L);
public:
    static void HandleMissingInstance(lua_State* L);
protected:
    static int32_t lGetGoldYield(lua_State * L);
    static int32_t lGetGoldBalance(lua_State * L);
    static int32_t lSetGoldBalance(lua_State * L);
    static int32_t lChangeGoldBalance(lua_State * L);
    static int32_t lGetTotalMaintenance(lua_State * L);
    // XP2 declaration 0x2cdddf0
    static int32_t lGetBuildingMaintenance(lua_State * L);
    // XP2 declaration 0x2cdde00
    static int32_t lGetDistrictMaintenance(lua_State * L);
    static int32_t lGetUnitMaintenance(lua_State * L);
    static int32_t lGetWMDMaintenance(lua_State * L);
};

} // namespace GameCore::Lua
