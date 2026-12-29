#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IUnit.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/ScriptSystem.inl"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_HeroesManager.h"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IUnitAbility.h"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IUnitExperience.h"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IUnitGreatPerson.h"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IUnitReligion.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_Fortify.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_HarvestResource.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedInstance.inl"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Reconstruction/inc/GameCore/Lua/Utility/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Hero.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Upgrade_Manager.h"
#include "Reconstruction/inc/Lua/Details/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/ObjectPairingManager.h"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Reconstruction/src/GameCore/Interfaces/IScriptSystem1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Reconstruction/inc/GameCore/Definitions/GetUnitDefinitions.hpp"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Parameters.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Configuration.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EngineUtilityAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Logging.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EditGame.inl"
#include "Reconstruction/src/GameCore/Definition/DefinitionCollectionWithTypeIndexIterators.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitCombatRange.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitSettlement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitMeleeStrength.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitEvangelize.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitMaintenance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitPseudoYield.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/Unit.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitProductionTraits.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_HeroesManager.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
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
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "Reconstruction/src/GameCore/Types/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/EnvironmentalResistance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/ConductRaid.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/WallAttack.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/WMDBlastResistance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/DamageReduction.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/ForceRetreat.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.parts/EspionageOperationEnd.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.parts/EspionageEscape.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.parts/EspionageEscaping.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.parts/Espionage.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.parts/EspionageOperation.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.inl"
#include "Reconstruction/src/GameCore/Unit/HeroAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstanceID.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstanceType.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstanceComponentID.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstanceCoordinates.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/SightAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/FormationAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/GreatPersonAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/BarbarianTribeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/BuildCharges.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/IgnoreRivers.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.parts/BaseHandler.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/ReligionInitiation.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/PlunderFaith.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/ReligionHealCharges.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/Religion.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/SightModifiers.inl"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "Reconstruction/src/String/Base.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/String/Buffer.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/ConstHashTableForwardIterator.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/HashTable.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/HashTableForwardIterator.inl"
#include "CivTech/Libs/Types/Types_Array.parts/StaticArray.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Globals.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.parts/PropertyManagerAccessor.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/Unit.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IUnit.inl"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IUnitAbility.inl"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IUnitExperience.inl"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IUnitGreatPerson.inl"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IUnitReligion.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/UnitID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/AttackRangeModifiers.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/CombatModifiers.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.parts/Espionage.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/HealthModifiers.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/HealthReligionModifiers.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Hero.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/MovementModifiers.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.parts/BaseHandler.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.parts/Node.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.parts/Operation.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.parts/PreOperationState.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/SightModifiers.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.inl"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2ce2ee0
void IUnit::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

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

// Linux XP2 RVA 0x2ce1c70
int32 IUnit::lGetID(lua_State* L) {
    lua_pushinteger(L, GetInstance(L, 1, true)->GetID());
    return 1;
}

// Linux XP2 RVA 0x2ce1ca0
int32 IUnit::lGetX(lua_State* L) {
    lua_pushinteger(L, GetInstance(L, 1, true)->GetX());
    return 1;
}

// Linux XP2 RVA 0x2ce1cd0
int32 IUnit::lGetY(lua_State* L) {
    lua_pushinteger(L, GetInstance(L, 1, true)->GetY());
    return 1;
}

// Linux XP2 RVA 0x2ce1d00
int32 IUnit::lGetType(lua_State* L) {
    lua_pushinteger(L, int(GetInstance(L, 1, true)->GetType()));
    return 1;
}

// Linux XP2 RVA 0x2ce1dc0
int32 IUnit::lGetOwner(lua_State* L) {
    lua_pushinteger(L, int(GetInstance(L, 1, true)->GetOwner()));
    return 1;
}

// Linux XP2 RVA 0x2ce1df0
int32 IUnit::lGetOriginalOwner(lua_State* L) {
    lua_pushinteger(L, int(GetInstance(L, 1, true)->GetOriginalOwner()));
    return 1;
}

