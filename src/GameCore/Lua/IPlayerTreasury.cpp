#include "GameCore/Lua/IPlayerTreasury.hpp"
#include "GameCore/Map/Route/Builder.hpp"
#include "GameCore/Player/Treasury.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedInstance.inl"
#include "au/GameCore/Lua/IPlayerTreasury.cpp.h"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cddd90
void IPlayerTreasury::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x2cddb50
void IPlayerTreasury::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lGetGoldYield, 0, "lGetGoldYield", 0);
    lua_setfield(L, t, "GetGoldYield");
    hks_pushnamedcclosure(L, lGetGoldBalance, 0, "lGetGoldBalance", 0);
    lua_setfield(L, t, "GetGoldBalance");
    hks_pushnamedcclosure(L, lSetGoldBalance, 0, "lSetGoldBalance", 0);
    lua_setfield(L, t, "SetGoldBalance");
    hks_pushnamedcclosure(L, lChangeGoldBalance, 0, "lChangeGoldBalance", 0);
    lua_setfield(L, t, "ChangeGoldBalance");
    hks_pushnamedcclosure(L, lChangeGoldBalanceByPercentage, 0, "lChangeGoldBalanceByPercentage", 0);
    lua_setfield(L, t, "ChangeGoldBalanceByPercentage");
    hks_pushnamedcclosure(L, lGetTotalMaintenance, 0, "lGetTotalMaintenance", 0);
    lua_setfield(L, t, "GetTotalMaintenance");
    hks_pushnamedcclosure(L, lGetBuildingMaintenance, 0, "lGetBuildingMaintenance", 0);
    lua_setfield(L, t, "GetBuildingMaintenance");
    hks_pushnamedcclosure(L, lGetDistrictMaintenance, 0, "lGetDistrictMaintenance", 0);
    lua_setfield(L, t, "GetDistrictMaintenance");
    hks_pushnamedcclosure(L, lGetUnitMaintenance, 0, "lGetUnitMaintenance", 0);
    lua_setfield(L, t, "GetUnitMaintenance");
    hks_pushnamedcclosure(L, lGetWMDMaintenance, 0, "lGetWMDMaintenance", 0);
    lua_setfield(L, t, "GetWMDMaintenance");
}

// Linux XP2 RVA 0x2cdddb0
int32 IPlayerTreasury::lGetGoldBalance(lua_State* L) {
    return BasicLuaMethod(L, &GameCore::Player::Treasury::GetGoldBalance);
}

// Linux XP2 RVA 0x2cdddc0
int32 IPlayerTreasury::lSetGoldBalance(lua_State* L) {
    return BasicLuaMethod(L, &GameCore::Player::Treasury::SetGoldBalance);
}

// Linux XP2 RVA 0x2cdddd0
int32 IPlayerTreasury::lChangeGoldBalance(lua_State* L) {
    return BasicLuaMethod(L, &GameCore::Player::Treasury::ChangeGoldBalance);
}

// Linux XP2 RVA 0x2cddd20
int32 IPlayerTreasury::lChangeGoldBalanceByPercentage(lua_State* L) {
    if (auto* treasury = GetInstance(L, 1, true)) {
        const FixedPointT<8> percent(lua_tointeger(L, 2));
        treasury->MultiplyGoldBalance(percent);
    }
    return 0;
}

// Linux XP2 RVA 0x2cddda0
int32 IPlayerTreasury::lGetGoldYield(lua_State* L) {
    return BasicLuaMethod(L, &Player::Treasury::GetGoldYield);
}

// Linux XP2 RVA 0x2cddde0
int32 IPlayerTreasury::lGetTotalMaintenance(lua_State* L) {
    return BasicLuaMethod(L, &Player::Treasury::GetTotalMaintenance);
}

// Linux XP2 RVA 0x2cdde10
int32 IPlayerTreasury::lGetUnitMaintenance(lua_State* L) {
    return BasicLuaMethod(L, &Player::Treasury::GetUnitMaintenance);
}

// Linux XP2 RVA 0x2cdde20
int32 IPlayerTreasury::lGetWMDMaintenance(lua_State* L) {
    return BasicLuaMethod(L, &Player::Treasury::GetWMDMaintenance);
}

} // namespace GameCore::Lua

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cdddf0
int32 IPlayerTreasury::lGetBuildingMaintenance(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Player::Treasury::GetBuildingMaintenance);
}

// Linux XP2 RVA 0x2cdde00
int32 IPlayerTreasury::lGetDistrictMaintenance(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Player::Treasury::GetDistrictMaintenance);
}

} // namespace GameCore::Lua
