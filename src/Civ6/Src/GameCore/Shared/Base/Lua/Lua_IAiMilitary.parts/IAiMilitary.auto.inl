#pragma once
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IAiMilitary.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.h"
namespace GameCore::Lua {
inline void IAiMilitary::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
namespace GameCore::Lua {
inline const char * IAiMilitary::GetTypeName() { return "AiMilitary"; }
}
namespace GameCore::Lua {
inline int32 IAiMilitary::lAddUnitToScriptedOperation(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::AI::Military::AddUnitToScriptedOperation);
}
}
namespace GameCore::Lua {
inline int32 IAiMilitary::lAllowUnitConstruction(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::AI::Military::AllowUnitConstruction);
}
}
namespace GameCore::Lua {
inline int32 IAiMilitary::lCanConstructUnits(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::AI::Military::CanConstructUnits);
}
}
namespace GameCore::Lua {
inline int32 IAiMilitary::lHasOperationAgainst(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::AI::Military::HasOperationAgainst);
}
}
namespace GameCore::Lua {
inline int32 IAiMilitary::lPrepareForWarWith(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::AI::Military::PrepareForWarWith);
}
}
namespace GameCore::Lua {
inline int32 IAiMilitary::lScriptForceUpdateTargets(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::AI::Military::ScriptForceUpdateTargets);
}
}
namespace GameCore::Lua {
inline int32 IAiMilitary::lSetRival(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::AI::Military::SetRival);
}
}
namespace GameCore::Lua {
inline int32 IAiMilitary::lSetScriptedOperationReady(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::AI::Military::SetScriptedOperationReady);
}
}
namespace GameCore::Lua {
inline int32 IAiMilitary::lSetScriptedTargetAndRally(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::AI::Military::SetScriptedTargetAndRally);
}
}
namespace GameCore::Lua {
inline int32 IAiMilitary::lStartScriptedOperation(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::AI::Military::StartScriptedOperation);
}
}
namespace GameCore::Lua {
inline int32 IAiMilitary::lStartScriptedOperationWithTargetAndRally(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::AI::Military::StartScriptedOperationWithTargetAndRally);
}
}
