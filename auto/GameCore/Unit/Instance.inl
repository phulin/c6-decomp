#pragma once
#include "GameCore/Unit/Instance.hpp"
#include "FAutoVariableAccess.inl"
#include "GameCore/Unit/Instance.inl"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/AI/Planning/Instance.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Rules/Placement/Instance.hpp"
#include "GameCore/Rules/Movement/Instance.hpp"
#include "GameCore/Rules/Units/Shared/Instance.hpp"
#include "GameCore/Rules/Players/Shared/Instance.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/Unit/RockBand.hpp"
#include "GameCore/Unit/GreatPersonAccess.inl"
#include "c6elems.hpp"
#include "GameCore/Reporting/Value.hpp"
#include "FAutoArchivePriority.inl"
#include "GameCore/IndexListDestructor.inl"
#include "GameCore/InvalidID.hpp"
#include "GameCore/ParentPtr.inl"
#include "fastdelegate/FastDelegate1.inl"
#include "FixedPointT.inl"
#include "Types/Vector.inl"
#include "FAutoVariableAccess.inl"
#include "FAutoVariableConstructor.inl"
#include "FAutoVariableDestructor.inl"
#include "AutoVariableString.hpp"
#include "GameCore/Unit/FormationAccess.inl"
#include "GameCore/Unit/BuildCharges.inl"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Unit/Sight/Manager.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Types/Functions.hpp"
#include "GameCore/Player/Formations.hpp"
#include "GameCore/Definitions/GetUnitPromotionClassDefinitions.hpp"
#include "GameCore/Definition/UnitPromotionClass.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Definition/UnitAbility.hpp"
#include "GameCore/Definition/UnitOperation_XP2.hpp"
#include "GameCore/Definition/Civic.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/Technology.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "GameCore/Tag/Repository.hpp"
#include "Data/TypedVariantMap.hpp"
#include "Data/VariantMap.hpp"
#include "FAutoArchive.hpp"
#include "AutoVariable/Functions.hpp"
#include "FAutoVariableBase.hpp"
#include "GameCore/AI/UnitProduction.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/City/Growth.hpp"
#include "GameCore/City/Religion.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/GreatPersonIndividual.hpp"
#include "GameCore/Definition/HeroClass.hpp"
#include "GameCore/Definition/Unit_MODE.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/UnitOperation.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Game/HeroesManager.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Resource/Builder.hpp"
#include "GameCore/Map/IInstance.hpp"
#include "GameCore/Player/Bonuses.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Governors.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Rules/Movement/Functions.hpp"
#include "GameCore/Unit/HealthModifiers.hpp"
#include "GameCore/Unit/InitializationParameters.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Unit/Operations/Fortify.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/Heal.hpp"
#include "GameCore/Unit/Placement.hpp"
#include "GameCore/Unit/Commands/Manager.hpp"
#include "GameCore/Unit/Operations/HarvestResource.hpp"
#include "GameCore/Unit/Operations/RestRepair.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameCore/Unit/Sight/PlotEntry.hpp"
#include "GameCore/Unit/Upgrade/Manager.hpp"
#include "GameCore/Utilities/WeightedVector.hpp"
#include "Platform/Math.inl"
#include "GameEffects/ProposedCombat.hpp"
#include "GameEffects/RequirementSystem.hpp"
#include "GameEffects/Validation.hpp"
#include "RecycledIDContainer.hpp"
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
inline void Instance::SetCanMoveAfterAttacking(int delta) {
    m_iMoveAfterAttacking += delta;
    if (m_iMoveAfterAttacking.get() < 0) m_iMoveAfterAttacking = 0;
}
}
namespace GameCore::Unit {
inline void Instance::SetNeedsAttention(bool bState) {
    m_bNeedsAttention.edit() = bState;
}
}
namespace GameCore::Unit {
inline int Instance::GetBonusPointsPerKillStrength(GameCore::GreatPersonClassTypes eClass) const {
    const int index = static_cast<int>(eClass);
    const auto& points = m_aiBonusPointsPerKillStrength.get();
    int pointsPerKillStrength = 0;
    if (index >= 0 && index < static_cast<int>(points.size())) {
        pointsPerKillStrength = points[static_cast<std::size_t>(index)];
    }
    return pointsPerKillStrength;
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
namespace GameCore::Unit {
inline void Instance::ChangeBonusPointsPerKillStrength(GreatPersonClassTypes eClass, int iChange) {
    const int index = static_cast<int>(eClass);
    if (index >= 0 && index < static_cast<int>(m_aiBonusPointsPerKillStrength.get().size())) {
        m_aiBonusPointsPerKillStrength.edit()[index] += iChange;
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
