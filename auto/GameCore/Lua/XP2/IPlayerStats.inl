#pragma once
#include "GameCore/Lua/XP2/IPlayerStats.hpp"
#include "GameCore/Player/Stats.hpp"
namespace GameCore::Lua::XP2 {
inline int32 IPlayerStats::lChangeScienceVictoryPoints(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Player::Stats::ChangeScienceVictoryPoints);
}
}
