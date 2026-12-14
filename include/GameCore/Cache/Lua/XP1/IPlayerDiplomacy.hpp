#pragma once

#include "xp2/types.hpp"
#include "GameCore/Cache/Lua/IPlayerDiplomacy.hpp"

namespace GameCore::Cache::Lua::XP1 {

class IPlayerDiplomacy : public GameCore::Cache::Lua::IPlayerDiplomacy {
public:
    // XP2 declaration 0x280f2c0
    static void Register(lua_State * L);
    // XP2 declaration 0x280f330
    virtual void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x280f480
    static int32_t lGetAlliancePointsTooltip(lua_State * L);
public:
    // XP2 declaration 0x280f500
    IPlayerDiplomacy();
protected:
    // XP2 declaration 0x280f520
    static int32_t lGetAllianceLevel(lua_State * L);
    // XP2 declaration 0x280f530
    static int32_t lGetAllianceType(lua_State * L);
    // XP2 declaration 0x280f540
    static int32_t lGetAllianceTurnsThisLevel(lua_State * L);
    // XP2 declaration 0x280f550
    static int32_t lGetAllianceTurnsToNextLevel(lua_State * L);
    // XP2 declaration 0x280f560
    static int32_t lGetAllianceTurnsUntilExpiration(lua_State * L);
    // XP2 declaration 0x280f570
    static int32_t lGetAlliancePointsPerTurn(lua_State * L);
};

} // namespace GameCore::Cache::Lua::XP1
