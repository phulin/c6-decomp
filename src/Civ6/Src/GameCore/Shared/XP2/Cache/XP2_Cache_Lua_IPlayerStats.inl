#pragma once

#include "Civ6/Src/GameCore/Shared/XP2/Cache/XP2_Cache_Lua_IPlayerStats.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Stats.h"
namespace GameCore::Cache::Lua::XP2 {
inline int32 IPlayerStats::lGetHasRevivedPlayer(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Stats::GetHasRevivedPlayer);
}
}
namespace GameCore::Cache::Lua::XP2 {
inline int32 IPlayerStats::lGetScienceVictoryPoints(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Stats::GetScienceVictoryPoints);
}
}
namespace GameCore::Cache::Lua::XP2 {
inline int32 IPlayerStats::lGetScienceVictoryPointsPerTurn(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Stats::GetScienceVictoryPointsPerTurn);
}
}
namespace GameCore::Cache::Lua::XP2 {
inline int32 IPlayerStats::lGetScienceVictoryPointsTotalNeeded(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Stats::GetScienceVictoryPointsTotalNeeded);
}
}
