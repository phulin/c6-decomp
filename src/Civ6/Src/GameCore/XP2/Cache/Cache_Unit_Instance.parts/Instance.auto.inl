#pragma once
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
namespace GameCore::Cache::Unit {
inline bool Instance::IsDelayedDeath() const {
    return m_kVariants.m_bDelayedDeath;
}
}
namespace GameCore::Cache::Unit {
inline GameCore::DomainTypes Instance::GetDomain() const {
    return m_kVariants.m_eDomain;
}
}
namespace GameCore::Cache::Unit {
inline GameCore::Player::UnitID Instance::GetComponentID() const {
    return {m_kVariants.m_eOwner, m_kConstants.m_id};
}
}
namespace GameCore::Cache::Unit {
inline const GameCore::Cache::Unit::Archaeology & Instance::GetArchaeology() const {
    return m_kArchaeology;
}
}
namespace GameCore::Cache::Unit {
inline const GameCore::Cache::Unit::Experience & Instance::GetExperience() const {
    return m_kExperience;
}
}
namespace GameCore::Cache::Unit {
inline const GameCore::Cache::Unit::Ability & Instance::GetAbility() const {
    return m_kAbility;
}
}
namespace GameCore::Cache::Unit {
inline const GameCore::Cache::Unit::GreatPerson & Instance::GetGreatPerson() const {
    return m_kGreatPerson;
}
}
namespace GameCore::Cache::Unit {
inline const GameCore::Cache::Unit::Trade & Instance::GetTrade() const {
    return m_kTrade;
}
}
namespace GameCore::Cache::Unit {
inline const ::Data::TypedVariantMap & Instance::GetProperties() const {
    return m_kProperties;
}
}
namespace GameCore::Cache::Unit {
inline GameCore::UnitTypes Instance::GetUnitType() const {
    return m_kConstants.m_eTypeIndex;
}
}
namespace GameCore::Cache::Unit {
inline GameCore::PlayerTypes Instance::GetOriginalOwner() const {
    return m_kConstants.m_eOriginalOwner;
}
}
namespace GameCore::Cache::Unit {
inline bool Instance::IsAutomated() const {
    return static_cast<int>(m_kVariants.m_eAutomation) != -1;
}
}
namespace GameCore::Cache::Unit {
inline bool Instance::IsDead() const {
    return GetDamage() >= GetMaxDamage();
}
}
namespace GameCore::Cache::Unit {
inline int Instance::GetDamage() const {
    return m_kVariants.m_iDamage;
}
}
namespace GameCore::Cache::Unit {
inline int Instance::GetMaxDamage() const {
    return m_kVariants.m_iMaxDamage;
}
}
namespace GameCore::Cache::Unit {
inline bool Instance::IsReadyToAutomate() const {
    return m_kVariants.m_bIsReadyToAutomate;
}
}
namespace GameCore::Cache::Unit {
inline bool Instance::IsReadyToSelect() const {
    return m_kVariants.m_bIsReadyToSelect;
}
}
namespace GameCore::Cache::Unit {
inline bool Instance::IsReadyToMove() const {
    return m_kVariants.m_bIsReadyToMove;
}
}
namespace GameCore::Cache::Unit {
inline bool Instance::IsCannotAttack() const {
    return m_kVariants.m_bCannotAttack;
}
}
namespace GameCore::Cache::Unit {
inline bool Instance::IsEmbarked() const {
    return m_kVariants.m_bEmbarked;
}
}
namespace GameCore::Cache::Unit {
inline bool Instance::HasPendingOperations() const {
    return m_kVariants.m_bHasPendingOperations;
}
}
namespace GameCore::Cache::Unit {
inline bool Instance::HasMovedIntoZOC() const {
    return m_kVariants.m_bHasMovedIntoZOC;
}
}
namespace GameCore::Cache::Unit {
inline bool Instance::HasHiddenVisibility() const {
    return m_kVariants.m_bHasHiddenVisibility;
}
}
namespace GameCore::Cache::Unit {
inline bool Instance::IgnoresZOC() const {
    return m_kVariants.m_bIgnoresZOC;
}
}
namespace GameCore::Cache::Unit {
inline int Instance::GetCombat() const {
    return m_kVariants.m_iCombat;
}
}
namespace GameCore::Cache::Unit {
inline int Instance::GetRangedCombat() const {
    return m_kVariants.m_iRangedCombat;
}
}
namespace GameCore::Cache::Unit {
inline int Instance::GetBombardCombat() const {
    return m_kVariants.m_iBombardCombat;
}
}
namespace GameCore::Cache::Unit {
inline int Instance::GetAntiAirCombat() const {
    return m_kVariants.m_iAntiAirCombat;
}
}
namespace GameCore::Cache::Unit {
inline int Instance::GetRange() const {
    return m_kVariants.m_iRange;
}
}
namespace GameCore::Cache::Unit {
inline int Instance::GetMaxMoves() const {
    return m_kVariants.m_iMaxMoves;
}
}
namespace GameCore::Cache::Unit {
inline int Instance::GetAttacksRemaining() const {
    return m_kVariants.m_iAttacksRemaining;
}
}
namespace GameCore::Cache::Unit {
inline int Instance::GetFormationMaxMoves() const {
    return m_kVariants.m_iFormationMaxMoves;
}
}
namespace GameCore::Cache::Unit {
inline int Instance::GetBuildCharges() const {
    return m_kVariants.m_iBuildCharges;
}
}
namespace GameCore::Cache::Unit {
inline int Instance::GetDisasterCharges() const {
    return m_kVariants.m_iDisasterCharges;
}
}
namespace GameCore::Cache::Unit {
inline int Instance::GetParkCharges() const {
    return m_kVariants.m_iParkCharges;
}
}
namespace GameCore::Cache::Unit {
inline int Instance::GetSpreadCharges() const {
    return m_kVariants.m_iSpreadCharges;
}
}
namespace GameCore::Cache::Unit {
inline int Instance::GetReligiousHealCharges() const {
    return m_kVariants.m_iReligiousHealCharges;
}
}
namespace GameCore::Cache::Unit {
inline int Instance::GetActionCharges() const {
    return m_kVariants.m_iActionCharges;
}
}
namespace GameCore::Cache::Unit {
inline int Instance::GetReligiousStrength() const {
    return m_kVariants.m_iReligiousStrength;
}
}
namespace GameCore::Cache::Unit {
inline GameCore::ReligionTypes Instance::GetReligionType() const {
    return m_kVariants.m_eReligionType;
}
}
namespace GameCore::Cache::Unit {
inline int Instance::GetFortifyTurns() const {
    return m_kVariants.m_iFortifyTurns;
}
}
namespace GameCore::Cache::Unit {
inline const char * Instance::GetName() const {
    return m_kVariants.m_szName.c_str();
}
}
namespace GameCore::Cache::Unit {
inline GameCore::MilitaryFormationTypes Instance::GetMilitaryFormation() const {
    return m_kVariants.m_eMilitaryFormation;
}
}
namespace GameCore::Cache::Unit {
inline GameCore::FormationClassTypes Instance::GetFormationClass() const {
    return m_kVariants.m_eFormationClass;
}
}
namespace GameCore::Cache::Unit {
inline int Instance::GetUpgradeCost() const {
    return m_kVariants.m_iUpgradeCost;
}
}
namespace GameCore::Cache::Unit {
inline int Instance::GetGreatWorkIndex() const {
    return m_kVariants.m_iGreatWorkIndex;
}
}
namespace GameCore::Cache::Unit {
inline GameCore::UnitOperationTypes Instance::GetSpyOperation() const {
    return m_kVariants.m_eSpyOperation;
}
}
namespace GameCore::Cache::Unit {
inline int Instance::GetSpyOperationEndTurn() const {
    return m_kVariants.m_iSpyOperationEndTurn;
}
}
namespace GameCore::Cache::Unit {
inline int Instance::GetAirSlots() const {
    return m_kVariants.m_iAirSlots;
}
}
namespace GameCore::Cache::Unit {
inline GameCore::PlayerTypes Instance::GetBarbarianTargetPlayer() const {
    return m_kVariants.m_eBarbarianTargetPlayer;
}
}
namespace GameCore::Cache::Unit {
inline GameCore::HeroClassTypes Instance::GetHeroClassType() const {
    return m_kVariants.m_eHeroClass;
}
}
namespace GameCore::Cache::Unit {
inline int Instance::GetX() const {
    return m_kVariants.m_kLocation.x;
}
}
namespace GameCore::Cache::Unit {
inline int Instance::GetY() const {
    return m_kVariants.m_kLocation.y;
}
}
namespace GameCore::Cache::Unit {
inline GameCore::PlotCoord Instance::GetLocation() const {
    return m_kVariants.m_kLocation;
}
}
namespace GameCore::Cache::Unit {
inline GameCore::FixedPoint Instance::GetMovesRemaining() const {
    return m_kVariants.m_xMovesRemaining;
}
}
namespace GameCore::Cache::Unit {
inline GameCore::FixedPoint Instance::GetMovementMovesRemaining() const {
    return m_kVariants.m_xMovementMovesRemaining;
}
}
namespace GameCore::Cache::Unit {
inline GameCore::FixedPoint Instance::GetFormationMovesRemaining() const {
    return m_kVariants.m_xFormationMovesRemaining;
}
}
namespace GameCore::Cache::Unit {
inline GameCore::Player::ComponentID::IDType Instance::GetArchaeologyHomeCity() const {
    return m_kVariants.m_idArchaeologyHomeCity;
}
}
namespace GameCore::Cache::Unit {
inline int Instance::GetActivityType() const {
    return static_cast<int>(m_kVariants.m_eActivity);
}
}
namespace GameCore::Cache::Unit {
inline const GameCore::Cache::Unit::RockBand & Instance::GetRockBand() const {
    return m_kRockBand;
}
}
namespace GameCore::Cache::Unit {
inline GameCore::ResourceTypes Instance::GetUpgradeResource() const {
    return m_kVariants.m_eUpgradeResourceType;
}
}
namespace GameCore::Cache::Unit {
inline int Instance::GetUpgradeResourceCost() const {
    return m_kVariants.m_iUpgradeResourceCost;
}
}
namespace GameCore::Cache::Unit {
inline GameCore::UnitTypes Instance::GetType() const {
    return m_kConstants.m_eTypeIndex;
}
}
namespace GameCore::Cache::Unit {
inline bool Instance::IsCombat() const {
    return m_kVariants.m_iCombat > 0 || m_kVariants.m_iRangedCombat > 0 || m_kVariants.m_iBombardCombat > 0;
}
}
