#include "GameCore/Cache/Lua/IUnit.hpp"
#include "Platform/Memory.hpp"
#include "GameCore/Cache/Unit/Instance.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.inl"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x276ff50
const char * IUnit::GetTypeName() { return "CacheUnit"; }

// Linux XP2 RVA 0x27ace00
void IUnit::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x27acd90
void IUnit::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IUnit.cpp",
            38, 51, 0) IUnit());
    }
}

// Linux XP2 RVA 0x27ace10
void IUnit::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lGetX, 0, "lGetX", 0);
    lua_setfield(L, t, "GetX");
    hks_pushnamedcclosure(L, lGetY, 0, "lGetY", 0);
    lua_setfield(L, t, "GetY");
    hks_pushnamedcclosure(L, lGetLocation, 0, "lGetLocation", 0);
    lua_setfield(L, t, "GetLocation");
    hks_pushnamedcclosure(L, lGetPlotId, 0, "lGetPlotId", 0);
    lua_setfield(L, t, "GetPlotId");
    hks_pushnamedcclosure(L, lGetArchaeology, 0, "lGetArchaeology", 0);
    lua_setfield(L, t, "GetArchaeology");
    hks_pushnamedcclosure(L, lGetExperience, 0, "lGetExperience", 0);
    lua_setfield(L, t, "GetExperience");
    hks_pushnamedcclosure(L, lGetAbility, 0, "lGetAbility", 0);
    lua_setfield(L, t, "GetAbility");
    hks_pushnamedcclosure(L, lGetGreatPerson, 0, "lGetGreatPerson", 0);
    lua_setfield(L, t, "GetGreatPerson");
    hks_pushnamedcclosure(L, lGetTrade, 0, "lGetTrade", 0);
    lua_setfield(L, t, "GetTrade");
    hks_pushnamedcclosure(L, lGetID, 0, "lGetID", 0);
    lua_setfield(L, t, "GetID");
    hks_pushnamedcclosure(L, lGetOwner, 0, "lGetOwner", 0);
    lua_setfield(L, t, "GetOwner");
    hks_pushnamedcclosure(L, lGetComponentID, 0, "lGetComponentID", 0);
    lua_setfield(L, t, "GetComponentID");
    hks_pushnamedcclosure(L, lGetUnitType, 0, "lGetUnitType", 0);
    lua_setfield(L, t, "GetUnitType");
    hks_pushnamedcclosure(L, lGetType, 0, "lGetType", 0);
    lua_setfield(L, t, "GetType");
    hks_pushnamedcclosure(L, lGetOriginalOwner, 0, "lGetOriginalOwner", 0);
    lua_setfield(L, t, "GetOriginalOwner");
    hks_pushnamedcclosure(L, lIsAutomated, 0, "lIsAutomated", 0);
    lua_setfield(L, t, "IsAutomated");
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
    hks_pushnamedcclosure(L, lIsCannotAttack, 0, "lIsCannotAttack", 0);
    lua_setfield(L, t, "IsCannotAttack");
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
    hks_pushnamedcclosure(L, lGetDamage, 0, "lGetDamage", 0);
    lua_setfield(L, t, "GetDamage");
    hks_pushnamedcclosure(L, lGetMaxDamage, 0, "lGetMaxDamage", 0);
    lua_setfield(L, t, "GetMaxDamage");
    hks_pushnamedcclosure(L, lGetMaxMoves, 0, "lGetMaxMoves", 0);
    lua_setfield(L, t, "GetMaxMoves");
    hks_pushnamedcclosure(L, lGetMovesRemaining, 0, "lGetMovesRemaining", 0);
    lua_setfield(L, t, "GetMovesRemaining");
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
    hks_pushnamedcclosure(L, lGetSpreadCharges, 0, "lGetSpreadCharges", 0);
    lua_setfield(L, t, "GetSpreadCharges");
    hks_pushnamedcclosure(L, lGetReligiousHealCharges, 0, "lGetReligiousHealCharges", 0);
    lua_setfield(L, t, "GetReligiousHealCharges");
    hks_pushnamedcclosure(L, lGetActionCharges, 0, "lGetActionCharges", 0);
    lua_setfield(L, t, "GetActionCharges");
    hks_pushnamedcclosure(L, lGetReligiousStrength, 0, "lGetReligiousStrength", 0);
    lua_setfield(L, t, "GetReligiousStrength");
    hks_pushnamedcclosure(L, lGetReligionType, 0, "lGetReligionType", 0);
    lua_setfield(L, t, "GetReligionType");
    hks_pushnamedcclosure(L, lGetFortifyTurns, 0, "lGetFortifyTurns", 0);
    lua_setfield(L, t, "GetFortifyTurns");
    hks_pushnamedcclosure(L, lGetFormationUnitCount, 0, "lGetFormationUnitCount", 0);
    lua_setfield(L, t, "GetFormationUnitCount");
    hks_pushnamedcclosure(L, lGetFormationID, 0, "lGetFormationID", 0);
    lua_setfield(L, t, "GetFormationID");
    hks_pushnamedcclosure(L, lGetHeroClassType, 0, "lGetHeroClassType", 0);
    lua_setfield(L, t, "GetHeroClassType");
    hks_pushnamedcclosure(L, lGetName, 0, "lGetName", 0);
    lua_setfield(L, t, "GetName");
    hks_pushnamedcclosure(L, lGetProperty, 0, "lGetProperty", 0);
    lua_setfield(L, t, "GetProperty");
    hks_pushnamedcclosure(L, lGetProperties, 0, "lGetProperties", 0);
    lua_setfield(L, t, "GetProperties");
    hks_pushnamedcclosure(L, lGetMilitaryFormation, 0, "lGetMilitaryFormation", 0);
    lua_setfield(L, t, "GetMilitaryFormation");
    hks_pushnamedcclosure(L, lGetFormationClass, 0, "lGetFormationClass", 0);
    lua_setfield(L, t, "GetFormationClass");
    hks_pushnamedcclosure(L, lGetUpgradeCost, 0, "lGetUpgradeCost", 0);
    lua_setfield(L, t, "GetUpgradeCost");
    hks_pushnamedcclosure(L, lGetGreatWorkIndex, 0, "lGetGreatWorkIndex", 0);
    lua_setfield(L, t, "GetGreatWorkIndex");
    hks_pushnamedcclosure(L, lGetArchaeologyHomeCity, 0, "lGetArchaeologyHomeCity", 0);
    lua_setfield(L, t, "GetArchaeologyHomeCity");
    hks_pushnamedcclosure(L, lGetSpyOperation, 0, "lGetSpyOperation", 0);
    lua_setfield(L, t, "GetSpyOperation");
    hks_pushnamedcclosure(L, lGetSpyOperationEndTurn, 0, "lGetSpyOperationEndTurn", 0);
    lua_setfield(L, t, "GetSpyOperationEndTurn");
    hks_pushnamedcclosure(L, lGetLootName, 0, "lGetLootName", 0);
    lua_setfield(L, t, "GetLootName");
    hks_pushnamedcclosure(L, lGetPursuingSpyName, 0, "lGetPursuingSpyName", 0);
    lua_setfield(L, t, "GetPursuingSpyName");
    hks_pushnamedcclosure(L, lGetAirUnits, 0, "lGetAirUnits", 0);
    lua_setfield(L, t, "GetAirUnits");
    hks_pushnamedcclosure(L, lGetAirSlots, 0, "lGetAirSlots", 0);
    lua_setfield(L, t, "GetAirSlots");
    hks_pushnamedcclosure(L, lGetBarbarianTargetPlayer, 0, "lGetBarbarianTargetPlayer", 0);
    lua_setfield(L, t, "GetBarbarianTargetPlayer");
    hks_pushnamedcclosure(L, lGetBarbarianTribeIndex, 0, "lGetBarbarianTribeIndex", 0);
    lua_setfield(L, t, "GetBarbarianTribeIndex");
}

} // namespace GameCore::Cache::Lua
