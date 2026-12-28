#pragma once
#include "GameCore/Cache/Lua/XP1/IPlayerGreatPeoplePoints.hpp"
#include "GameCore/Cache/Player/GreatPeoplePoints.hpp"
namespace GameCore::Cache::Lua::XP1 {
inline int32 IPlayerGreatPeoplePoints::lIsNoPatronageWith(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::GreatPeoplePoints::IsNoPatronageWith);
}
}
