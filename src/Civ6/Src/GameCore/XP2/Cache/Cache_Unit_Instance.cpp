#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Instance.parts/Instance.auto.inl"
#include "Reconstruction/inc/GameCore/Cache/Game/Functions.hpp"
#include "Reconstruction/inc/GameCore/Unit/Functions.hpp"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorLifetime.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Ability_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Archaeology_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Experience_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_GreatPerson_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_RockBand_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Trade_EventStream.h"
#include "Reconstruction/inc/GameCore/Cache/Context/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_ObjectPairingManager.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Units.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.h"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Instance.parts/InstanceID.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Instance.parts/InstanceOwner.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Ability.inl"
#include "Reconstruction/src/GameCore/Definition/DefinitionCollectionWithTypeIndexIterators.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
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
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/ReligionInitiation.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/PlunderFaith.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/ReligionHealCharges.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/Religion.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/SightModifiers.inl"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.inl"
#include "Civ6/Src/GameCore/XP2/Cache/ReflectedIDContainer.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate1.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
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
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Instance.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Archaeology.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Experience.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Player_Reflection.inl"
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
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.parts/Node.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.parts/Operation.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.parts/PreOperationState.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/SightModifiers.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Hero.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Upgrade_Manager.h"

namespace GameCore::Cache::Unit {

// Linux XP2 RVA 0x2805750
void Instance::Update(const GameCore::Cache::UnitRockBand::EventStream::Entry & kEventData, bool) {
    m_kRockBand.Update(kEventData, true);
}

// Linux XP2 RVA 0x28056c0
void Instance::Update(const GameCore::Cache::Unit::EventStream::Entry & kEventData, bool bUpdateChildObjects) {
    m_kConstants = kEventData.m_kConstants;
    m_kVariants = kEventData.m_kVariants;
    m_kProperties.Copy(kEventData.m_kProperties, nullptr, false);
}

// Linux XP2 RVA 0x2804f10
Instance::Instance()
    : m_kArchaeology(this), m_kExperience(this), m_kGreatPerson(this),
      m_kRockBand(this), m_kTrade(this), m_kAbility(this) {}

// Linux XP2 RVA 0x2805820
bool Instance::IsHuman() const {
    return GetOwner() != PlayerTypes::NO_PLAYER && Context::GetPlayer(GetOwner()).IsHuman();
}

// Linux XP2 RVA 0x2805850
int Instance::GetFormationUnitCount() const {
    if (const auto* unit = GameCore::Unit::CManager::GetUnit(GetComponentID())) return unit->GetFormationUnitCount();
    return -1;
}

// Linux XP2 RVA 0x2805890
int Instance::GetFormationID() const {
    if (const auto* unit = GameCore::Unit::CManager::GetUnit(GetComponentID())) return unit->GetFormationID();
    return -1;
}

// Linux XP2 RVA 0x28058e0
Localization::String Instance::GetLootName() const {
    if (const auto* unit = GameCore::Unit::CManager::GetUnit(GetComponentID())) return unit->GetEspionage().GetLootName();
    return "";
}

// Linux XP2 RVA 0x2805930
Localization::String Instance::GetPursuingSpyName() const {
    if (const auto* unit = GameCore::Unit::CManager::GetUnit(GetComponentID())) return unit->GetEspionage().GetPursuingSpyName();
    return "";
}

// Linux XP2 RVA 0x2805980
int Instance::GetBarbarianTribeIndex() const {
    int tribe = -1;
    const auto* unit = GameCore::Unit::CManager::GetUnit(GetComponentID());
    if (unit && unit->IsBarbarian()) tribe = unit->GetBarbarianTribeIndex();
    return tribe;
}

// Linux XP2 RVA 0x28059d0
bool Instance::GetAirUnits(eastl::vector<const Instance*, eastl::allocator>* pkUnitList) const {
    const auto& children = ObjectPairing::Manager::GetInstance().GetChildren(GetComponentID());
    for (auto child = children.begin(); child != children.end(); ++child) {
        if (child->GetType() != 1) continue;
        const auto* unit = Context::GetPlayer(GetOwner()).GetUnits().Find(child->GetID());
        if (unit && unit->GetDomain() == static_cast<GameCore::DomainTypes>(1)) pkUnitList->push_back(unit);
    }
    return pkUnitList->size() != 0;
}

// Linux XP2 RVA 0x2805740
void Instance::Update(const GameCore::Cache::UnitGreatPerson::EventStream::Entry & kEventData, bool bUpdateChildObjects) {
    m_kGreatPerson.Update(kEventData, true);
}

// Linux XP2 RVA 0x2805730
void Instance::Update(const GameCore::Cache::UnitExperience::EventStream::Entry & kEventData, bool bUpdateChildObjects) {
    m_kExperience.Update(kEventData, true);
}

// Linux XP2 RVA 0x28057a0
void Instance::Update(const GameCore::Cache::Game::EventStream::GamePauseEntry & kEventEntry, bool bUpdateChildObjects) {
    auto* unit = GameCore::Unit::CManager::GetUnit(GetComponentID());
    if (unit) {
        m_kVariants.m_bHasPendingOperations = (m_kVariants.m_bHasPendingOperations & true) | (unit->IsReadyToAutomate() << true);
        m_kVariants.m_bHasPendingOperations = (m_kVariants.m_bHasPendingOperations & true) | (unit->IsReadyToSelect() << true);
    }
}

// Linux XP2 RVA 0x2805720
void Instance::Update(const GameCore::Cache::UnitArchaeology::EventStream::Entry & kEventData, bool bUpdateChildObjects) {
    m_kArchaeology.Update(kEventData, true);
}

// Linux XP2 RVA 0x2805760
void Instance::Update(const GameCore::Cache::UnitTrade::EventStream::Entry & kEventData, bool bUpdateChildObjects) {
    m_kTrade.Update(kEventData, true);
}

// Linux XP2 RVA 0x2805780
void Instance::Update(const GameCore::Cache::UnitAbility::EventStream::Entry & kEventData, bool bUpdateChildObjects) {
    m_kAbility.Update(kEventData, true);
}

// Linux XP2 RVA 0x2804fe0
void Instance::Initialize(const GameCore::Unit::Instance* pkUnit, bool bInitializeChildObjects) {
    Fill(pkUnit, &m_kConstants);
    Fill(pkUnit, &m_kVariants, false);
    if (bInitializeChildObjects) {
        m_kArchaeology.Initialize(&pkUnit->GetArchaeology(), true);
        m_kExperience.Initialize(&pkUnit->GetExperience(), true);
        m_kGreatPerson.Initialize(&pkUnit->GetGreatPerson(), true);
        m_kRockBand.Initialize(&pkUnit->GetRockBand(), true);
        m_kTrade.Initialize(&pkUnit->GetTrade(), true);
        m_kAbility.Initialize(pkUnit, true);
        m_kProperties.Copy(pkUnit->GetDynamicProperties(), nullptr, false);
    }
}

// Linux XP2 RVA 0x28050e0
void Instance::Fill(const GameCore::Unit::Instance* pkUnit, GameCore::Unit::Reflection::Constants1* pkData) {
    pkData->m_id = pkUnit->m_id.get();
    pkData->m_eTypeIndex = pkUnit->m_eTypeIndex.get();
    pkData->m_eOriginalOwner = pkUnit->m_eOriginalOwner.get();
}

// Linux XP2 RVA 0x2805100
void Instance::Fill(const GameCore::Unit::Instance* pkUnit, GameCore::Unit::Reflection::Variants1* pkData, bool) {
    pkData->m_kLocation = pkUnit->m_kLocation.get();
    pkData->m_eFacingDirection = pkUnit->m_eFacingDirection.get();
    pkData->m_eOwner = pkUnit->m_eOwner.get();
    pkData->m_eAutomation = pkUnit->m_eAutomation.get();
    pkData->m_eActivity = pkUnit->m_eActivity.get();
    pkData->m_eMilitaryFormation = pkUnit->m_eMilitaryFormation.get();
    pkData->m_iDamage = pkUnit->m_iDamage.get();
    pkData->m_iFortifyTurns = pkUnit->m_iFortifyTurns.get();
    pkData->m_xMovesRemaining = pkUnit->m_xMovesRemaining.get();
    pkData->m_xMovementMovesRemaining = pkUnit->GetMovementMovesRemaining();
    pkData->m_iBuildCharges = pkUnit->m_iBuildCharges.get();
    pkData->m_iParkCharges = pkUnit->m_iParkCharges.get();
    pkData->m_iDisasterCharges = pkUnit->m_iDisasterCharges.get();
    pkData->m_iAirSlotModifier = pkUnit->m_iAirSlotModifier.get();
    pkData->m_iAttacksRemaining = pkUnit->GetAttacksRemaining();
    pkData->m_iSpreadCharges = pkUnit->GetReligion().GetSpreadCharges();
    pkData->m_iReligiousHealCharges = pkUnit->GetReligion().GetReligiousHealCharges();
    pkData->m_iActionCharges = pkUnit->GetActionCharges();
    pkData->m_iReligiousStrength = pkUnit->GetReligion().GetReligiousStrength();
    pkData->m_eReligionType = pkUnit->GetReligion().GetReligionType();
    pkData->m_eBarbarianTargetPlayer = pkUnit->GetBarbarianTargetPlayer();
    pkData->m_eHeroClass = pkUnit->GetHero().GetClass();
    pkData->m_eDomain = pkUnit->GetDomain();
    pkData->m_eFormationClass = pkUnit->GetFormationClass();
    pkData->m_bCannotAttack = pkUnit->GetCombatModifiers().IsCannotAttack();
    pkData->m_bEmbarked = pkUnit->m_bEmbarked.get();
    pkData->m_bDelayedDeath = pkUnit->m_bDelayedDeath.get();
    pkData->m_bImmobile = pkUnit->m_bImmobile.get();
    pkData->m_iMaxMoves = pkUnit->GetMaxMoves();
    pkData->m_iMaxDamage = pkUnit->GetMaxDamage();
    pkData->m_iCombat = pkUnit->GetCombat(false);
    pkData->m_iRangedCombat = pkUnit->GetRangedCombat();
    pkData->m_iBombardCombat = pkUnit->GetBombardCombat();
    pkData->m_iAntiAirCombat = pkUnit->GetAntiAirCombat();
    pkData->m_iRange = pkUnit->GetRange();
    pkData->m_iUpgradeCost = pkUnit->GetType() != static_cast<UnitTypes>(-1)
                                 ? GameCore::Unit::Upgrade::Manager::Get().GetUpgradeCost(pkUnit)
                                 : 0;
    pkData->m_iUpgradeResourceCost = pkUnit->GetType() != static_cast<UnitTypes>(-1)
                                         ? GameCore::Unit::Upgrade::Manager::Get().GetUpgradeResourceCost(pkUnit)
                                         : 0;
    pkData->m_eUpgradeResourceType = GameCore::Unit::Upgrade::Manager::Get().ResourceForUpgrade(pkUnit);
    pkData->m_idArchaeologyHomeCity = pkUnit->GetArchaeology().GetHomeCityID();
    pkData->m_iGreatWorkIndex = static_cast<int>(pkUnit->GetArchaeology().GetGreatWorkIndex());
    pkData->m_eSpyOperation = pkUnit->GetEspionage().GetOperation();
    pkData->m_iSpyOperationEndTurn = pkUnit->GetEspionage().GetOperationEndTurn();
    pkData->m_bIsReadyToAutomate = pkUnit->IsReadyToAutomate();
    pkData->m_bIsReadyToSelect = pkUnit->IsReadyToSelect();
    pkData->m_bIsReadyToMove = pkUnit->IsReadyToMove();
    pkData->m_bHasPendingOperations = pkUnit->HasPendingOperations();
    pkData->m_bHasMovedIntoZOC = pkUnit->HasMovedIntoZOC();
    pkData->m_iUnitsInFormation = pkUnit->GetFormationUnitCount();
    pkData->m_xFormationMovesRemaining = pkUnit->GetFormationMovesRemaining();
    pkData->m_iFormationMaxMoves = pkUnit->GetFormationMaxMoves();
    pkData->m_bHasHiddenVisibility = pkUnit->HasHiddenVisibility();
    pkData->m_bIgnoresZOC = pkUnit->IgnoresZOC();
    pkData->m_iAirSlots = pkUnit->GetAirSlots();
    pkData->m_szName = pkUnit->GetName();
}

// Linux XP2 RVA 0x2805530
void Instance::Update(const GameCore::Unit::Instance* pkUnit, bool bUpdateChildObjects, bool bSyncCheck) {
    if (bSyncCheck) {
        GameCore::Unit::Reflection::Constants1 kConstants{};
        GameCore::Unit::Reflection::Variants1 kVariants;
        Fill(pkUnit, &kConstants);
        Fill(pkUnit, &kVariants, false);
    }
    Fill(pkUnit, &m_kConstants);
    Fill(pkUnit, &m_kVariants, false);
    if (bUpdateChildObjects) {
        m_kArchaeology.Update(&pkUnit->GetArchaeology(), true, bSyncCheck);
        m_kExperience.Update(&pkUnit->GetExperience(), true, bSyncCheck);
        m_kGreatPerson.Update(&pkUnit->GetGreatPerson(), true, bSyncCheck);
        m_kRockBand.Update(&pkUnit->GetRockBand(), true, bSyncCheck);
        m_kTrade.Update(&pkUnit->GetTrade(), true, bSyncCheck);
        m_kAbility.Update(pkUnit, true, bSyncCheck);
        m_kProperties.Copy(pkUnit->GetDynamicProperties(), nullptr, false);
    }
}

// Linux XP2 RVA 0x28058d0
GameCore::HeroClassTypes Instance::GetHeroClassType() const {
    return m_kVariants.m_eHeroClass;
}

} // namespace GameCore::Cache::Unit
