#pragma once
#include "GameCore/Cache/Lua/IPlayerGreatPeoplePoints.hpp"
#include "lua_State.hpp"
#include "GameCore/Cache/Player/GreatPeoplePoints.hpp"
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
