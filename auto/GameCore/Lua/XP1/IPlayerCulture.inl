#pragma once
#include "GameCore/Lua/XP1/IPlayerCulture.hpp"
#include "GameCore/Player/Culture.hpp"
namespace GameCore::Lua::XP1 {
inline int32 IPlayerCulture::lGetPolicyToUnlock(lua_State* L) {
    return BasicLuaMethod(L, &GameCore::Player::Culture::GetPolicyToUnlock);
}
}
