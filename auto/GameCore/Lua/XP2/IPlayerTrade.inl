#pragma once
#include "GameCore/Lua/XP2/IPlayerTrade.hpp"
#include "GameCore/Player/Trade.hpp"
namespace GameCore::Lua::XP2 {
inline int32 IPlayerTrade::lCalcFavorPerTurnFromTradePartners(lua_State* L) {
    return BasicLuaMethod(L, &Player::Trade::CalcFavorPerTurnFromTradePartners);
}
}
