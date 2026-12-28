#include "GameCore/Lua/IAiMilitary.hpp"
#include "GameCore/AI/Military.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedInstance.inl"
#include "au/GameCore/Lua/IAiMilitary.cpp.h"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2c9fba0
void IAiMilitary::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x2c9fe20
const char * IAiMilitary::GetTypeName() { return "AiMilitary"; }

// Linux XP2 RVA 0x2c9f9b0
void IAiMilitary::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lHasOperationAgainst, 0, "lHasOperationAgainst", 0);
    lua_setfield(L, t, "HasOperationAgainst");
    hks_pushnamedcclosure(L, lPrepareForWarWith, 0, "lPrepareForWarWith", 0);
    lua_setfield(L, t, "PrepareForWarWith");
    hks_pushnamedcclosure(L, lAllowUnitConstruction, 0, "lAllowUnitConstruction", 0);
    lua_setfield(L, t, "AllowUnitConstruction");
    hks_pushnamedcclosure(L, lCanConstructUnits, 0, "lCanConstructUnits", 0);
    lua_setfield(L, t, "CanConstructUnits");
    hks_pushnamedcclosure(L, lSetRival, 0, "lSetRival", 0);
    lua_setfield(L, t, "SetRival");
    hks_pushnamedcclosure(L, lStartScriptedOperationWithTargetAndRally, 0, "lStartScriptedOperationWithTargetAndRally", 0);
    lua_setfield(L, t, "StartScriptedOperationWithTargetAndRally");
    hks_pushnamedcclosure(L, lStartScriptedOperation, 0, "lStartScriptedOperation", 0);
    lua_setfield(L, t, "StartScriptedOperation");
    hks_pushnamedcclosure(L, lSetScriptedTargetAndRally, 0, "lSetScriptedTargetAndRally", 0);
    lua_setfield(L, t, "SetScriptedTargetAndRally");
    hks_pushnamedcclosure(L, lSetScriptedOperationReady, 0, "lSetScriptedOperationReady", 0);
    lua_setfield(L, t, "SetScriptedOperationReady");
    hks_pushnamedcclosure(L, lAddUnitToScriptedOperation, 0, "lAddUnitToScriptedOperation", 0);
    lua_setfield(L, t, "AddUnitToScriptedOperation");
    hks_pushnamedcclosure(L, lScriptForceUpdateTargets, 0, "lScriptForceUpdateTargets", 0);
    lua_setfield(L, t, "ScriptForceUpdateTargets");
}

} // namespace GameCore::Lua

namespace GameCore::Lua {

// Linux XP2 RVA 0x2c9fc40
int32 IAiMilitary::lAddUnitToScriptedOperation(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::AI::Military::AddUnitToScriptedOperation);
}

// Linux XP2 RVA 0x2c9fbd0
int32 IAiMilitary::lAllowUnitConstruction(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::AI::Military::AllowUnitConstruction);
}

// Linux XP2 RVA 0x2c9fbe0
int32 IAiMilitary::lCanConstructUnits(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::AI::Military::CanConstructUnits);
}

// Linux XP2 RVA 0x2c9fbb0
int32 IAiMilitary::lHasOperationAgainst(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::AI::Military::HasOperationAgainst);
}

// Linux XP2 RVA 0x2c9fbc0
int32 IAiMilitary::lPrepareForWarWith(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::AI::Military::PrepareForWarWith);
}

// Linux XP2 RVA 0x2c9fc50
int32 IAiMilitary::lScriptForceUpdateTargets(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::AI::Military::ScriptForceUpdateTargets);
}

// Linux XP2 RVA 0x2c9fbf0
int32 IAiMilitary::lSetRival(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::AI::Military::SetRival);
}

// Linux XP2 RVA 0x2c9fc30
int32 IAiMilitary::lSetScriptedOperationReady(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::AI::Military::SetScriptedOperationReady);
}

// Linux XP2 RVA 0x2c9fc20
int32 IAiMilitary::lSetScriptedTargetAndRally(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::AI::Military::SetScriptedTargetAndRally);
}

// Linux XP2 RVA 0x2c9fc10
int32 IAiMilitary::lStartScriptedOperation(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::AI::Military::StartScriptedOperation);
}

// Linux XP2 RVA 0x2c9fc00
int32 IAiMilitary::lStartScriptedOperationWithTargetAndRally(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::AI::Military::StartScriptedOperationWithTargetAndRally);
}

} // namespace GameCore::Lua
