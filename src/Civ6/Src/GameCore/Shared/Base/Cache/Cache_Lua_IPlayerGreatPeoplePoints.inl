#pragma once

#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IPlayerGreatPeoplePoints.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_GreatPeoplePoints.h"
namespace GameCore::Cache::Lua {
inline const char * IPlayerGreatPeoplePoints::GetTypeName() { return "CachePlayerGreatPeoplePoints"; }
}
namespace GameCore::Cache::Lua {
inline void IPlayerGreatPeoplePoints::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
namespace GameCore::Cache::Lua {
inline int32 IPlayerGreatPeoplePoints::lGetPointsPerTurn(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::GreatPeoplePoints::GetPointsPerTurn);
}
}
namespace GameCore::Cache::Lua {
inline int32 IPlayerGreatPeoplePoints::lGetPointsTotal(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::GreatPeoplePoints::GetPointsTotal);
}
}
