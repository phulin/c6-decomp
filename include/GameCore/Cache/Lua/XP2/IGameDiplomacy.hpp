#pragma once

#include "xp2/types.hpp"
#include "GameCore/Cache/Lua/XP1/IGameDiplomacy.hpp"

namespace GameCore::Cache::Lua::XP2 {

class IGameDiplomacy : public GameCore::Cache::Lua::XP1::IGameDiplomacy {
public:
    // XP2 declaration 0x28129b0
    static void Register(lua_State * L);
    // XP2 declaration 0x2812a20
    virtual void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x2812ac0
    static int32_t lGetGrievanceLogEntries(lua_State * L);
    // XP2 declaration 0x2812e30
    static int32_t lGetGrievanceChangePerTurn(lua_State * L);
    // XP2 declaration 0x2812e90
    static int32_t lGetGrievanceChangeTooltip(lua_State * L);
public:
    // XP2 declaration 0x2812f50
    IGameDiplomacy();
};

} // namespace GameCore::Cache::Lua::XP2
