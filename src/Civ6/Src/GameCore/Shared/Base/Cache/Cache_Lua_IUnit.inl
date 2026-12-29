#pragma once

#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IUnit.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Instance.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Map_Instance.h"
namespace GameCore::Cache::Lua {
inline const char * IUnit::GetTypeName() { return "CacheUnit"; }
}
namespace GameCore::Cache::Lua {
inline int32 IUnit::lGetActionCharges(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Instance::GetActionCharges);
}
}
namespace GameCore::Cache::Lua {
inline int32 IUnit::lGetHeroClassType(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Instance::GetHeroClassType);
}
}
namespace GameCore::Cache::Lua {
inline int32 IUnit::lGetType(lua_State* L) {
    return lGetUnitType(L);
}
}
namespace GameCore::Cache::Lua {
inline int32 IUnit::lGetX(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Instance::GetX);
}
}
namespace GameCore::Cache::Lua {
inline int32 IUnit::lGetY(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Instance::GetY);
}
}
namespace GameCore::Cache::Lua {
inline int32 IUnit::lGetID(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Instance::GetID);
}
}
namespace GameCore::Cache::Lua {
inline int32 IUnit::lGetOwner(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Instance::GetOwner);
}
}
namespace GameCore::Cache::Lua {
inline int32 IUnit::lGetUnitType(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Instance::GetUnitType);
}
}
namespace GameCore::Cache::Lua {
inline int32 IUnit::lGetOriginalOwner(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Instance::GetOriginalOwner);
}
}
namespace GameCore::Cache::Lua {
inline int32 IUnit::lIsAutomated(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Instance::IsAutomated);
}
}
namespace GameCore::Cache::Lua {
inline int32 IUnit::lIsDelayedDeath(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Instance::IsDelayedDeath);
}
}
namespace GameCore::Cache::Lua {
inline int32 IUnit::lIsDead(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Instance::IsDead);
}
}
namespace GameCore::Cache::Lua {
inline int32 IUnit::lIsReadyToAutomate(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Instance::IsReadyToAutomate);
}
}
namespace GameCore::Cache::Lua {
inline int32 IUnit::lIsReadyToSelect(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Instance::IsReadyToSelect);
}
}
namespace GameCore::Cache::Lua {
inline int32 IUnit::lIsReadyToMove(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Instance::IsReadyToMove);
}
}
namespace GameCore::Cache::Lua {
inline int32 IUnit::lIsCannotAttack(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Instance::IsCannotAttack);
}
}
namespace GameCore::Cache::Lua {
inline int32 IUnit::lIsEmbarked(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Instance::IsEmbarked);
}
}
namespace GameCore::Cache::Lua {
inline int32 IUnit::lIsHuman(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Instance::IsHuman);
}
}
namespace GameCore::Cache::Lua {
inline int32 IUnit::lHasPendingOperations(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Instance::HasPendingOperations);
}
}
namespace GameCore::Cache::Lua {
inline int32 IUnit::lHasMovedIntoZOC(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Instance::HasMovedIntoZOC);
}
}
namespace GameCore::Cache::Lua {
inline int32 IUnit::lHasHiddenVisibility(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Instance::HasHiddenVisibility);
}
}
namespace GameCore::Cache::Lua {
inline int32 IUnit::lIgnoresZOC(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Instance::IgnoresZOC);
}
}
namespace GameCore::Cache::Lua {
inline int32 IUnit::lGetCombat(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Instance::GetCombat);
}
}
namespace GameCore::Cache::Lua {
inline int32 IUnit::lGetRangedCombat(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Instance::GetRangedCombat);
}
}
namespace GameCore::Cache::Lua {
inline int32 IUnit::lGetBombardCombat(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Instance::GetBombardCombat);
}
}
namespace GameCore::Cache::Lua {
inline int32 IUnit::lGetAntiAirCombat(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Instance::GetAntiAirCombat);
}
}
namespace GameCore::Cache::Lua {
inline int32 IUnit::lGetRange(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Instance::GetRange);
}
}
namespace GameCore::Cache::Lua {
inline int32 IUnit::lGetDamage(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Instance::GetDamage);
}
}
namespace GameCore::Cache::Lua {
inline int32 IUnit::lGetMaxDamage(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Instance::GetMaxDamage);
}
}
namespace GameCore::Cache::Lua {
inline int32 IUnit::lGetMaxMoves(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Instance::GetMaxMoves);
}
}
namespace GameCore::Cache::Lua {
inline int32 IUnit::lGetMovesRemaining(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Instance::GetMovesRemaining);
}
}
namespace GameCore::Cache::Lua {
inline int32 IUnit::lGetMovementMovesRemaining(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Instance::GetMovementMovesRemaining);
}
}
namespace GameCore::Cache::Lua {
inline int32 IUnit::lGetFormationMovesRemaining(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Instance::GetFormationMovesRemaining);
}
}
namespace GameCore::Cache::Lua {
inline int32 IUnit::lGetAttacksRemaining(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Instance::GetAttacksRemaining);
}
}
namespace GameCore::Cache::Lua {
inline int32 IUnit::lGetFormationMaxMoves(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Instance::GetFormationMaxMoves);
}
}
namespace GameCore::Cache::Lua {
inline int32 IUnit::lGetBuildCharges(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Instance::GetBuildCharges);
}
}
namespace GameCore::Cache::Lua {
inline int32 IUnit::lGetDisasterCharges(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Instance::GetDisasterCharges);
}
}
namespace GameCore::Cache::Lua {
inline int32 IUnit::lGetParkCharges(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Instance::GetParkCharges);
}
}
namespace GameCore::Cache::Lua {
inline int32 IUnit::lGetSpreadCharges(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Instance::GetSpreadCharges);
}
}
namespace GameCore::Cache::Lua {
inline int32 IUnit::lGetReligiousHealCharges(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Instance::GetReligiousHealCharges);
}
}
namespace GameCore::Cache::Lua {
inline int32 IUnit::lGetReligiousStrength(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Instance::GetReligiousStrength);
}
}
namespace GameCore::Cache::Lua {
inline int32 IUnit::lGetReligionType(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Instance::GetReligionType);
}
}
namespace GameCore::Cache::Lua {
inline int32 IUnit::lGetFortifyTurns(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Instance::GetFortifyTurns);
}
}
namespace GameCore::Cache::Lua {
inline int32 IUnit::lGetFormationUnitCount(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Instance::GetFormationUnitCount);
}
}
namespace GameCore::Cache::Lua {
inline int32 IUnit::lGetFormationID(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Instance::GetFormationID);
}
}
namespace GameCore::Cache::Lua {
inline int32 IUnit::lGetName(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Instance::GetName);
}
}
namespace GameCore::Cache::Lua {
inline int32 IUnit::lGetMilitaryFormation(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Instance::GetMilitaryFormation);
}
}
namespace GameCore::Cache::Lua {
inline int32 IUnit::lGetFormationClass(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Instance::GetFormationClass);
}
}
namespace GameCore::Cache::Lua {
inline int32 IUnit::lGetUpgradeCost(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Instance::GetUpgradeCost);
}
}
namespace GameCore::Cache::Lua {
inline int32 IUnit::lGetGreatWorkIndex(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Instance::GetGreatWorkIndex);
}
}
namespace GameCore::Cache::Lua {
inline int32 IUnit::lGetArchaeologyHomeCity(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Instance::GetArchaeologyHomeCity);
}
}
namespace GameCore::Cache::Lua {
inline int32 IUnit::lGetSpyOperation(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Instance::GetSpyOperation);
}
}
namespace GameCore::Cache::Lua {
inline int32 IUnit::lGetSpyOperationEndTurn(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Instance::GetSpyOperationEndTurn);
}
}
namespace GameCore::Cache::Lua {
inline int32 IUnit::lGetAirSlots(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Instance::GetAirSlots);
}
}
namespace GameCore::Cache::Lua {
inline int32 IUnit::lGetBarbarianTargetPlayer(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Instance::GetBarbarianTargetPlayer);
}
}
namespace GameCore::Cache::Lua {
inline int32 IUnit::lGetBarbarianTribeIndex(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Instance::GetBarbarianTribeIndex);
}
}
