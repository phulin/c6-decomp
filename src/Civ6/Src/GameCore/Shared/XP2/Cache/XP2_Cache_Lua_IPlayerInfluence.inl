#pragma once

#include "Civ6/Src/GameCore/Shared/XP2/Cache/XP2_Cache_Lua_IPlayerInfluence.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Influence.h"
namespace GameCore::Cache::Lua::XP2 {
inline int32 IPlayerInfluence::lIsSuzerainUniqueBonusDisabled(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Influence::IsSuzerainUniqueBonusDisabled);
}
}
