#pragma once

#include "xp2/types.hpp"
#include "GameCore/Cache/Lua/IPlayerTrade.hpp"

namespace GameCore::Cache::Lua::XP2 {

class IPlayerTrade : public GameCore::Cache::Lua::IPlayerTrade {
public:
    // XP2 declaration 0x28144b0
    static void Register(lua_State * L);
    // XP2 declaration 0x2814520
    virtual void PushMethods(lua_State * L, int t);
    // XP2 declaration 0x2814560
    IPlayerTrade();
protected:
    // XP2 declaration 0x2814580
    static int32_t lCalcFavorPerTurnFromTradePartners(lua_State * L);
};

} // namespace GameCore::Cache::Lua::XP2
