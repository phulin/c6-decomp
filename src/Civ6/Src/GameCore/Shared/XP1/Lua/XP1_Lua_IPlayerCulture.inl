#pragma once

#include "Civ6/Src/GameCore/Shared/XP1/Lua/XP1_Lua_IPlayerCulture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
namespace GameCore::Lua::XP1 {
inline int32 IPlayerCulture::lGetPolicyToUnlock(lua_State* L) {
    return BasicLuaMethod(L, &GameCore::Player::Culture::GetPolicyToUnlock);
}
}
