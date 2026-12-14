#pragma once

#include "xp2/types.hpp"
#include "GameCore/Cache/Lua/XP1/IPlayer.hpp"

namespace GameCore::Cache::Lua::XP2 {

class IPlayer : public GameCore::Cache::Lua::XP1::IPlayer {
public:
    // XP2 declaration 0x2813060
    static void Register(lua_State * L);
    // XP2 declaration 0x28130d0
    virtual void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x28131c0
    static int32_t lGetAgendasAndVisibilities(lua_State * L);
    // XP2 declaration 0x2813360
    static int32_t lGetFavor(lua_State * L);
    // XP2 declaration 0x2813390
    static int32_t lGetFavorPerTurn(lua_State * L);
    // XP2 declaration 0x28133e0
    static int32_t lGetFavorPerTurnToolTip(lua_State * L);
    // XP2 declaration 0x2813450
    static int32_t lGetFavorEnteringCongress(lua_State * L);
public:
    // XP2 declaration 0x2813480
    IPlayer();
};

} // namespace GameCore::Cache::Lua::XP2
