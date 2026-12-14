#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Cache/Lua/IPlayerDiplomacy.hpp"

namespace xp2::GameCore::Cache::Lua::XP1 {

class IPlayerDiplomacy : public GameCore::Cache::Lua::IPlayerDiplomacy {
public:
    // XP2 declaration 0x280f2c0
    // DWARF: static void Register(lua_State * L);
    static void Register(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x280f330
    // DWARF: virtual void PushMethods(lua_State * L, int t);
    virtual void PushMethods(xp2::Type<"lua_State"> * L, int t);
protected:
    // XP2 declaration 0x280f480
    // DWARF: static int32 lGetAlliancePointsTooltip(lua_State * L);
    static int32_t lGetAlliancePointsTooltip(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x280f500
    IPlayerDiplomacy();
protected:
    // XP2 declaration 0x280f520
    // DWARF: static int32 lGetAllianceLevel(lua_State * L);
    static int32_t lGetAllianceLevel(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x280f530
    // DWARF: static int32 lGetAllianceType(lua_State * L);
    static int32_t lGetAllianceType(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x280f540
    // DWARF: static int32 lGetAllianceTurnsThisLevel(lua_State * L);
    static int32_t lGetAllianceTurnsThisLevel(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x280f550
    // DWARF: static int32 lGetAllianceTurnsToNextLevel(lua_State * L);
    static int32_t lGetAllianceTurnsToNextLevel(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x280f560
    // DWARF: static int32 lGetAllianceTurnsUntilExpiration(lua_State * L);
    static int32_t lGetAllianceTurnsUntilExpiration(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x280f570
    // DWARF: static int32 lGetAlliancePointsPerTurn(lua_State * L);
    static int32_t lGetAlliancePointsPerTurn(xp2::Type<"lua_State"> * L);
};

} // namespace xp2::GameCore::Cache::Lua::XP1
