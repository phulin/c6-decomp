#pragma once

#include "Civ6/Src/GameCore/Shared/XP1/Cache/Cache_Lua_IPlayerGovernors.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Governors.h"
namespace GameCore::Cache::Lua {
inline void IPlayerGovernors::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
namespace GameCore::Cache::Lua {
inline const char * IPlayerGovernors::GetTypeName() { return "CachePlayerGovernors"; }
}
namespace GameCore::Cache::Lua {
inline int32 IPlayerGovernors::lCanAppoint(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Governors::CanAppoint);
}
}
namespace GameCore::Cache::Lua {
inline int32 IPlayerGovernors::lCanPromote(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Governors::CanPromote);
}
}
namespace GameCore::Cache::Lua {
inline int32 IPlayerGovernors::lGetBaseTurnsUntilEstablished(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Governors::GetBaseTurnsUntilEstablished);
}
}
namespace GameCore::Cache::Lua {
inline int32 IPlayerGovernors::lGetGovernorPoints(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Governors::GetGovernorPoints);
}
}
namespace GameCore::Cache::Lua {
inline int32 IPlayerGovernors::lGetGovernorPointsSpent(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Governors::GetGovernorPointsSpent);
}
}
namespace GameCore::Cache::Lua {
inline int32 IPlayerGovernors::lHasTitleBeenConsidered(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Governors::HasTitleBeenConsidered);
}
}
namespace GameCore::Cache::Lua {
inline int32 IPlayerGovernors::lSetTitleConsidered(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Governors::SetTitleConsidered);
}
}
