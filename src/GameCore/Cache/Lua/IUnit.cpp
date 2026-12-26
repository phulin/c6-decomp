#include "GameCore/Cache/Lua/IUnit.hpp"
#include "Platform/Memory.hpp"
#include "GameCore/Cache/Unit/Instance.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Cache/Context/Functions.hpp"
#include "GameCore/Cache/Map/Instance.hpp"
#include "GameCore/Lua/Utility/Functions.hpp"
#include "GameCore/Context/ScriptSystem.inl"
#include "GameCore/Interfaces/IScriptSystem1.hpp"
#include "Types/Vector.inl"
#include "GameCore/Cache/Lua/IUnitAbility.hpp"
#include "GameCore/Cache/Lua/IUnitArchaeology.hpp"
#include "GameCore/Cache/Lua/IUnitExperience.hpp"
#include "GameCore/Cache/Lua/IUnitGreatPerson.hpp"
#include "GameCore/Cache/Lua/IUnitTrade.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "Lua/Details/Functions.hpp"
#include "Localization/String.hpp"
#include "GameCore/Lua/MethodWrapper.inl"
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

// Linux XP2 RVA 0x27ada00
int32 IUnit::lGetLocation(lua_State* L) {
    ::Lua::Details::Push(L, GetInstance(L, 1, true)->GetLocation());
    return 1;
}

// Linux XP2 RVA 0x27ada40
int32 IUnit::lGetPlotId(lua_State* L) {
    auto* unit = GetInstance(L, 1, true);
    lua_pushinteger(L, Cache::Context::GetMap().GetPlotIndex(unit->GetLocation()));
    return 1;
}

// Linux XP2 RVA 0x27adaa0
int32 IUnit::lGetArchaeology(lua_State* L) {
    IUnitArchaeology::Push(L, const_cast<Unit::Archaeology*>(&GetInstance(L, 1, true)->GetArchaeology()));
    return 1;
}

// Linux XP2 RVA 0x27adad0
int32 IUnit::lGetExperience(lua_State* L) {
    IUnitExperience::Push(L, const_cast<Unit::Experience*>(&GetInstance(L, 1, true)->GetExperience()));
    return 1;
}

// Linux XP2 RVA 0x27adb00
int32 IUnit::lGetAbility(lua_State* L) {
    IUnitAbility::Push(L, const_cast<Unit::Ability*>(&GetInstance(L, 1, true)->GetAbility()));
    return 1;
}

// Linux XP2 RVA 0x27adb30
int32 IUnit::lGetGreatPerson(lua_State* L) {
    IUnitGreatPerson::Push(L, const_cast<Unit::GreatPerson*>(&GetInstance(L, 1, true)->GetGreatPerson()));
    return 1;
}

// Linux XP2 RVA 0x27adb60
int32 IUnit::lGetTrade(lua_State* L) {
    IUnitTrade::Push(L, const_cast<Unit::Trade*>(&GetInstance(L, 1, true)->GetTrade()));
    return 1;
}

// Linux XP2 RVA 0x27adb90
int32 IUnit::lGetComponentID(lua_State* L) {
    ::Lua::Details::Push(L, GetInstance(L, 1, true)->GetComponentID());
    return 1;
}

// Linux XP2 RVA 0x27adbd0
int32 IUnit::lGetType(lua_State* L) {
    return lGetUnitType(L);
}

// Linux XP2 RVA 0x27adbe0
int32 IUnit::lGetProperty(lua_State* L) {
    return GameCore::Lua::Utility::GetProperty(L, 2, GetInstance(L, 1, true)->GetProperties());
}

// Linux XP2 RVA 0x27adc10
int32 IUnit::lGetProperties(lua_State* L) {
    const auto& properties = GetInstance(L, 1, true)->GetProperties();
    GameCore::Context::Globals::GetScriptSystem()->PushDataVariantMap(L, properties, true);
    return 1;
}

// Linux XP2 RVA 0x27adc60
int32 IUnit::lGetLootName(lua_State* L) {
    lua_pushstring(L, GetInstance(L, 1, true)->GetLootName().toUTF8());
    return 1;
}

