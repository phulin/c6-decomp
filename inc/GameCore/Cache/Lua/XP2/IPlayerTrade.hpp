#pragma once

#include "Libraries.hpp"

struct lua_State;

#include "GameCore/Cache/Lua/IPlayerTrade.hpp"
#include "int32.hpp"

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
