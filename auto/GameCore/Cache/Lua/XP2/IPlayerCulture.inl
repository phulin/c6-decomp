#pragma once
#include "GameCore/Cache/Lua/XP2/IPlayerCulture.hpp"
#include "GameCore/Cache/Player/Culture.hpp"
namespace GameCore::Cache::Lua::XP2 {
inline int32 IPlayerCulture::lIsEverAutoThemable(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Culture::IsEverAutoThemable);
}
}
