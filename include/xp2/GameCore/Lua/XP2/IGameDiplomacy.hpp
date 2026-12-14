#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/IGameDiplomacy.hpp"

namespace xp2::GameCore::Lua::XP2 {

class IGameDiplomacy : public GameCore::Lua::IGameDiplomacy {
public:
    // XP2 declaration 0x2ceb120
    // DWARF: static void Register(lua_State * L);
    static void Register(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ceb190
    // DWARF: virtual void PushMethods(lua_State * L, int t);
    virtual void PushMethods(xp2::Type<"lua_State"> * L, int t);
protected:
    // XP2 declaration 0x2ceb230
    // DWARF: static int32 lGetGrievanceLogEntries(lua_State * L);
    static int32_t lGetGrievanceLogEntries(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ceb5a0
    // DWARF: static int32 lGetGrievanceChangePerTurn(lua_State * L);
    static int32_t lGetGrievanceChangePerTurn(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ceb600
    // DWARF: static int32 lGetGrievanceChangeTooltip(lua_State * L);
    static int32_t lGetGrievanceChangeTooltip(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2ceb6c0
    IGameDiplomacy();
};

} // namespace xp2::GameCore::Lua::XP2
