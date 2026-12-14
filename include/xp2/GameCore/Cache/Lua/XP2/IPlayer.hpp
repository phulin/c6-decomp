#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Cache/Lua/XP1/IPlayer.hpp"

namespace xp2::GameCore::Cache::Lua::XP2 {

class IPlayer : public GameCore::Cache::Lua::XP1::IPlayer {
public:
    // XP2 declaration 0x2813060
    // DWARF: static void Register(lua_State * L);
    static void Register(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x28130d0
    // DWARF: virtual void PushMethods(lua_State * L, int t);
    virtual void PushMethods(xp2::Type<"lua_State"> * L, int t);
protected:
    // XP2 declaration 0x28131c0
    // DWARF: static int32 lGetAgendasAndVisibilities(lua_State * L);
    static int32_t lGetAgendasAndVisibilities(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2813360
    // DWARF: static int32 lGetFavor(lua_State * L);
    static int32_t lGetFavor(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2813390
    // DWARF: static int32 lGetFavorPerTurn(lua_State * L);
    static int32_t lGetFavorPerTurn(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x28133e0
    // DWARF: static int32 lGetFavorPerTurnToolTip(lua_State * L);
    static int32_t lGetFavorPerTurnToolTip(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2813450
    // DWARF: static int32 lGetFavorEnteringCongress(lua_State * L);
    static int32_t lGetFavorEnteringCongress(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2813480
    IPlayer();
};

} // namespace xp2::GameCore::Cache::Lua::XP2
