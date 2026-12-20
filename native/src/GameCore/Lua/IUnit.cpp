#include "GameCore/Lua/IUnit.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Game/HeroesManager.hpp"
#include "GameCore/Lua/IUnitAbility.hpp"
#include "GameCore/Lua/IUnitExperience.hpp"
#include "GameCore/Lua/IUnitGreatPerson.hpp"
#include "GameCore/Lua/IUnitReligion.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Unit/Operations/Fortify.hpp"
#include "GameCore/Unit/Operations/HarvestResource.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedInstance.inl"
#include "GameCore/Lua/ScopedVirtualInstance.inl"
#include "GameCore/Unit/MovementModifiers.hpp"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cb5600
const char * IUnit::GetTypeName() { return "Unit"; }

// Linux XP2 RVA 0x2ce2ee0
void IUnit::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x2ce2f20
int32 IUnit::lIsHero(lua_State * L) {
    return BasicLuaMethod(L, &Unit::Instance::IsHero);
}

// Linux XP2 RVA 0x2ce1050
void IUnit::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lGetID, 0, "lGetID", 0);
    lua_setfield(L, t, "GetID");
    hks_pushnamedcclosure(L, lGetX, 0, "lGetX", 0);
    lua_setfield(L, t, "GetX");
    hks_pushnamedcclosure(L, lGetY, 0, "lGetY", 0);
    lua_setfield(L, t, "GetY");
    hks_pushnamedcclosure(L, lGetType, 0, "lGetType", 0);
    lua_setfield(L, t, "GetType");
    hks_pushnamedcclosure(L, lGetTypeHash, 0, "lGetTypeHash", 0);
    lua_setfield(L, t, "GetTypeHash");
    hks_pushnamedcclosure(L, lGetLocation, 0, "lGetLocation", 0);
    lua_setfield(L, t, "GetLocation");
    hks_pushnamedcclosure(L, lGetOwner, 0, "lGetOwner", 0);
    lua_setfield(L, t, "GetOwner");
    hks_pushnamedcclosure(L, lGetOriginalOwner, 0, "lGetOriginalOwner", 0);
    lua_setfield(L, t, "GetOriginalOwner");
    hks_pushnamedcclosure(L, lGetDamage, 0, "lGetDamage", 0);
    lua_setfield(L, t, "GetDamage");
    hks_pushnamedcclosure(L, lChangeDamage, 0, "lChangeDamage", 0);
    lua_setfield(L, t, "ChangeDamage");
    hks_pushnamedcclosure(L, lSetDamage, 0, "lSetDamage", 0);
    lua_setfield(L, t, "SetDamage");
    hks_pushnamedcclosure(L, lGetMaxDamage, 0, "lGetMaxDamage", 0);
    lua_setfield(L, t, "GetMaxDamage");
    hks_pushnamedcclosure(L, lGetMaxMoves, 0, "lGetMaxMoves", 0);
    lua_setfield(L, t, "GetMaxMoves");
    hks_pushnamedcclosure(L, lGetComponentID, 0, "lGetComponentID", 0);
    lua_setfield(L, t, "GetComponentID");
    hks_pushnamedcclosure(L, lGetExtraMoves, 0, "lGetExtraMoves", 0);
    lua_setfield(L, t, "GetExtraMoves");
    hks_pushnamedcclosure(L, lChangeExtraMoves, 0, "lChangeExtraMoves", 0);
    lua_setfield(L, t, "ChangeExtraMoves");
    hks_pushnamedcclosure(L, lGetMovesRemaining, 0, "lGetMovesRemaining", 0);
    lua_setfield(L, t, "GetMovesRemaining");
    hks_pushnamedcclosure(L, lChangeMovesRemaining, 0, "lChangeMovesRemaining", 0);
    lua_setfield(L, t, "ChangeMovesRemaining");
    hks_pushnamedcclosure(L, lGetName, 0, "lGetName", 0);
    lua_setfield(L, t, "GetName");
    hks_pushnamedcclosure(L, lGetDomain, 0, "lGetDomain", 0);
    lua_setfield(L, t, "GetDomain");
    hks_pushnamedcclosure(L, lGetExperience, 0, "lGetExperience", 0);
    lua_setfield(L, t, "GetExperience");
    hks_pushnamedcclosure(L, lSetFortifyTurns, 0, "lSetFortifyTurns", 0);
    lua_setfield(L, t, "SetFortifyTurns");
    hks_pushnamedcclosure(L, lGetFortifyTurns, 0, "lGetFortifyTurns", 0);
    lua_setfield(L, t, "GetFortifyTurns");
    hks_pushnamedcclosure(L, lGetUpgradeCost, 0, "lGetUpgradeCost", 0);
    lua_setfield(L, t, "GetUpgradeCost");
    hks_pushnamedcclosure(L, lIsGreatPerson, 0, "lIsGreatPerson", 0);
    lua_setfield(L, t, "IsGreatPerson");
    hks_pushnamedcclosure(L, lIsDelayedDeath, 0, "lIsDelayedDeath", 0);
    lua_setfield(L, t, "IsDelayedDeath");
    hks_pushnamedcclosure(L, lIsDead, 0, "lIsDead", 0);
    lua_setfield(L, t, "IsDead");
    hks_pushnamedcclosure(L, lIsReadyToAutomate, 0, "lIsReadyToAutomate", 0);
    lua_setfield(L, t, "IsReadyToAutomate");
    hks_pushnamedcclosure(L, lIsReadyToSelect, 0, "lIsReadyToSelect", 0);
    lua_setfield(L, t, "IsReadyToSelect");
    hks_pushnamedcclosure(L, lIsReadyToMove, 0, "lIsReadyToMove", 0);
    lua_setfield(L, t, "IsReadyToMove");
    hks_pushnamedcclosure(L, lIsEmbarked, 0, "lIsEmbarked", 0);
    lua_setfield(L, t, "IsEmbarked");
    hks_pushnamedcclosure(L, lIsHuman, 0, "lIsHuman", 0);
    lua_setfield(L, t, "IsHuman");
    hks_pushnamedcclosure(L, lHasPendingOperations, 0, "lHasPendingOperations", 0);
    lua_setfield(L, t, "HasPendingOperations");
    hks_pushnamedcclosure(L, lHasMovedIntoZOC, 0, "lHasMovedIntoZOC", 0);
    lua_setfield(L, t, "HasMovedIntoZOC");
    hks_pushnamedcclosure(L, lHasHiddenVisibility, 0, "lHasHiddenVisibility", 0);
    lua_setfield(L, t, "HasHiddenVisibility");
    hks_pushnamedcclosure(L, lIgnoresZOC, 0, "lIgnoresZOC", 0);
    lua_setfield(L, t, "IgnoresZOC");
    hks_pushnamedcclosure(L, lGetCombat, 0, "lGetCombat", 0);
    lua_setfield(L, t, "GetCombat");
    hks_pushnamedcclosure(L, lGetRangedCombat, 0, "lGetRangedCombat", 0);
    lua_setfield(L, t, "GetRangedCombat");
    hks_pushnamedcclosure(L, lGetBombardCombat, 0, "lGetBombardCombat", 0);
    lua_setfield(L, t, "GetBombardCombat");
    hks_pushnamedcclosure(L, lGetAntiAirCombat, 0, "lGetAntiAirCombat", 0);
    lua_setfield(L, t, "GetAntiAirCombat");
    hks_pushnamedcclosure(L, lGetRange, 0, "lGetRange", 0);
    lua_setfield(L, t, "GetRange");
    hks_pushnamedcclosure(L, lGetMovementMovesRemaining, 0, "lGetMovementMovesRemaining", 0);
    lua_setfield(L, t, "GetMovementMovesRemaining");
    hks_pushnamedcclosure(L, lGetFormationMovesRemaining, 0, "lGetFormationMovesRemaining", 0);
    lua_setfield(L, t, "GetFormationMovesRemaining");
    hks_pushnamedcclosure(L, lGetAttacksRemaining, 0, "lGetAttacksRemaining", 0);
    lua_setfield(L, t, "GetAttacksRemaining");
    hks_pushnamedcclosure(L, lGetFormationMaxMoves, 0, "lGetFormationMaxMoves", 0);
    lua_setfield(L, t, "GetFormationMaxMoves");
    hks_pushnamedcclosure(L, lGetBuildCharges, 0, "lGetBuildCharges", 0);
    lua_setfield(L, t, "GetBuildCharges");
    hks_pushnamedcclosure(L, lGetDisasterCharges, 0, "lGetDisasterCharges", 0);
    lua_setfield(L, t, "GetDisasterCharges");
    hks_pushnamedcclosure(L, lGetParkCharges, 0, "lGetParkCharges", 0);
    lua_setfield(L, t, "GetParkCharges");
    hks_pushnamedcclosure(L, lGetActionCharges, 0, "lGetActionCharges", 0);
    lua_setfield(L, t, "GetActionCharges");
    hks_pushnamedcclosure(L, lSetActionCharges, 0, "lSetActionCharges", 0);
    lua_setfield(L, t, "SetActionCharges");
    hks_pushnamedcclosure(L, lChangeActionCharges, 0, "lChangeActionCharges", 0);
    lua_setfield(L, t, "ChangeActionCharges");
    hks_pushnamedcclosure(L, lIsHero, 0, "lIsHero", 0);
    lua_setfield(L, t, "IsHero");
    hks_pushnamedcclosure(L, lGetHeroClassType, 0, "lGetHeroClassType", 0);
    lua_setfield(L, t, "GetHeroClassType");
    hks_pushnamedcclosure(L, lGetMilitaryFormation, 0, "lGetMilitaryFormation", 0);
    lua_setfield(L, t, "GetMilitaryFormation");
    hks_pushnamedcclosure(L, lSetMilitaryFormation, 0, "lSetMilitaryFormation", 0);
    lua_setfield(L, t, "SetMilitaryFormation");
    hks_pushnamedcclosure(L, lGetFormationClass, 0, "lGetFormationClass", 0);
    lua_setfield(L, t, "GetFormationClass");
    hks_pushnamedcclosure(L, lGetFormationUnitCount, 0, "lGetFormationUnitCount", 0);
    lua_setfield(L, t, "GetFormationUnitCount");
    hks_pushnamedcclosure(L, lGetFormationID, 0, "lGetFormationID", 0);
    lua_setfield(L, t, "GetFormationID");
    hks_pushnamedcclosure(L, lGetFormationUnits, 0, "lGetFormationUnits", 0);
    lua_setfield(L, t, "GetFormationUnits");
    hks_pushnamedcclosure(L, lGetFormationUnitIDs, 0, "lGetFormationUnitIDs", 0);
    lua_setfield(L, t, "GetFormationUnitIDs");
    hks_pushnamedcclosure(L, lGetReligion, 0, "lGetReligion", 0);
    lua_setfield(L, t, "GetReligion");
    hks_pushnamedcclosure(L, lGetAbility, 0, "lGetAbility", 0);
    lua_setfield(L, t, "GetAbility");
    hks_pushnamedcclosure(L, lGetGreatPerson, 0, "lGetGreatPerson", 0);
    lua_setfield(L, t, "GetGreatPerson");
    hks_pushnamedcclosure(L, lGetProperty, 0, "lGetProperty", 0);
    lua_setfield(L, t, "GetProperty");
    hks_pushnamedcclosure(L, lGetProperties, 0, "lGetProperties", 0);
    lua_setfield(L, t, "GetProperties");
    hks_pushnamedcclosure(L, lSetProperty, 0, "lSetProperty", 0);
    lua_setfield(L, t, "SetProperty");
    hks_pushnamedcclosure(L, lGetOperationType, 0, "lGetOperationType", 0);
    lua_setfield(L, t, "GetOperationType");
    hks_pushnamedcclosure(L, lGetOperationParameter, 0, "lGetOperationParameter", 0);
    lua_setfield(L, t, "GetOperationParameter");
    hks_pushnamedcclosure(L, lGetParentID, 0, "lGetParentID", 0);
    lua_setfield(L, t, "GetParentID");
    hks_pushnamedcclosure(L, lGetChildIDs, 0, "lGetChildIDs", 0);
    lua_setfield(L, t, "GetChildIDs");
}

