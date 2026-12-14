#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/IPlayerTrade.hpp"

namespace GameCore::Lua::XP2 {

class IPlayerTrade : public GameCore::Lua::IPlayerTrade {
public:
    // XP2 declaration 0x2cebc60
    static void Register(lua_State * L);
    // XP2 declaration 0x2cebcd0
    virtual void PushMethods(lua_State * L, int t);
    // XP2 declaration 0x2cebd10
    IPlayerTrade();
protected:
    // XP2 declaration 0x2cebd30
    static int32_t lCalcFavorPerTurnFromTradePartners(lua_State * L);
};

} // namespace GameCore::Lua::XP2
