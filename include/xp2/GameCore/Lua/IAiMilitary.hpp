#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/ScopedInstance.hpp"

namespace xp2::GameCore::Lua {

class IAiMilitary : public GameCore::Lua::ScopedInstance<xp2::Type<"GameCore::Lua::IAiMilitary, GameCore::AI::Military">> {
public:
    // XP2 declaration 0x2c9f9b0
    // DWARF: static void PushMethods(lua_State * L, int t);
    static void PushMethods(xp2::Type<"lua_State"> * L, int t);
    // XP2 declaration 0x2c9fba0
    // DWARF: static void HandleMissingInstance(lua_State * L);
    static void HandleMissingInstance(xp2::Type<"lua_State"> * L);
protected:
    // XP2 declaration 0x2c9fbb0
    // DWARF: static int32 lHasOperationAgainst(lua_State * L);
    static int32_t lHasOperationAgainst(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2c9fbc0
    // DWARF: static int32 lPrepareForWarWith(lua_State * L);
    static int32_t lPrepareForWarWith(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2c9fbd0
    // DWARF: static int32 lAllowUnitConstruction(lua_State * L);
    static int32_t lAllowUnitConstruction(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2c9fbe0
    // DWARF: static int32 lCanConstructUnits(lua_State * L);
    static int32_t lCanConstructUnits(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2c9fbf0
    // DWARF: static int32 lSetRival(lua_State * L);
    static int32_t lSetRival(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2c9fc00
    // DWARF: static int32 lStartScriptedOperationWithTargetAndRally(lua_State * L);
    static int32_t lStartScriptedOperationWithTargetAndRally(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2c9fc10
    // DWARF: static int32 lStartScriptedOperation(lua_State * L);
    static int32_t lStartScriptedOperation(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2c9fc20
    // DWARF: static int32 lSetScriptedTargetAndRally(lua_State * L);
    static int32_t lSetScriptedTargetAndRally(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2c9fc30
    // DWARF: static int32 lSetScriptedOperationReady(lua_State * L);
    static int32_t lSetScriptedOperationReady(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2c9fc40
    // DWARF: static int32 lAddUnitToScriptedOperation(lua_State * L);
    static int32_t lAddUnitToScriptedOperation(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2c9fc50
    // DWARF: static int32 lScriptForceUpdateTargets(lua_State * L);
    static int32_t lScriptForceUpdateTargets(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2c9fe20
    static const char * GetTypeName();
};

} // namespace xp2::GameCore::Lua
