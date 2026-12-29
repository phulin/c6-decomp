#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::AI { class Military; }
struct lua_State;

#include "Civ6/Src/GameCore/Shared/Lua_ScopedInstance.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

namespace GameCore::Lua {

class IAiMilitary : public GameCore::Lua::ScopedInstance<GameCore::Lua::IAiMilitary, GameCore::AI::Military> {
public:
    // XP2 declaration 0x2c9f9b0
    static void PushMethods(lua_State * L, int t);
    // XP2 declaration 0x2c9fba0
    static void HandleMissingInstance(lua_State * L);
    // XP2 declaration 0x2c9fe20
    static const char * GetTypeName();
protected:
    // XP2 declaration 0x2c9fbb0
    static int32 lHasOperationAgainst(lua_State * L);
    // XP2 declaration 0x2c9fbc0
    static int32 lPrepareForWarWith(lua_State * L);
    // XP2 declaration 0x2c9fbd0
    static int32 lAllowUnitConstruction(lua_State * L);
    // XP2 declaration 0x2c9fbe0
    static int32 lCanConstructUnits(lua_State * L);
    // XP2 declaration 0x2c9fbf0
    static int32 lSetRival(lua_State * L);
    // XP2 declaration 0x2c9fc00
    static int32 lStartScriptedOperationWithTargetAndRally(lua_State * L);
    // XP2 declaration 0x2c9fc10
    static int32 lStartScriptedOperation(lua_State * L);
    // XP2 declaration 0x2c9fc20
    static int32 lSetScriptedTargetAndRally(lua_State * L);
    // XP2 declaration 0x2c9fc30
    static int32 lSetScriptedOperationReady(lua_State * L);
    // XP2 declaration 0x2c9fc40
    static int32 lAddUnitToScriptedOperation(lua_State * L);
    // XP2 declaration 0x2c9fc50
    static int32 lScriptForceUpdateTargets(lua_State * L);
};

} // namespace GameCore::Lua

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