// Linux XP2 RVA 0x2ce1e20
int32 IUnit::lGetDamage(lua_State* L) {
    lua_pushinteger(L, GetInstance(L, 1, true)->GetDamage());
    return 1;
}

// Linux XP2 RVA 0x2ce1ed0
int32 IUnit::lGetMaxDamage(lua_State* L) {
    lua_pushinteger(L, GetInstance(L, 1, true)->GetMaxDamage());
    return 1;
}

// Linux XP2 RVA 0x2ce1f00
int32 IUnit::lGetMaxMoves(lua_State* L) {
    lua_pushinteger(L, GetInstance(L, 1, true)->GetMaxMoves());
    return 1;
}

// Linux XP2 RVA 0x2ce2080
int32 IUnit::lGetDomain(lua_State* L) {
    lua_pushinteger(L, int(GetInstance(L, 1, true)->GetDomain()));
    return 1;
}

// Linux XP2 RVA 0x2ce2120
int32 IUnit::lGetFortifyTurns(lua_State* L) {
    lua_pushinteger(L, GetInstance(L, 1, true)->GetFortifyTurns());
    return 1;
}

// Linux XP2 RVA 0x2ce21c0
int32 IUnit::lIsDelayedDeath(lua_State* L) {
    lua_pushboolean(L, GetInstance(L, 1, true)->IsDelayedDeath());
    return 1;
}

// Linux XP2 RVA 0x2ce21f0
int32 IUnit::lIsDead(lua_State* L) {
    lua_pushboolean(L, GetInstance(L, 1, true)->IsDead());
    return 1;
}

// Linux XP2 RVA 0x2ce2220
int32 IUnit::lIsReadyToAutomate(lua_State* L) {
    lua_pushboolean(L, GetInstance(L, 1, true)->IsReadyToAutomate());
    return 1;
}

// Linux XP2 RVA 0x2ce2250
int32 IUnit::lIsReadyToSelect(lua_State* L) {
    lua_pushboolean(L, GetInstance(L, 1, true)->IsReadyToSelect());
    return 1;
}

// Linux XP2 RVA 0x2ce22b0
int32 IUnit::lIsEmbarked(lua_State* L) {
    lua_pushboolean(L, GetInstance(L, 1, true)->IsEmbarked());
    return 1;
}

// Linux XP2 RVA 0x2ce22e0
int32 IUnit::lIsHuman(lua_State* L) {
    lua_pushboolean(L, GetInstance(L, 1, true)->IsHuman());
    return 1;
}

// Linux XP2 RVA 0x2ce2310
int32 IUnit::lHasPendingOperations(lua_State* L) {
    lua_pushboolean(L, GetInstance(L, 1, true)->HasPendingOperations());
    return 1;
}

// Linux XP2 RVA 0x2ce2370
int32 IUnit::lHasHiddenVisibility(lua_State* L) {
    lua_pushboolean(L, GetInstance(L, 1, true)->HasHiddenVisibility());
    return 1;
}

// Linux XP2 RVA 0x2ce23a0
int32 IUnit::lIgnoresZOC(lua_State* L) {
    lua_pushboolean(L, GetInstance(L, 1, true)->IgnoresZOC());
    return 1;
}

// Linux XP2 RVA 0x2ce2430
int32 IUnit::lGetRangedCombat(lua_State* L) {
    lua_pushinteger(L, GetInstance(L, 1, true)->GetRangedCombat());
    return 1;
}

// Linux XP2 RVA 0x2ce2460
int32 IUnit::lGetBombardCombat(lua_State* L) {
    lua_pushinteger(L, GetInstance(L, 1, true)->GetBombardCombat());
    return 1;
}

// Linux XP2 RVA 0x2ce2490
int32 IUnit::lGetAntiAirCombat(lua_State* L) {
    lua_pushinteger(L, GetInstance(L, 1, true)->GetAntiAirCombat());
    return 1;
}

