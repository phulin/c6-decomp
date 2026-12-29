#pragma once

#include "Reconstruction/inc/Libraries.hpp"

struct lua_State;

#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IPlayerTrade.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

namespace GameCore::Cache::Lua::XP2 {

class IPlayerTrade : public GameCore::Cache::Lua::IPlayerTrade {
public:
    // XP2 declaration 0x28144b0
    static void Register(lua_State * L);
    // XP2 declaration 0x2814520
    virtual void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x2814580
    static int32 lCalcFavorPerTurnFromTradePartners(lua_State * L);
};

} // namespace GameCore::Cache::Lua::XP2

#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Trade.h"
namespace GameCore::Cache::Lua::XP2 {
inline int32 IPlayerTrade::lCalcFavorPerTurnFromTradePartners(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Trade::CalcFavorPerTurnFromTradePartners);
}
}
