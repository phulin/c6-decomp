#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IUnit.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Instance.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Reconstruction/inc/GameCore/Cache/Context/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Map_Instance.h"
#include "Reconstruction/inc/GameCore/Lua/Utility/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/ScriptSystem.inl"
#include "Reconstruction/src/GameCore/Interfaces/IScriptSystem1.hpp"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IUnitAbility.h"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IUnitArchaeology.h"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IUnitExperience.h"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IUnitGreatPerson.h"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IUnitTrade.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Reconstruction/inc/Lua/Details/Functions.hpp"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Civ6/Src/GameCore/Shared/Lua_MethodWrapper.inl"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/MapChanges.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Gossip_Manager.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Trade_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/Shared/Reflection_BaseInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.parts/CoreComponentContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Visibility_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Ability.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Instance.parts/InstanceID.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Instance.parts/InstanceOwner.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Parameters.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Configuration.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EngineUtilityAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Logging.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EditGame.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstanceIsPlot.inl"
#include "Reconstruction/src/GameCore/Map/PlotIndex.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstancePlotXY.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/ContinentAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/GeographyAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/FeatureAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/LandmassAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/RiverAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/ImprovementOwner.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/TerrainAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/UnitCount.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/RouteType.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.parts/UnitContainer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_Movement_PlotList.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_BlockAllocator.parts/BlockAllocator.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/DefaultInline.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IUnit.inl"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Map_Instance.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Archaeology.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Experience.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Globals.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/UnitID.auto.inl"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27ace00
void IUnit::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x27acd90
void IUnit::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            C6_SRC_SHARED_BASE_CACHE("Cache_Lua_IUnit.cpp"),
#ifdef _MSC_VER
            34, 51, 0) IUnit());
#else
            38, 51, 0) IUnit());
#endif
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

// Linux XP2 RVA 0x27adbd0
int32 IUnit::lGetType(lua_State* L) {
    return lGetUnitType(L);
}

} // namespace GameCore::Cache::Lua
