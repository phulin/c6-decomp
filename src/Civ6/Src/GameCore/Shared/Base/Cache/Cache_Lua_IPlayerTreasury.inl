#pragma once

#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IPlayerTreasury.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Treasury.h"
namespace GameCore::Cache::Lua {
inline const char * IPlayerTreasury::GetTypeName() { return "CachePlayerTreasury"; }
}
namespace GameCore::Cache::Lua {
inline void IPlayerTreasury::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
namespace GameCore::Cache::Lua {
inline int32 IPlayerTreasury::lGetBuildingMaintenance(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Treasury::GetBuildingMaintenance);
}
}
namespace GameCore::Cache::Lua {
inline int32 IPlayerTreasury::lGetDistrictMaintenance(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Treasury::GetDistrictMaintenance);
}
}
namespace GameCore::Cache::Lua {
inline int32 IPlayerTreasury::lGetGoldBalance(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Treasury::GetGoldBalance);
}
}
namespace GameCore::Cache::Lua {
inline int32 IPlayerTreasury::lGetGoldYield(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Treasury::GetGoldYield);
}
}
namespace GameCore::Cache::Lua {
inline int32 IPlayerTreasury::lGetGoldYieldToolTip(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Treasury::GetGoldYieldToolTip);
}
}
namespace GameCore::Cache::Lua {
inline int32 IPlayerTreasury::lGetMaintDiscountPerUnit(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Treasury::GetMaintDiscountPerUnit);
}
}
namespace GameCore::Cache::Lua {
inline int32 IPlayerTreasury::lGetTotalMaintenance(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Treasury::GetTotalMaintenance);
}
}
namespace GameCore::Cache::Lua {
inline int32 IPlayerTreasury::lGetTotalMaintenanceToolTip(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Treasury::GetTotalMaintenanceToolTip);
}
}
namespace GameCore::Cache::Lua {
inline int32 IPlayerTreasury::lGetUnitMaintenance(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Treasury::GetUnitMaintenance);
}
}
namespace GameCore::Cache::Lua {
inline int32 IPlayerTreasury::lGetWMDMaintenance(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Treasury::GetWMDMaintenance);
}
}
