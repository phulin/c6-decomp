#pragma once
#include "GameCore/Lua/IPlayerGreatPeoplePoints.hpp"
namespace GameCore::Lua {
inline const char * IPlayerGreatPeoplePoints::GetTypeName() { return "PlayerGreatPeoplePoints"; }
}
#include "lua_State.hpp"
#include "GameCore/Player/GreatPeoplePoints.hpp"
namespace GameCore::Lua {
inline void IPlayerGreatPeoplePoints::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
namespace GameCore::Lua {
inline int32 IPlayerGreatPeoplePoints::lCalculatePointsPerTurn(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Player::GreatPeoplePoints::CalculatePointsPerTurn);
}
}
namespace GameCore::Lua {
inline int32 IPlayerGreatPeoplePoints::lGetPointsTotal(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Player::GreatPeoplePoints::GetPointsTotal);
}
}
