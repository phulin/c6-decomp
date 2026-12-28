#pragma once
#include "GameCore/Cache/Lua/XP2/IPlayerStats.hpp"
#include "GameCore/Cache/Player/Stats.hpp"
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
