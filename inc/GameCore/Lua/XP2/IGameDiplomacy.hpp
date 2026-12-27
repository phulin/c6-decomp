#pragma once

#include "Libraries.hpp"

struct lua_State;

#include "GameCore/Lua/IGameDiplomacy.hpp"
#include "int32.hpp"

namespace GameCore::Lua::XP2 {

class IGameDiplomacy : public GameCore::Lua::IGameDiplomacy {
public:
    // XP2 declaration 0x2ceb120
    static void Register(lua_State * L);
    // XP2 declaration 0x2ceb190
    virtual void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x2ceb230
    static int32 lGetGrievanceLogEntries(lua_State * L);
    // XP2 declaration 0x2ceb5a0
    static int32 lGetGrievanceChangePerTurn(lua_State * L);
    // XP2 declaration 0x2ceb600
    static int32 lGetGrievanceChangeTooltip(lua_State * L);
};

} // namespace GameCore::Lua::XP2
