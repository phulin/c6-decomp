#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Cache/Lua/XP1/IGameDiplomacy.hpp"

namespace xp2::GameCore::Cache::Lua::XP2 {

class IGameDiplomacy : public GameCore::Cache::Lua::XP1::IGameDiplomacy {
public:
    // XP2 declaration 0x28129b0
    // DWARF: static void Register(lua_State * L);
    static void Register(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2812a20
    // DWARF: virtual void PushMethods(lua_State * L, int t);
    virtual void PushMethods(xp2::Type<"lua_State"> * L, int t);
protected:
    // XP2 declaration 0x2812ac0
    // DWARF: static int32 lGetGrievanceLogEntries(lua_State * L);
    static int32_t lGetGrievanceLogEntries(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2812e30
    // DWARF: static int32 lGetGrievanceChangePerTurn(lua_State * L);
    static int32_t lGetGrievanceChangePerTurn(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2812e90
    // DWARF: static int32 lGetGrievanceChangeTooltip(lua_State * L);
    static int32_t lGetGrievanceChangeTooltip(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2812f50
    IGameDiplomacy();
};

} // namespace xp2::GameCore::Cache::Lua::XP2
