#pragma once

#include "Civ6/Src/GameCore/Shared/XP2/Lua/XP2_Lua_IPlayerTrade.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
namespace GameCore::Lua::XP2 {
inline int32 IPlayerTrade::lCalcFavorPerTurnFromTradePartners(lua_State* L) {
    return BasicLuaMethod(L, &Player::Trade::CalcFavorPerTurnFromTradePartners);
}
}
