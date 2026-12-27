#pragma once

#include "Libraries.hpp"

struct lua_State;

#include "GameCore/Lua/IPlayerTrade.hpp"
#include "int32.hpp"

namespace GameCore::Lua::XP2 {

class IPlayerTrade : public GameCore::Lua::IPlayerTrade {
public:
    // XP2 declaration 0x2cebc60
    static void Register(lua_State * L);
    // XP2 declaration 0x2cebcd0
    virtual void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x2cebd30
    static int32 lCalcFavorPerTurnFromTradePartners(lua_State * L);
};

} // namespace GameCore::Lua::XP2
