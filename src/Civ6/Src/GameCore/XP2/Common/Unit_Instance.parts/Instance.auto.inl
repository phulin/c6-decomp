#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitPlanning_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Placement.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Movement.h"
#include "Civ6/Src/GameCore/Shared/Base/Rules_Units_Shared.h"
#include "Civ6/Src/GameCore/Shared/Base/Rules_Player_Shared.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/GreatPersonAccess.inl"
#include "Reconstruction/inc/c6elems.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Value.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/GameCore/IndexListDestructor.inl"
#include "Reconstruction/src/GameCore/InvalidID.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.parts/ParentPtr.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate1.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/FormationAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/BuildCharges.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.parts/Type.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Formations.h"
#include "Reconstruction/inc/GameCore/Definitions/GetUnitPromotionClassDefinitions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotionClass.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitAbility.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitOperation_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Tag_Repository.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantMap.hpp"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "Reconstruction/inc/AutoVariable/Functions.hpp"
#include "Reconstruction/inc/FAutoVariableBase.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitProduction.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonIndividual.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_HeroClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit_MODE.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitOperation.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_HeroesManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Resource_Builder.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Bonuses.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Processor.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Reconstruction/inc/GameCore/Rules/Movement/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/HealthModifiers.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/InitializationParameters.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_Fortify.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_Heal.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_HarvestResource.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_RestRepair.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_TeleportTo.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Upgrade_Manager.h"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.h"
#include "CivTech/Libs/Platform/Windows/Platform_Math.parts/Math.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_CombatProposals.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_RequirementSystem.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Validation.h"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"
namespace GameCore::Unit {
inline void Instance::SetAIType(UnitAITypes aiType) {
    m_eAIType = aiType;
}
}
namespace GameCore::Unit {
inline void Instance::SetBarbarianTribeIndex(int index) {
    m_iBarbarianTribeIndex = index;
}
}
namespace GameCore::Unit {
inline IDType Instance::GetAiController() const {
    return m_aiController.get();
}
}
namespace GameCore::Unit {
inline void Instance::SetAiController(IDType controller) {
    m_aiController = controller;
}
}
namespace GameCore::Unit {
inline const Experience& Instance::GetExperience() const {
    return m_kExperience.get();
}
}
namespace GameCore::Unit {
inline const Archaeology& Instance::GetArchaeology() const {
    return m_kArchaeology.get();
}
}
namespace GameCore::Unit {
inline const RockBand& Instance::GetRockBand() const {
    return m_kRockBand.get();
}
}
namespace GameCore::Unit {
inline const Espionage& Instance::GetEspionage() const {
    return m_kEspionage.get();
}
}
namespace GameCore::Unit {
inline const Utilities::Queue<Operations::Node, 4>& Instance::GetOperationQueue() const {
    return m_kOperations.get();
}
}
namespace GameCore::Unit {
inline int Instance::GetActionCharges() const {
    return m_iActionCharges.get();
}
}
namespace GameCore::Unit {
inline const CombatModifiers& Instance::GetCombatModifiers() const {
    return m_kCombatModifers.get();
}
}
namespace GameCore::Unit {
inline const Trade& Instance::GetTrade() const {
    return m_kTrade.get();
}
}
namespace GameCore::Unit {
inline void Instance::SetAiPlanner(AI::Planning::Instance* planner) {
    m_aiPlanner = planner;
}
}
namespace GameCore::Unit {
inline void Instance::SetDominantOnConquer(bool bChange) {
    m_bDominantConquer.edit() = bChange;
}
}
namespace GameCore::Unit {
inline void Instance::SetExertsZOC(bool bExertZOC) {
    m_bExertZOC = bExertZOC;
}
}
namespace GameCore::Unit {
inline void Instance::SetCanAttackAfterMoving(bool bCanAttack) {
    m_bAttackAfterMoving.edit() = bCanAttack;
}
}
namespace GameCore::Unit {
inline int Instance::GetDisasterCharges() const {
    return m_iDisasterCharges.get();
}
}
namespace GameCore::Unit {
inline void Instance::SetActionCharges(int iSetValue) {
    m_iActionCharges.edit() = iSetValue;
}
}
namespace GameCore::Unit {
inline void Instance::SetAiGoal(const PlotCoord& goal) {
    m_aiGoal = goal;
}
}
namespace GameCore::Unit {
inline PlotCoord Instance::GetAiGoal() const {
    return m_aiGoal.get();
}
}
namespace GameCore::Unit {
inline PlayerTypes Instance::GetBarbarianTargetPlayer() const {
    return m_eBarbarianPlayerTarget.get();
}
}
namespace GameCore::Unit {
inline void Instance::SetBarbarianTargetPlayer(PlayerTypes index) {
    m_eBarbarianPlayerTarget = index;
}
}
namespace GameCore::Unit {
inline bool Instance::IsDominantOnConquer() const {
    return m_bDominantConquer.get();
}
}
namespace GameCore::Unit {
inline const Sight::PlotArray& Instance::GetSightPlots() const {
    return m_kSightPlots.get();
}
}
namespace GameCore::Unit {
inline GameCore::FixedPoint Instance::GetMovesRemaining() const {
    return m_xMovesRemaining.get();
}
}
namespace GameCore::Unit {
inline bool Instance::HasHiddenVisibility() const {
    return m_bHasHiddenVisibility.get() && !m_bHiddenVisibilityForfeited.get();
}
}
namespace GameCore::Unit {
inline void Instance::SetIgnoreResourceMaintenance(bool bIgnore) {
    m_bIgnoreResourceMaintenance.edit() = bIgnore;
}
}
namespace GameCore::Unit {
inline void Instance::SetIgnoreTerrain(GameCore::TerrainTypes eTerrain, bool bIgnore) {
    m_abIgnoreTerrainTypes.edit()[static_cast<std::size_t>(eTerrain)] = bIgnore;
}
}
namespace GameCore::Unit {
inline void Instance::SetIgnoreFeature(GameCore::FeatureTypes eFeature, bool bIgnore) {
    m_abIgnoreFeatureTypes.edit()[static_cast<std::size_t>(eFeature)] = bIgnore;
}
}
namespace GameCore::Unit {
inline void Instance::SetIgnoreZOC(bool bIgnore) {
    m_bIgnoreZOC = bIgnore;
}
}
namespace GameCore::Unit {
inline void Instance::SetInvalidTerrain(GameCore::TerrainTypes eTerrain) {
    m_abInvalidTerrainTypes.edit()[static_cast<std::size_t>(eTerrain)] = true;
}
}
namespace GameCore::Unit {
inline void Instance::SetOriginalOwner(GameCore::PlayerTypes owner) {
    m_eOriginalOwner = owner;
}
}
namespace GameCore::Unit {
inline void Instance::SetEligibleToHeal(bool bValue) {
    m_bEligibleToHeal = bValue;
}
}
namespace GameCore::Unit {
inline void Instance::SetHiddenVisibility(bool bIsHidden) {
    m_bHasHiddenVisibility = bIsHidden;
}
}
namespace GameCore::Unit {
inline bool Instance::HasPendingOperations() const {
    return m_kOperations.get().GetSize() != 0;
}
}
namespace GameCore::Unit {
inline void Instance::SetForfeitHiddenVisibility() {
    m_bHiddenVisibilityForfeited = true;
}
}
namespace GameCore::Unit {
inline bool Instance::GetCanMoveAfterAttacking() const {
    return m_iMoveAfterAttacking.get() > 0;
}
}
namespace GameCore::Unit {
inline void Instance::SetNeedsAttention(bool bState) {
    m_bNeedsAttention.edit() = bState;
}
}
namespace GameCore::Unit {
inline void Instance::SetLocation(const GameCore::PlotCoord& newLocation) {
    m_kLocation = newLocation;
}
}
namespace GameCore::Unit {
inline void Instance::SetNeedsMovementCompletion(bool newMoveComplete) {
    m_bNeedsMovementCompletion = newMoveComplete;
}
}
namespace GameCore::Unit {
inline void Instance::SetBuildCharges(int iSetValue) {
    m_iBuildCharges.edit() = iSetValue;
}
}
namespace GameCore::Unit {
inline void Instance::SetParkCharges(int iSetValue) {
    m_iParkCharges.edit() = iSetValue;
}
}
namespace GameCore::Unit {
inline const SightModifiers& Instance::GetSightModifiers() const {
    return m_kSightModifiers.get();
}
}
namespace GameCore::Unit {
inline int Instance::GetSightRange() const {
    return m_kSightModifiers.get().GetSightRange();
}
}
namespace GameCore::Unit {
inline int Instance::GetEraStrengthModifier() const {
    const GameCore::EraTypes eEra = Context::Globals::GetPlayer(GetOwner()).GetEra();
    if (eEra == static_cast<GameCore::EraTypes>(-1)) return 0;
    const auto* pEraInfo = Definitions::GetEraDefinitions().At(static_cast<uint>(eEra));
    const int iEraModifier = m_iEraStrengthModifier.get();
    return pEraInfo->GetChronologyIndex() * iEraModifier;
}
}
namespace GameCore::Unit {
inline void Instance::ChangeEraStrengthModifier(int iDelta) {
    m_iEraStrengthModifier += iDelta;
}
}
namespace GameCore::Unit {
inline void Instance::ChangeAirSlotModifier(int iChange) {
    m_iAirSlotModifier += iChange;
}
}
namespace GameCore::Unit {
inline FAutoArchive& Instance::GetAutoArchive() {
    return m_syncArchive;
}
}
namespace GameCore::Unit {
inline void Instance::ChangeActionCharges(int iDelta) {
    const int iOldCharges = m_iActionCharges.get();
    m_iActionCharges = Platform::Max<int>(0, iOldCharges + iDelta);
    if (iDelta != 0) {
        Reporting::Event::Send(Reporting::Event::Type(0xb2176dc4u), GetComponentID(), m_iActionCharges.get(), iOldCharges);
    }
}
}
inline bool GameCore::Unit::Instance::IsLevied() const { return m_bIsLevied.get(); }
inline GameCore::MilitaryFormationTypes GameCore::Unit::Instance::GetMilitaryFormation() const { return m_eMilitaryFormation.get(); }
inline bool GameCore::Unit::Instance::NeedsAttention() const { return m_bNeedsAttention.get(); }
inline bool GameCore::Unit::Instance::GetNeedsMovementCompletion() const { return m_bNeedsMovementCompletion.get(); }
inline bool GameCore::Unit::Instance::IsCargo() const { return false; }
inline bool GameCore::Unit::Instance::IsSuicide() const { return false; }
inline int GameCore::Unit::Instance::GetAttacksRemaining() const { return m_iAttacksRemaining.get(); }
inline bool GameCore::Unit::Instance::GetIgnoreTerrainCost() const { return m_bIgnoreTerrainCost.get(); }
inline const GameCore::Unit::MovementModifiers & GameCore::Unit::Instance::GetMovementModifiers() const { return m_kMovementModifiers.get(); }
inline const GameCore::Unit::HealthModifiers & GameCore::Unit::Instance::GetHealthModifiers() const { return m_kHealthModifiers.get(); }
inline const GameCore::Unit::HealthReligionModifiers & GameCore::Unit::Instance::GetHealthReligionModifiers() const { return m_kHealthReligionModifiers.get(); }
inline int GameCore::Unit::Instance::GetParkCharges() const { return m_iParkCharges.get(); }
inline bool GameCore::Unit::Instance::IsEligibleToHeal() const { return m_bEligibleToHeal.get(); }
inline int GameCore::Unit::Instance::GetFortifyTurns() const { return m_iFortifyTurns.get(); }
inline bool GameCore::Unit::Instance::IgnoresZOC() const { return m_bIgnoreZOC.get(); }
inline bool GameCore::Unit::Instance::GetIgnoreResourceMaintenance() { return m_bIgnoreResourceMaintenance.get(); }
inline int GameCore::Unit::Instance::GetUpgradeDiscount() const { return m_iUpgradeDiscount.get(); }
namespace GameCore::Unit {
inline bool Instance::IsFormationMemberReadyToMove(const GameCore::Unit::Instance* compUnit) const {
    if (compUnit) {
        if (compUnit->IsDelayedDeath() || !compUnit->CanMove() || compUnit->HasPendingOperations() ||
            compUnit->GetActivityType() != UnitActivityTypes::ACTIVITY_AWAKE ||
            compUnit->GetAutomateType() != UnitAutomateTypes::NO_AUTOMATE || compUnit->IsBusy())
            return false;
    }
    return true;
}
}
inline int GameCore::Unit::Instance::GetNoDefensiveBonusCount() const {
    return 0;
}
namespace GameCore::Unit {
inline void Instance::SetImmobile(bool bValue) {
    m_bImmobile = bValue;
}
}
namespace GameCore::Unit {
inline bool Instance::CanAttack() const {
    if (!IsCombat() && GetReligion().GetReligiousStrength() <= 0) return false;
    return !GetCombatModifiers().IsCannotAttack();
}
}
namespace GameCore::Unit {
inline bool Instance::MovementDisabledThisTurn() const {
    if (HasAttacked()) return !GetCanMoveAfterAttacking();
    return false;
}
}
namespace GameCore::Unit {
inline Instance::TerrainTypesVector Instance::GetInvalidTerrains() const {
    TerrainTypesVector terrains;
    const int size = static_cast<int>(m_abInvalidTerrainTypes.get().size());
    for (int i = 0; i < size; ++i) {
        const GameCore::TerrainTypes eTerrain = static_cast<GameCore::TerrainTypes>(i);
        if (m_abInvalidTerrainTypes.get()[static_cast<std::size_t>(i)]) {
            terrains.push_back(eTerrain);
        }
    }
    return terrains;
}
}
namespace GameCore::Unit {
inline bool Instance::IsEverFortifyable() const {
    if (!IsCombat() || NoDefensiveBonus()) return false;
    if (GetDomain() != GameCore::DomainTypes::DOMAIN_LAND &&
        GetDomain() != GameCore::DomainTypes::DOMAIN_IMMOBILE) return false;
    return true;
}
}
namespace GameCore::Unit {
inline void Instance::ChangeUpgradeDiscount(int iDiscount) {
    m_iUpgradeDiscount += iDiscount;
    if (m_iUpgradeDiscount.get() < 0) m_iUpgradeDiscount = 0;
}
}
inline int GameCore::Unit::Instance::GetOperationTimer() const { return m_iOperationTimer.get(); }
