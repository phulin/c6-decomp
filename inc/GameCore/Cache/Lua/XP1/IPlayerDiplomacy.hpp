#pragma once

#include "Libraries.hpp"

struct lua_State;

#include "GameCore/Cache/Lua/IPlayerDiplomacy.hpp"
#include "int32.hpp"

namespace GameCore::Cache::Lua::XP1 {

class IPlayerDiplomacy : public GameCore::Cache::Lua::IPlayerDiplomacy {
public:
    // XP2 declaration 0x280f2c0
    static void Register(lua_State * L);
    // XP2 declaration 0x280f330
    virtual void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x280f520
    static int32 lGetAllianceLevel(lua_State * L);
    // XP2 declaration 0x280f530
    static int32 lGetAllianceType(lua_State * L);
    // XP2 declaration 0x280f550
    static int32 lGetAllianceTurnsToNextLevel(lua_State * L);
    // XP2 declaration 0x280f540
    static int32 lGetAllianceTurnsThisLevel(lua_State * L);
    // XP2 declaration 0x280f560
    static int32 lGetAllianceTurnsUntilExpiration(lua_State * L);
    // XP2 declaration 0x280f570
    static int32 lGetAlliancePointsPerTurn(lua_State * L);
    // XP2 declaration 0x280f480
    static int32 lGetAlliancePointsTooltip(lua_State * L);
};

} // namespace GameCore::Cache::Lua::XP1