// Linux XP2 RVA 0x27adcd0
int32 IUnit::lGetPursuingSpyName(lua_State* L) {
    lua_pushstring(L, GetInstance(L, 1, true)->GetPursuingSpyName().toUTF8());
    return 1;
}

// Linux XP2 RVA 0x27add40
int32 IUnit::lGetAirUnits(lua_State* L) {
    auto* unit = GetInstance(L, 1, true);
    eastl::vector<const Unit::Instance*> airUnits;
    lua_pushboolean(L, unit->GetAirUnits(&airUnits));
    lua_createtable(L, airUnits.size(), 0);
    int index = 1;
    for (auto airUnit = airUnits.begin(); airUnit != airUnits.end(); ++airUnit) {
        Push(L, const_cast<Unit::Instance*>(*airUnit));
        lua_rawseti(L, -2, index++);
    }
    return 2;
}

// Linux XP2 RVA 0x27ade40
int32 IUnit::lGetX(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Instance::GetX);
}

// Linux XP2 RVA 0x27ade50
int32 IUnit::lGetY(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Instance::GetY);
}

// Linux XP2 RVA 0x27ade60
int32 IUnit::lGetID(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Instance::GetID);
}

// Linux XP2 RVA 0x27ade70
int32 IUnit::lGetOwner(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Instance::GetOwner);
}

// Linux XP2 RVA 0x27ade80
int32 IUnit::lGetUnitType(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Instance::GetUnitType);
}

// Linux XP2 RVA 0x27ade90
int32 IUnit::lGetOriginalOwner(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Instance::GetOriginalOwner);
}

// Linux XP2 RVA 0x27adea0
int32 IUnit::lIsAutomated(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Instance::IsAutomated);
}

// Linux XP2 RVA 0x27adeb0
int32 IUnit::lIsDelayedDeath(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Instance::IsDelayedDeath);
}

// Linux XP2 RVA 0x27adec0
int32 IUnit::lIsDead(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Instance::IsDead);
}

// Linux XP2 RVA 0x27aded0
int32 IUnit::lIsReadyToAutomate(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Instance::IsReadyToAutomate);
}

// Linux XP2 RVA 0x27adee0
int32 IUnit::lIsReadyToSelect(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Instance::IsReadyToSelect);
}

// Linux XP2 RVA 0x27adef0
int32 IUnit::lIsReadyToMove(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Instance::IsReadyToMove);
}

// Linux XP2 RVA 0x27adf00
int32 IUnit::lIsCannotAttack(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Instance::IsCannotAttack);
}

// Linux XP2 RVA 0x27adf10
int32 IUnit::lIsEmbarked(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Instance::IsEmbarked);
}

// Linux XP2 RVA 0x27adf20
int32 IUnit::lIsHuman(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Instance::IsHuman);
}

// Linux XP2 RVA 0x27adf30
int32 IUnit::lHasPendingOperations(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Instance::HasPendingOperations);
}

// Linux XP2 RVA 0x27adf40
int32 IUnit::lHasMovedIntoZOC(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Instance::HasMovedIntoZOC);
}

// Linux XP2 RVA 0x27adf50
int32 IUnit::lHasHiddenVisibility(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Instance::HasHiddenVisibility);
}

// Linux XP2 RVA 0x27adf60
int32 IUnit::lIgnoresZOC(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Instance::IgnoresZOC);
}

// Linux XP2 RVA 0x27adf70
int32 IUnit::lGetCombat(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Instance::GetCombat);
}

// Linux XP2 RVA 0x27adf80
int32 IUnit::lGetRangedCombat(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Instance::GetRangedCombat);
}

// Linux XP2 RVA 0x27adf90
int32 IUnit::lGetBombardCombat(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Instance::GetBombardCombat);
}

// Linux XP2 RVA 0x27adfa0
int32 IUnit::lGetAntiAirCombat(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Instance::GetAntiAirCombat);
}

// Linux XP2 RVA 0x27adfb0
int32 IUnit::lGetRange(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Instance::GetRange);
}

// Linux XP2 RVA 0x27adfc0
int32 IUnit::lGetDamage(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Instance::GetDamage);
}

// Linux XP2 RVA 0x27adfd0
int32 IUnit::lGetMaxDamage(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Instance::GetMaxDamage);
}

