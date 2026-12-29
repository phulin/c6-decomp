#pragma once

#include "Reconstruction/inc/Libraries.hpp"

struct lua_State;

#include "Civ6/Src/GameCore/Shared/XP1/Cache/XP1_Cache_Lua_IGameDiplomacy.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

namespace GameCore::Cache::Lua::XP2 {

class IGameDiplomacy : public GameCore::Cache::Lua::XP1::IGameDiplomacy {
public:
    // XP2 declaration 0x28129b0
    static void Register(lua_State * L);
    // XP2 declaration 0x2812a20
    virtual void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x2812ac0
    static int32 lGetGrievanceLogEntries(lua_State * L);
    // XP2 declaration 0x2812e30
    static int32 lGetGrievanceChangePerTurn(lua_State * L);
    // XP2 declaration 0x2812e90
    static int32 lGetGrievanceChangeTooltip(lua_State * L);
};

} // namespace GameCore::Cache::Lua::XP2
