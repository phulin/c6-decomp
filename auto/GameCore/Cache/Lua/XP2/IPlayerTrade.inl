#pragma once
#include "GameCore/Cache/Lua/XP2/IPlayerTrade.hpp"
#include "GameCore/Cache/Player/Trade.hpp"
namespace GameCore::Cache::Lua::XP2 {
inline int32 IPlayerTrade::lCalcFavorPerTurnFromTradePartners(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Trade::CalcFavorPerTurnFromTradePartners);
}
}
