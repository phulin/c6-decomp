#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/CombatModifiers.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Hero.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Upgrade_Manager.h"
#include "au/GameCore/Cache/Unit/InstanceUpdate.cpp.h"

namespace GameCore::Cache::Unit {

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

} // namespace GameCore::Cache::Unit
