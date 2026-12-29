#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IAiMilitary.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "CivTech/SDKSources/HavokScript/source/lua.h"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/OperationEvaluator.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/String/Common/String_Base.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_Buffer.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"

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

// Linux XP2 RVA 0x2c9fba0
void IAiMilitary::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Lua
