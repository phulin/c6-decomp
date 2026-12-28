#pragma once
#include "GameCore/Cache/Lua/XP2/IPlayerInfluence.hpp"
#include "GameCore/Cache/Player/Influence.hpp"
namespace GameCore::Cache::Lua::XP2 {
inline int32 IPlayerInfluence::lIsSuzerainUniqueBonusDisabled(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Influence::IsSuzerainUniqueBonusDisabled);
}
}
