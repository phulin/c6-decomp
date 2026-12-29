#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IAiMilitary.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedInstance.parts/ScopedInstance.inl"
#include "au/GameCore/Lua/IAiMilitary.cpp.h"

namespace GameCore::Lua {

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
