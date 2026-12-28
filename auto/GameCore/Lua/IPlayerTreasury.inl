#pragma once
#include "GameCore/Lua/IPlayerTreasury.hpp"
namespace GameCore::Lua {
inline const char * IPlayerTreasury::GetTypeName() { return "PlayerTreasury"; }
}
#include "lua_State.hpp"
#include "GameCore/Player/Treasury.hpp"
namespace GameCore::Lua {
inline void IPlayerTreasury::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
namespace GameCore::Lua {
inline int32 IPlayerTreasury::lGetGoldBalance(lua_State* L) {
    return BasicLuaMethod(L, &GameCore::Player::Treasury::GetGoldBalance);
}
}
namespace GameCore::Lua {
inline int32 IPlayerTreasury::lSetGoldBalance(lua_State* L) {
    return BasicLuaMethod(L, &GameCore::Player::Treasury::SetGoldBalance);
}
}
namespace GameCore::Lua {
inline int32 IPlayerTreasury::lChangeGoldBalance(lua_State* L) {
    return BasicLuaMethod(L, &GameCore::Player::Treasury::ChangeGoldBalance);
}
}
namespace GameCore::Lua {
inline int32 IPlayerTreasury::lGetGoldYield(lua_State* L) {
    return BasicLuaMethod(L, &Player::Treasury::GetGoldYield);
}
}
namespace GameCore::Lua {
inline int32 IPlayerTreasury::lGetTotalMaintenance(lua_State* L) {
    return BasicLuaMethod(L, &Player::Treasury::GetTotalMaintenance);
}
}
namespace GameCore::Lua {
inline int32 IPlayerTreasury::lGetUnitMaintenance(lua_State* L) {
    return BasicLuaMethod(L, &Player::Treasury::GetUnitMaintenance);
}
}
namespace GameCore::Lua {
inline int32 IPlayerTreasury::lGetWMDMaintenance(lua_State* L) {
    return BasicLuaMethod(L, &Player::Treasury::GetWMDMaintenance);
}
}
namespace GameCore::Lua {
inline int32 IPlayerTreasury::lGetBuildingMaintenance(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Player::Treasury::GetBuildingMaintenance);
}
}
namespace GameCore::Lua {
inline int32 IPlayerTreasury::lGetDistrictMaintenance(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Player::Treasury::GetDistrictMaintenance);
}
}