// Linux XP2 RVA 0x2ce24c0
int32 IUnit::lGetRange(lua_State* L) {
    lua_pushinteger(L, GetInstance(L, 1, true)->GetRange());
    return 1;
}

// Linux XP2 RVA 0x2ce2590
int32 IUnit::lGetAttacksRemaining(lua_State* L) {
    lua_pushinteger(L, GetInstance(L, 1, true)->GetAttacksRemaining());
    return 1;
}

// Linux XP2 RVA 0x2ce25c0
int32 IUnit::lGetFormationMaxMoves(lua_State* L) {
    lua_pushinteger(L, GetInstance(L, 1, true)->GetFormationMaxMoves());
    return 1;
}

// Linux XP2 RVA 0x2ce25f0
int32 IUnit::lGetBuildCharges(lua_State* L) {
    lua_pushinteger(L, GetInstance(L, 1, true)->GetBuildCharges());
    return 1;
}

// Linux XP2 RVA 0x2ce2620
int32 IUnit::lGetDisasterCharges(lua_State* L) {
    lua_pushinteger(L, GetInstance(L, 1, true)->GetDisasterCharges());
    return 1;
}

// Linux XP2 RVA 0x2ce2650
int32 IUnit::lGetParkCharges(lua_State* L) {
    lua_pushinteger(L, GetInstance(L, 1, true)->GetParkCharges());
    return 1;
}

// Linux XP2 RVA 0x2ce26f0
int32 IUnit::lGetMilitaryFormation(lua_State* L) {
    lua_pushinteger(L, int(GetInstance(L, 1, true)->GetMilitaryFormation()));
    return 1;
}

// Linux XP2 RVA 0x2ce2760
int32 IUnit::lGetFormationClass(lua_State* L) {
    lua_pushinteger(L, int(GetInstance(L, 1, true)->GetFormationClass()));
    return 1;
}

// Linux XP2 RVA 0x2ce2790
int32 IUnit::lGetFormationUnitCount(lua_State* L) {
    lua_pushinteger(L, GetInstance(L, 1, true)->GetFormationUnitCount());
    return 1;
}

// Linux XP2 RVA 0x2ce27c0
int32 IUnit::lGetFormationID(lua_State* L) {
    lua_pushinteger(L, GetInstance(L, 1, true)->GetFormationID());
    return 1;
}

