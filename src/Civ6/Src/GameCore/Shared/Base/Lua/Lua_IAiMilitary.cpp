#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IAiMilitary.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedInstance.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/OperationEvaluator.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.parts/Military.inl"
#include "Reconstruction/src/GameCore/Definition/DefinitionCollectionWithTypeIndexIterators.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate1.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "Reconstruction/src/String/Base.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/String/Buffer.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/DefaultInline.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.parts/Military.auto.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"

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
