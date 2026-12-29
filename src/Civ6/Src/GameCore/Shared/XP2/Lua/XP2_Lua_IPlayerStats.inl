#pragma once

#include "Civ6/Src/GameCore/Shared/XP2/Lua/XP2_Lua_IPlayerStats.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
namespace GameCore::Lua::XP2 {
inline int32 IPlayerStats::lChangeScienceVictoryPoints(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Player::Stats::ChangeScienceVictoryPoints);
}
}
