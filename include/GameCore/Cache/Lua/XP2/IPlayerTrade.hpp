#pragma once

#include "xp2/types.hpp"
#include "GameCore/Cache/Lua/IPlayerTrade.hpp"

namespace GameCore::Cache::Lua::XP2 {

class IPlayerTrade : public GameCore::Cache::Lua::IPlayerTrade {
public:
    // XP2 declaration 0x28144b0
    // DWARF: static void Register(lua_State * L);
    static void Register(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2814520
    // DWARF: virtual void PushMethods(lua_State * L, int t);
    virtual void PushMethods(xp2::Type<"lua_State"> * L, int t);
    // XP2 declaration 0x2814560
    IPlayerTrade();
protected:
    // XP2 declaration 0x2814580
    // DWARF: static int32 lCalcFavorPerTurnFromTradePartners(lua_State * L);
    static int32_t lCalcFavorPerTurnFromTradePartners(xp2::Type<"lua_State"> * L);
};

} // namespace GameCore::Cache::Lua::XP2
