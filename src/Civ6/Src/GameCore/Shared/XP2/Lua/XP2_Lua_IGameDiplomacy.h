#pragma once

#include "Reconstruction/inc/Libraries.hpp"

struct lua_State;

#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IGameDiplomacy.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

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