// Linux XP2 RVA 0x2ce27f0
int32 IUnit::lGetFormationUnits(lua_State* L) {
    auto* formation = GetInstance(L, 1, true)->GetFormation();
    if (formation) {

        lua_createtable(L, formation->GetUnits().size(), 0);
        const auto& units = formation->GetUnits();
        int index = 1;
        for (const auto unitID : units) {
            const Player::UnitID id(formation->GetOwner(), unitID);
            if (auto* unit = Unit::CManager::EditUnit(id)) {
                Push(L, unit);
                lua_rawseti(L, -2, index++);
            }
        }
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x2ce2910
int32 IUnit::lGetFormationUnitIDs(lua_State* L) {
    auto* formation = GetInstance(L, 1, true)->GetFormation();
    if (formation) {

        lua_createtable(L, formation->GetUnits().size(), 0);
        const auto& units = formation->GetUnits();
        int index = 1;
        for (const auto unitID : units) {
            const Player::UnitID id(formation->GetOwner(), unitID);
            ::Lua::Details::Push(L, id);
            lua_rawseti(L, -2, index++);
        }
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x2ce1e50
int32 IUnit::lChangeDamage(lua_State* L) {
    auto* instance = GetInstance(L, 1, true);
    instance->ChangeDamage(lua_tointeger(L, 2));
    return 0;
}

// Linux XP2 RVA 0x2ce1e90
int32 IUnit::lSetDamage(lua_State* L) {
    auto* instance = GetInstance(L, 1, true);
    instance->SetDamage(lua_tointeger(L, 2));
    return 0;
}

// Linux XP2 RVA 0x2ce20e0
int32 IUnit::lSetFortifyTurns(lua_State* L) {
    auto* instance = GetInstance(L, 1, true);
    instance->SetFortifyTurns(lua_tointeger(L, 2));
    return 0;
}

// Linux XP2 RVA 0x2ce2720
int32 IUnit::lSetMilitaryFormation(lua_State* L) {
    auto* instance = GetInstance(L, 1, true);
    instance->SetMilitaryFormation(MilitaryFormationTypes(lua_tointeger(L, 2)));
    return 0;
}

// Linux XP2 RVA 0x2ce23d0
int32 IUnit::lGetCombat(lua_State* L) {
    auto* unit = GetInstance(L, 1, true);
    if (lua_gettop(L) >= 2)
        lua_pushinteger(L, unit->GetCombat(lua_toboolean(L, 2)));
    else
        lua_pushinteger(L, unit->GetCombat(false));
    return 1;
}

// Linux XP2 RVA 0x2ce1f70
int32 IUnit::lGetExtraMoves(lua_State* L) {
    lua_pushinteger(L, GetInstance(L, 1, true)->GetMovementModifiers().GetExtraMoves());
    return 1;
}

// Linux XP2 RVA 0x2ce2150
int32 IUnit::lGetUpgradeCost(lua_State* L) {
    auto* unit = GetInstance(L, 1, true);
    lua_pushinteger(L, Unit::Upgrade::Manager::Get().GetUpgradeCost(unit));
    return 1;
}

// Linux XP2 RVA 0x2ce1d90
int32 IUnit::lGetLocation(lua_State* L) {
    ::Lua::Details::Push(L, GetInstance(L, 1, true)->GetLocation());
    return 1;
}

// Linux XP2 RVA 0x2ce1f30
int32 IUnit::lGetComponentID(lua_State* L) {
    ::Lua::Details::Push(L, GetInstance(L, 1, true)->GetComponentID());
    return 1;
}

// Linux XP2 RVA 0x2ce2000
int32 IUnit::lGetMovesRemaining(lua_State* L) {
    lua_pushinteger(L, GetInstance(L, 1, true)->GetMovesRemaining().AsInt());
    return 1;
}

// Linux XP2 RVA 0x2ce24f0
int32 IUnit::lGetMovementMovesRemaining(lua_State* L) {
    lua_pushnumber(L, GetInstance(L, 1, true)->GetMovementMovesRemaining().AsFloat());
    return 1;
}

// Linux XP2 RVA 0x2ce2540
int32 IUnit::lGetFormationMovesRemaining(lua_State* L) {
    lua_pushnumber(L, GetInstance(L, 1, true)->GetFormationMovesRemaining().AsFloat());
    return 1;
}

// Linux XP2 RVA 0x2ce2aa0
int32 IUnit::lGetProperty(lua_State* L) {
    return Utility::GetProperty(L, 2, GetInstance(L, 1, true)->GetDynamicProperties());
}

// Linux XP2 RVA 0x2ce2ad0
int32 IUnit::lGetProperties(lua_State* L) {
    auto* unit = GetInstance(L, 1, true);
    auto& properties = unit->EditDynamicProperties();
    auto* scriptSystem = Context::Globals::GetScriptSystem();
    scriptSystem->PushDataVariantMap(L, properties, true);
    return 1;
}

// Linux XP2 RVA 0x2ce20b0
int32 IUnit::lGetExperience(lua_State* L) {
    IUnitExperience::Push(L, &GetInstance(L, 1, true)->EditExperience());
    return 1;
}

// Linux XP2 RVA 0x2ce2ba0
int32 IUnit::lGetOperationType(lua_State* L) {
    auto* pkInstance = GetInstance(L, 1, true);
    const auto& queue = pkInstance->GetOperationQueue();
    if (queue.GetSize() > 0)
        lua_pushinteger(L, int(Types::GetHash(queue.Front()->eOperation)));
    else
        lua_pushinteger(L, -1);
    return 1;
}

// Linux XP2 RVA 0x2ce2c00
int32 IUnit::lGetOperationParameter(lua_State* L) {
    auto* unit = GetInstance(L, 1, true);
    if (lua_gettop(L) >= 2) {
        const int key = Utility::GetNumberOrHash(L, 2);
        const auto& queue = unit->GetOperationQueue();
        if (!queue.GetSize()) return 0;

        const auto& operations = Unit::Operations::Manager::Get();
        const auto* handler = operations.GetHandler(queue.Front()->eOperation);
        if (!handler) return 0;

        switch (key) {
        case 0x2e3e9c6c: {
            const auto* plot = handler->GetTargetPlot(unit, *queue.Front());
            if (!plot) return 0;
            lua_pushinteger(L, plot->GetX());
            lua_pushinteger(L, plot->GetY());
            return 2;
        }
        case 0x513d5f37:
        case 0x0b7da8da:
            lua_pushinteger(L, Types::GetHash(queue.Front()->eOperation));
            break;
        case 0x7d835547:
            lua_pushinteger(L, int(queue.Front()->eDirective));
            break;
        case int(0xa783eab4u):
            lua_pushinteger(L, queue.Front()->iPushTurn);
            break;
        default:
            return 0;
        }
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x2ce2d70
int32 IUnit::lGetParentID(lua_State* L) {
    auto* unit = GetInstance(L, 1, true);
    const auto parent = ObjectPairing::Manager::GetInstance().GetParent(unit->GetComponentID());
    if (!parent.IsValid()) return 0;
    ::Lua::Details::Push(L, parent);
    return 1;
}

// Linux XP2 RVA 0x2ce2e00
int32 IUnit::lGetChildIDs(lua_State* L) {
    auto* unit = GetInstance(L, 1, true);
    const auto& children = ObjectPairing::Manager::GetInstance().GetChildren(unit->GetComponentID());
    if (!children.empty()) {
        lua_createtable(L, children.size(), 0);
        int index = 1;
        for (auto child = children.begin(); child != children.end(); ++child) {
            ::Lua::Details::Push(L, *child);
            lua_rawseti(L, -2, index++);
        }
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x2ce2b20
int32 IUnit::lSetProperty(lua_State* L) {
    auto* instance = GetInstance(L, 1, true);
    uint key;
    const auto result = Utility::SetProperty(L, 2, instance->EditDynamicProperties(), &key);
    if (result == Utility::PropertyResult::Updated || result == Utility::PropertyResult::Removed)
        Reporting::Event::Send(0xbba42db5u, instance->GetComponentID(), int(key));
    return 0;
}

// Linux XP2 RVA 0x2ce1d30
int32 IUnit::lGetTypeHash(lua_State* L) {
    const auto* unit = GetInstance(L, 1, true);
    lua_pushinteger(L, int(Definitions::GetUnitDefinitions().Find(uint(unit->GetType()))->GetTypeHash()));
    return 1;
}

} // namespace GameCore::Lua

namespace GameCore::Lua {

int32 IUnit::lIsHero(lua_State * L) {
    return BasicLuaMethod(L, &Unit::Instance::IsHero);
}

} // namespace GameCore::Lua

namespace GameCore::Lua {

int32 IUnit::lSetActionCharges(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Instance::SetActionCharges);
}

} // namespace GameCore::Lua

namespace GameCore::Lua {

int32 IUnit::lGetActionCharges(lua_State* L) {
    lua_pushinteger(L, GetInstance(L, 1, true)->GetActionCharges());
    return 1;
}

} // namespace GameCore::Lua

namespace GameCore::Lua {

int32 IUnit::lGetHeroClassType(lua_State* L) {
    lua_pushinteger(L, int(GetInstance(L, 1, true)->GetHero().GetClass()));
    return 1;
}

} // namespace GameCore::Lua
