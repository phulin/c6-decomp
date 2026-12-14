#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/IPlayerTrade.hpp"

namespace GameCore::Lua::XP2 {

class IPlayerTrade : public GameCore::Lua::IPlayerTrade {
public:
    static void Register(lua_State * L);
    virtual void PushMethods(lua_State * L, int t);
    IPlayerTrade();
protected:
    // XP2 declaration 0x2cebd30
    static int32_t lCalcFavorPerTurnFromTradePartners(lua_State * L);
};

} // namespace GameCore::Lua::XP2
