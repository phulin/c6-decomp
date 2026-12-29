#pragma once

#include "Civ6/Src/GameCore/Shared/XP1/Cache/XP1_Cache_Lua_IPlayerGreatPeoplePoints.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_GreatPeoplePoints.h"
namespace GameCore::Cache::Lua::XP1 {
inline int32 IPlayerGreatPeoplePoints::lIsNoPatronageWith(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::GreatPeoplePoints::IsNoPatronageWith);
}
}
