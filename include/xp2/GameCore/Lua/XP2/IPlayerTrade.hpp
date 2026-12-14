#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/IPlayerTrade.hpp"

namespace xp2::GameCore::Lua::XP2 {

class IPlayerTrade : public GameCore::Lua::IPlayerTrade {
public:
    // XP2 declaration 0x2cebc60
    // DWARF: static void Register(lua_State * L);
    static void Register(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cebcd0
    // DWARF: virtual void PushMethods(lua_State * L, int t);
    virtual void PushMethods(xp2::Type<"lua_State"> * L, int t);
    // XP2 declaration 0x2cebd10
    IPlayerTrade();
protected:
    // XP2 declaration 0x2cebd30
    // DWARF: static int32 lCalcFavorPerTurnFromTradePartners(lua_State * L);
    static int32_t lCalcFavorPerTurnFromTradePartners(xp2::Type<"lua_State"> * L);
};

} // namespace xp2::GameCore::Lua::XP2
