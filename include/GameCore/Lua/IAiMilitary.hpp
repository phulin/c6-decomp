#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/ScopedInstance.hpp"

namespace GameCore::Lua {

class IAiMilitary : public GameCore::Lua::ScopedInstance<GameCore::Lua::IAiMilitary, GameCore::AI::Military> {
public:
    // XP2 declaration 0x2c9f9b0
    static void PushMethods(lua_State * L, int t);
    // Linux XP2 RVA 0x2c9fba0
    static void HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }
protected:
    // XP2 declaration 0x2c9fbb0
    static int32_t lHasOperationAgainst(lua_State * L);
    // XP2 declaration 0x2c9fbc0
    static int32_t lPrepareForWarWith(lua_State * L);
    // XP2 declaration 0x2c9fbd0
    static int32_t lAllowUnitConstruction(lua_State * L);
    // XP2 declaration 0x2c9fbe0
    static int32_t lCanConstructUnits(lua_State * L);
    // XP2 declaration 0x2c9fbf0
    static int32_t lSetRival(lua_State * L);
    // XP2 declaration 0x2c9fc00
    static int32_t lStartScriptedOperationWithTargetAndRally(lua_State * L);
    // XP2 declaration 0x2c9fc10
    static int32_t lStartScriptedOperation(lua_State * L);
    // XP2 declaration 0x2c9fc20
    static int32_t lSetScriptedTargetAndRally(lua_State * L);
    // XP2 declaration 0x2c9fc30
    static int32_t lSetScriptedOperationReady(lua_State * L);
    // XP2 declaration 0x2c9fc40
    static int32_t lAddUnitToScriptedOperation(lua_State * L);
    // XP2 declaration 0x2c9fc50
    static int32_t lScriptForceUpdateTargets(lua_State * L);
public:
    // Linux XP2 RVA 0x2c9fe20
    static const char* GetTypeName() { return "AiMilitary"; }
};

} // namespace GameCore::Lua
