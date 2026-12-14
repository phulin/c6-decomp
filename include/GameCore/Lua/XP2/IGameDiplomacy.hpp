#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/IGameDiplomacy.hpp"

namespace GameCore::Lua::XP2 {

class IGameDiplomacy : public GameCore::Lua::IGameDiplomacy {
public:
    static void Register(lua_State * L);
    virtual void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x2ceb230
    static int32_t lGetGrievanceLogEntries(lua_State * L);
    // XP2 declaration 0x2ceb5a0
    static int32_t lGetGrievanceChangePerTurn(lua_State * L);
    // XP2 declaration 0x2ceb600
    static int32_t lGetGrievanceChangeTooltip(lua_State * L);
public:
    IGameDiplomacy();
};

} // namespace GameCore::Lua::XP2