// Linux XP2 RVA 0x2ce1fb0
int32 IUnit::lChangeExtraMoves(lua_State* L) {
    auto* unit = GetInstance(L, 1, true);
    const int delta = int(lua_tointeger(L, 2));
    unit->EditMovementModifiers().ChangeExtraMoves(delta);
    return 1; // No push. XP2 returns the current top of the stack.
}

// Linux XP2 RVA 0x2ce2a70
int32 IUnit::lGetGreatPerson(lua_State* L) {
    auto* unit = GetInstance(L, 1, true);
    IUnitGreatPerson::Push(L, &unit->EditGreatPerson());
    return 1;
}

// Linux XP2 RVA 0x2ce2190
int32 IUnit::lIsGreatPerson(lua_State* L) {
    auto* unit = GetInstance(L, 1, true);
    lua_pushboolean(L, unit->IsGreatPerson());
    return 1;
}

// Linux XP2 RVA 0x2ce2280
int32 IUnit::lIsReadyToMove(lua_State* L) {
    lua_pushboolean(L, GetInstance(L, 1, true)->IsReadyToMove());
    return 1;
}

// Linux XP2 RVA 0x2ce2340
int32 IUnit::lHasMovedIntoZOC(lua_State* L) {
    lua_pushboolean(L, GetInstance(L, 1, true)->HasMovedIntoZOC());
    return 1;
}

// Linux XP2 RVA 0x2ce2a10
int32 IUnit::lGetReligion(lua_State* L) {
    auto* unit = GetInstance(L, 1, true);
    IUnitReligion::Push(L, &unit->EditReligion());
    return 1;
}

// Linux XP2 RVA 0x2ce2a40
int32 IUnit::lGetAbility(lua_State* L) {
    IUnitAbility::Push(L, GetInstance(L, 1, true));
    return 1;
}

// Linux XP2 RVA 0x2ce2050
int32 IUnit::lGetName(lua_State* L) {
    lua_pushstring(L, GetInstance(L, 1, true)->GetName());
    return 1;
}

} // namespace GameCore::Lua