// Linux XP2 RVA 0x27adfe0
int32 IUnit::lGetMaxMoves(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Instance::GetMaxMoves);
}

// Linux XP2 RVA 0x27adff0
int32 IUnit::lGetMovesRemaining(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Instance::GetMovesRemaining);
}

// Linux XP2 RVA 0x27ae000
int32 IUnit::lGetMovementMovesRemaining(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Instance::GetMovementMovesRemaining);
}

// Linux XP2 RVA 0x27ae010
int32 IUnit::lGetFormationMovesRemaining(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Instance::GetFormationMovesRemaining);
}

// Linux XP2 RVA 0x27ae020
int32 IUnit::lGetAttacksRemaining(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Instance::GetAttacksRemaining);
}

// Linux XP2 RVA 0x27ae030
int32 IUnit::lGetFormationMaxMoves(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Instance::GetFormationMaxMoves);
}

// Linux XP2 RVA 0x27ae040
int32 IUnit::lGetBuildCharges(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Instance::GetBuildCharges);
}

// Linux XP2 RVA 0x27ae050
int32 IUnit::lGetDisasterCharges(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Instance::GetDisasterCharges);
}

// Linux XP2 RVA 0x27ae060
int32 IUnit::lGetParkCharges(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Instance::GetParkCharges);
}

// Linux XP2 RVA 0x27ae070
int32 IUnit::lGetSpreadCharges(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Instance::GetSpreadCharges);
}

// Linux XP2 RVA 0x27ae080
int32 IUnit::lGetReligiousHealCharges(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Instance::GetReligiousHealCharges);
}

// Linux XP2 RVA 0x27ae090
int32 IUnit::lGetActionCharges(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Instance::GetActionCharges);
}

// Linux XP2 RVA 0x27ae0a0
int32 IUnit::lGetReligiousStrength(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Instance::GetReligiousStrength);
}

// Linux XP2 RVA 0x27ae0b0
int32 IUnit::lGetReligionType(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Instance::GetReligionType);
}

// Linux XP2 RVA 0x27ae0c0
int32 IUnit::lGetFortifyTurns(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Instance::GetFortifyTurns);
}

// Linux XP2 RVA 0x27ae0d0
int32 IUnit::lGetFormationUnitCount(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Instance::GetFormationUnitCount);
}

// Linux XP2 RVA 0x27ae0e0
int32 IUnit::lGetFormationID(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Instance::GetFormationID);
}

// Linux XP2 RVA 0x27ae0f0
int32 IUnit::lGetHeroClassType(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Instance::GetHeroClassType);
}

// Linux XP2 RVA 0x27ae100
int32 IUnit::lGetName(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Instance::GetName);
}

// Linux XP2 RVA 0x27ae110
int32 IUnit::lGetMilitaryFormation(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Instance::GetMilitaryFormation);
}

// Linux XP2 RVA 0x27ae120
int32 IUnit::lGetFormationClass(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Instance::GetFormationClass);
}

// Linux XP2 RVA 0x27ae130
int32 IUnit::lGetUpgradeCost(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Instance::GetUpgradeCost);
}

// Linux XP2 RVA 0x27ae140
int32 IUnit::lGetGreatWorkIndex(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Instance::GetGreatWorkIndex);
}

// Linux XP2 RVA 0x27ae150
int32 IUnit::lGetArchaeologyHomeCity(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Instance::GetArchaeologyHomeCity);
}

// Linux XP2 RVA 0x27ae160
int32 IUnit::lGetSpyOperation(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Instance::GetSpyOperation);
}

// Linux XP2 RVA 0x27ae170
int32 IUnit::lGetSpyOperationEndTurn(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Instance::GetSpyOperationEndTurn);
}

// Linux XP2 RVA 0x27ae180
int32 IUnit::lGetAirSlots(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Instance::GetAirSlots);
}

// Linux XP2 RVA 0x27ae190
int32 IUnit::lGetBarbarianTargetPlayer(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Instance::GetBarbarianTargetPlayer);
}

// Linux XP2 RVA 0x27ae1a0
int32 IUnit::lGetBarbarianTribeIndex(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Instance::GetBarbarianTribeIndex);
}

} // namespace GameCore::Cache::Lua
