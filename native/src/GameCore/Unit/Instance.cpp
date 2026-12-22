#include "fastdelegate/FastDelegate1.inl"
#include "FixedPointT.inl"
#include "Types/Vector.inl"
#include "FAutoVariableAccess.inl"
#include "FAutoVariableConstructor.inl"
#include "FAutoVariableDestructor.inl"
#include "AutoVariableString.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Unit/Sight/Manager.hpp"
#include "GameCore/Player/Instance.hpp"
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
#include <algorithm>
#include <utility>
#include "Data/TypedVariantMap.hpp"
#include "Data/VariantMap.hpp"
#include "FAutoArchive.hpp"
#include "AutoVariable/Functions.hpp"
#include "FAutoVariableBase.hpp"
#include "GameCore/AI/Planning/Instance.hpp"
#include "GameCore/AI/UnitProduction.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/City/Growth.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Religion.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/GreatPersonIndividual.hpp"
#include "GameCore/Definition/HeroClass.hpp"
#include "GameCore/Definition/Unit_MODE.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/UnitOperation.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Game/HeroesManager.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Resource/Builder.hpp"
#include "GameCore/Map/IInstance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Player/Bonuses.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Governors.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Rules/Placement/Instance.hpp"
#include "GameCore/Rules/Movement/Functions.hpp"
#include "GameCore/Rules/Movement/Instance.hpp"
#include "GameCore/Rules/Units/Shared/Instance.hpp"
#include "GameCore/Rules/Players/Shared/Instance.hpp"
#include "GameCore/Unit/Experience.hpp"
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
#include "GameCore/Unit/RockBand.hpp"
#include "GameCore/Unit/Sight/PlotEntry.hpp"
#include "GameCore/Unit/Upgrade/Manager.hpp"
#include "GameCore/Utilities/WeightedVector.hpp"
#include "Platform/Math.inl"
#include "GameEffects/ProposedCombat.hpp"
#include "GameEffects/RequirementSystem.hpp"
#include "GameEffects/Validation.hpp"
#include "RecycledIDContainer.hpp"

// Linux XP2 RVA 0x2c28e00
int GameCore::Unit::Instance::GetNoDefensiveBonusCount() const {
    return 0;
}

namespace GameCore {
constexpr unsigned int INVALID_ID = ~0u;
}

namespace GameCore::Unit {

// Linux XP2 RVA 0x213ccb0
bool Instance::IsGreatPerson() const {
    return m_kGreatPerson.get().IsGreatPerson();
}

// Linux XP2 RVA 0x265af30
bool Instance::IsHero() const {
    return m_kHero.get().IsHero();
}

// Linux XP2 RVA 0x2c27640
void Instance::ChangeTerritoryHealing(GameCore::TerritoryTypes territory, int delta) {
    switch (territory) {
    case TerritoryTypes::ALL_TERRITORIES: return m_kHealthModifiers.edit().ChangeUniversalHealing(delta);
    case TerritoryTypes::FRIENDLY_TERRITORY: return m_kHealthModifiers.edit().ChangeFriendlyTerritoryHeal(delta);
    case TerritoryTypes::NEUTRAL_TERRITORY: return m_kHealthModifiers.edit().ChangeNeutralTerritoryHeal(delta);
    case TerritoryTypes::ENEMY_TERRITORY: return m_kHealthModifiers.edit().ChangeEnemyTerritoryHeal(delta);
    default: return;
    }
}

// Linux XP2 RVA 0x2c29400
bool Instance::RemoveAbilityCount(GameCore::UnitAbilityTypes ability) {
    return ChangeAbilityCount(ability, -1);
}

// Linux XP2 RVA 0x2c295a0
bool Instance::AddAbilityCount(GameCore::UnitAbilityTypes ability) {
    return ChangeAbilityCount(ability, 1);
}

// Linux XP2 RVA 0x1fe4df0
int Instance::GetBarbarianTribeIndex() const {
    return m_iBarbarianTribeIndex.get();
}

// Linux XP2 RVA 0x1fe4e10
void Instance::SetAIType(UnitAITypes aiType) {
    m_eAIType = aiType;
}

// Linux XP2 RVA 0x1fe4e30
void Instance::SetBarbarianTribeIndex(int index) {
    m_iBarbarianTribeIndex = index;
}

// Linux XP2 RVA 0x1fe4f00
IDType Instance::GetAiController() const {
    return m_aiController.get();
}

// Linux XP2 RVA 0x1fe5c10
void Instance::SetAiController(IDType controller) {
    m_aiController = controller;
}

// Linux XP2 RVA 0x20037e0
const Experience& Instance::GetExperience() const {
    return m_kExperience.get();
}

// Linux XP2 RVA 0x203b760
const Archaeology& Instance::GetArchaeology() const {
    return m_kArchaeology.get();
}

// Linux XP2 RVA 0x203b880
const GreatPerson& Instance::GetGreatPerson() const {
    return m_kGreatPerson.get();
}

// Linux XP2 RVA 0x203efc0
const RockBand& Instance::GetRockBand() const {
    return m_kRockBand.get();
}

// Linux XP2 RVA 0x206dfd0
const Espionage& Instance::GetEspionage() const {
    return m_kEspionage.get();
}

// Linux XP2 RVA 0x20e0710
const Utilities::Queue<Operations::Node, 4>& Instance::GetOperationQueue() const {
    return m_kOperations.get();
}

// Linux XP2 RVA 0x20e0900
const Religion& Instance::GetReligion() const {
    return m_kReligion.get();
}

// Linux XP2 RVA 0x213ca00
const AI::Planning::Instance* Instance::GetAiPlanner() const {
    return m_aiPlanner;
}

// Linux XP2 RVA 0x213ccd0
int Instance::GetActionCharges() const {
    return m_iActionCharges.get();
}

// Linux XP2 RVA 0x213cea0
const CombatModifiers& Instance::GetCombatModifiers() const {
    return m_kCombatModifers.get();
}

// Linux XP2 RVA 0x21ac9e0
const Trade& Instance::GetTrade() const {
    return m_kTrade.get();
}

// Linux XP2 RVA 0x21b9e20
void Instance::SetAiPlanner(AI::Planning::Instance* planner) {
    m_aiPlanner = planner;
}

// Linux XP2 RVA 0x2420460
void Instance::SetDominantOnConquer(bool bChange) {
    m_bDominantConquer.edit() = bChange;
}

// Linux XP2 RVA 0x2422860
void Instance::SetExertsZOC(bool bExertZOC) {
    m_bExertZOC = bExertZOC;
}

// Linux XP2 RVA 0x2422c90
void Instance::SetCanAttackAfterMoving(bool bCanAttack) {
    m_bAttackAfterMoving.edit() = bCanAttack;
}

// Linux XP2 RVA 0x242ce30
int Instance::GetDisasterCharges() const {
    return m_iDisasterCharges.get();
}

// Linux XP2 RVA 0x265ae30
const Hero& Instance::GetHero() const {
    return m_kHero.get();
}

// Linux XP2 RVA 0x265ae50
Hero& Instance::EditHero() {
    return m_kHero.edit();
}

// Linux XP2 RVA 0x265b1c0
void Instance::SetActionCharges(int iSetValue) {
    m_iActionCharges.edit() = iSetValue;
}

// Linux XP2 RVA 0x26d74f0
void Instance::SetAiGoal(const PlotCoord& goal) {
    m_aiGoal = goal;
}

// Linux XP2 RVA 0x26d75c0
PlotCoord Instance::GetAiGoal() const {
    return m_aiGoal.get();
}

// Linux XP2 RVA 0x2805b90
PlayerTypes Instance::GetBarbarianTargetPlayer() const {
    return m_eBarbarianPlayerTarget.get();
}

// Linux XP2 RVA 0x28296f0
void Instance::SetBarbarianTargetPlayer(PlayerTypes index) {
    m_eBarbarianPlayerTarget = index;
}

// Linux XP2 RVA 0x28bcef0
bool Instance::IsDominantOnConquer() const {
    return m_bDominantConquer.get();
}

// Linux XP2 RVA 0x2b35a80
const Sight::PlotArray& Instance::GetSightPlots() const {
    return m_kSightPlots.get();
}

// Linux XP2 RVA 0x2c27370
void Instance::SetImmobile(bool bValue) {
    m_bImmobile = bValue;
}

// Linux XP2 RVA 0x20214e0
const Formation::Instance* Instance::GetFormation() const {
    return m_pkFormation;
}

// Linux XP2 RVA 0x20a8dc0
bool Instance::IsDead() const {
    return GetDamage() >= GetMaxDamage();
}

// Linux XP2 RVA 0x213cc90
GameCore::FixedPoint Instance::GetMovesRemaining() const {
    return m_xMovesRemaining.get();
}

// Linux XP2 RVA 0x2182390
bool Instance::CanAttack() const {
    if (!IsCombat() && GetReligion().GetReligiousStrength() <= 0) return false;
    return !GetCombatModifiers().IsCannotAttack();
}

// Linux XP2 RVA 0x21ac9a0
bool Instance::HasHiddenVisibility() const {
    return m_bHasHiddenVisibility.get() && !m_bHiddenVisibilityForfeited.get();
}

// Linux XP2 RVA 0x2422a80
void Instance::SetIgnoreResourceMaintenance(bool bIgnore) {
    m_bIgnoreResourceMaintenance.edit() = bIgnore;
}

// Linux XP2 RVA 0x2422af0
void Instance::SetIgnoreTerrain(GameCore::TerrainTypes eTerrain, bool bIgnore) {
    m_abIgnoreTerrainTypes.edit()[static_cast<std::size_t>(eTerrain)] = bIgnore;
}

// Linux XP2 RVA 0x2422b20
void Instance::SetIgnoreFeature(GameCore::FeatureTypes eFeature, bool bIgnore) {
    m_abIgnoreFeatureTypes.edit()[static_cast<std::size_t>(eFeature)] = bIgnore;
}

// Linux XP2 RVA 0x2422b80
void Instance::SetIgnoreZOC(bool bIgnore) {
    m_bIgnoreZOC = bIgnore;
}

// Linux XP2 RVA 0x2429090
void Instance::SetInvalidTerrain(GameCore::TerrainTypes eTerrain) {
    m_abInvalidTerrainTypes.edit()[static_cast<std::size_t>(eTerrain)] = true;
}

// Linux XP2 RVA 0x263d9c0
void Instance::SetOriginalOwner(GameCore::PlayerTypes owner) {
    m_eOriginalOwner = owner;
}

// Linux XP2 RVA 0x26b0c90
void Instance::SetEligibleToHeal(bool bValue) {
    m_bEligibleToHeal = bValue;
}

// Linux XP2 RVA 0x26b0cc0
void Instance::SetHiddenVisibility(bool bIsHidden) {
    m_bHasHiddenVisibility = bIsHidden;
}

// Linux XP2 RVA 0x2702cd0
bool Instance::HasPendingOperations() const {
    return m_kOperations.get().GetSize() != 0;
}

// Linux XP2 RVA 0x28e0460
void Instance::SetForfeitHiddenVisibility() {
    m_bHiddenVisibilityForfeited = true;
}

// Linux XP2 RVA 0x28e0800
bool Instance::GetCanMoveAfterAttacking() const {
    return m_iMoveAfterAttacking.get() > 0;
}

// Linux XP2 RVA 0x2c28a20
void Instance::SetCanMoveAfterAttacking(int delta) {
    m_iMoveAfterAttacking = m_iMoveAfterAttacking.get() + delta;
    if (m_iMoveAfterAttacking.get() < 0) m_iMoveAfterAttacking = 0;
}

// Linux XP2 RVA 0x293e9c0
void Instance::SetNeedsAttention(bool bState) {
    m_bNeedsAttention.edit() = bState;
}

// Linux XP2 RVA 0x2c23dc0
void Instance::Reset() {
    m_aiAbilitiesPossessed.edit().clear();
    m_aiAbilitiesPossessed.edit().resize(Definitions::GetUnitAbilityDefinitions().GetCount(), 0);
    m_abInvalidTerrainTypes.edit().clear();
    m_abInvalidTerrainTypes.edit().resize(Definitions::GetTerrainDefinitions().GetCount(), false);
    m_abIgnoreTerrainTypes.edit().clear();
    m_abIgnoreTerrainTypes.edit().resize(Definitions::GetTerrainDefinitions().GetCount(), false);
    m_abIgnoreFeatureTypes.edit().clear();
    m_abIgnoreFeatureTypes.edit().resize(Definitions::GetFeatureDefinitions().GetCount(), false);
    m_aiBonusPointsPerKill.edit().clear();
    m_aiBonusPointsPerKill.edit().resize(Definitions::GetGreatPersonClassDefinitions().GetCount(), 0);
    m_aiBonusPointsPerKillStrength.edit().clear();
    m_aiBonusPointsPerKillStrength.edit().resize(Definitions::GetGreatPersonClassDefinitions().GetCount(), 0);
    m_aiBypassWallsPromotionClass.edit().Clear();
    m_aiEnableWallAttackPromotionClass.edit().Clear();
    m_kArchaeology.edit().Reset();
    m_kEspionage.edit().Reset();
    m_kExperience.edit().Reset();
    m_kGreatPerson.edit().Reset();
    m_kReligion.edit().Reset();
    m_kRockBand.edit().Reset();
    m_kTrade.edit().Reset();
    m_kHero.edit().Reset();
    m_kOperationsDisabled.edit().Reset(false);
    const auto& operationDefinitions = Definitions::GetUnitOperation_XP2Definitions();
    for (auto it = operationDefinitions.begin(); it != operationDefinitions.end(); ++it) {
        const auto* kDef = *it;
        const int eOperation = static_cast<int>(Definitions::GetUnitOperationDefinitions().FindIndex(kDef->GetOperationTypeHash()));
        if (eOperation < 0 || !m_kOperationsDisabled.get().IsValidIndex(eOperation)) continue;
        m_kOperationsDisabled.edit()[eOperation] = kDef->IsIsDisabled();
    }
}

// Linux XP2 RVA 0x2c26ab0
bool Instance::Initialize(const GameCore::Unit::InitializationParameters& kParams, bool bScratch) {
    m_formationID = INVALID_ID;
    m_eMilitaryFormation = static_cast<GameCore::MilitaryFormationTypes>(-1);
    CInstance::Initialize(static_cast<GameCore::UnitTypes>(kParams.m_eUnitTypeHash));
    const GameCore::Definition::Unit*const unitReference = GetDefinition();
    m_eAIType = AI::UnitProduction::DefaultUnitAi(GetType());
    if (unitReference && unitReference->GetCombat() > 0) {
        m_eMilitaryFormation = static_cast<GameCore::MilitaryFormationTypes>(0);
    }
    m_iOperationTimer = 0;
    m_xMovesRemaining = GameCore::FixedPoint(0);
    m_iAttacksRemaining = 0;
    m_iDamage = 0;
    m_iFortifyTurns = 0;
    m_iEraStrengthModifier = 0;
    m_bAttackAfterMoving = false;
    m_iMoveAfterAttacking = 0;
    m_bIgnoreTerrainCost = false;
    m_bIgnoreZOC = false;
    m_bExertZOC = false;
    m_bCanSeeThroughFeatures = false;
    m_bCanSeeThroughTerrain = false;
    m_bNeedsMovementCompletion = false;
    m_bEligibleToHeal = false;
    m_bHasHiddenVisibility = false;
    m_bHiddenVisibilityForfeited = false;
    m_bNeedsAttention = false;
    m_bIgnoreResourceMaintenance = false;
    m_aiPlanner = nullptr;
    m_iUpgradeDiscount = -1;
    m_eBarbarianPlayerTarget = static_cast<GameCore::PlayerTypes>(-1);
    m_iBarbarianTribeIndex = 0;
    m_bDominantConquer = false;
    m_bIsLevied = kParams.m_StartsLevied;
    m_iAirSlotModifier = 0;
    m_kHealthModifiers.edit().Reset();
    m_kHealthReligionModifiers.edit().Reset();
    m_kCombatModifers.edit().Reset();
    m_kMovementModifiers.edit().Reset();
    m_kSightModifiers.edit().Reset();
    m_kAttackRangeModifiers.edit().Reset();
    m_iAttacksRemaining = GetMaxNumAttacks();
    SetCanAttackAfterMoving(true);
    Reset();
    if (unitReference) {
        m_kSightModifiers.edit().SetSightRange(unitReference->GetBaseSightRange());
        m_kAttackRangeModifiers.edit().m_iAttackRange = unitReference->GetRange();
        m_xMovesRemaining = GameCore::FixedPoint(GetMaxMoves());
        m_iBuildCharges = unitReference->GetBuildCharges();
        m_iParkCharges = unitReference->GetParkCharges();
        m_iDisasterCharges.edit() = unitReference->GetDisasterCharges();
    } else {
        m_kSightModifiers.edit().SetSightRange(3);
        m_xMovesRemaining = GameCore::FixedPoint(2);
    }
    m_kReligion.edit().Initialize(this);
    m_kRockBand.edit().Initialize(this);
    m_kHero.edit().Initialize(this);
    if (unitReference && unitReference->IsExtractsArtifacts()) m_kArchaeology.edit().Initialize(this);
    if (unitReference && unitReference->IsSpy()) m_kEspionage.edit().Initialize(this);
    if (unitReference) m_bExertZOC = unitReference->IsZoneOfControl();
    if (unitReference) {
        const auto* unitModeReference = Definitions::GetUnit_MODEDefinitions().Find(unitReference->GetTypeHash());
        if (unitModeReference) m_iActionCharges = unitModeReference->GetActionCharges();
    }
    SetInvalidTerrain(static_cast<GameCore::TerrainTypes>(16));
    AddInitialAbilities();
    Context::Globals::GetPlayer(m_eOwner.get()).EditUnits().AssignBasePromotions(this);
    if (unitReference && unitReference->GetInitialLevel() >= 2 && !bScratch) {
        const int iNeededExperience = GetExperience().GetExperienceForNextLevel();
        EditExperience().ChangeExperience(iNeededExperience);
    }
    if (unitReference) {
        const auto& heroClasses = Definitions::GetHeroClassDefinitions();
        for (auto it = heroClasses.begin(); it != heroClasses.end(); ++it) {
            const auto* pkHeroInfo = *it;
            if (pkHeroInfo && pkHeroInfo->GetUnitTypeHash() == unitReference->GetTypeHash()) {
                EditHero().Set(static_cast<GameCore::HeroClassTypes>(pkHeroInfo->GetCollectionIndex()));
                break;
            }
        }
    }
    const int iInitLifespan = ::GameCore::Rules::Units::Shared::Instance::GetUnitBaseLifespan(GetType());
    if (iInitLifespan > 0) EditDynamicProperties().SetVariant(0xb16c65f9u, iInitLifespan);
    return true;
}

// Linux XP2 RVA 0x2c24f10
Instance::Instance()
    : m_aiController(AutoVariableString("m_aiController"), m_syncArchive),
      m_aiGoal(AutoVariableString("m_aiGoal"), m_syncArchive),
      m_bIsLevied(AutoVariableString("m_bIsLevied"), m_syncArchive, false, false),
      m_aiAbilitiesPossessed(AutoVariableString("m_aiAbilitiesPossessed"), m_syncArchive),
      m_abInvalidTerrainTypes(AutoVariableString("m_abInvalidTerrainTypes"), m_syncArchive),
      m_abIgnoreTerrainTypes(AutoVariableString("m_abIgnoreTerrainTypes"), m_syncArchive),
      m_abIgnoreFeatureTypes(AutoVariableString("m_abIgnoreFeatureTypes"), m_syncArchive),
      m_aiBonusPointsPerKill(AutoVariableString("m_aiBonusPointsPerKill"), m_syncArchive),
      m_aiBonusPointsPerKillStrength(AutoVariableString("m_aiBonusPointsPerKillStrength"), m_syncArchive),
      m_aiBypassWallsPromotionClass(AutoVariableString("m_aiBypassWallsPromotionClass"), m_syncArchive),
      m_aiEnableWallAttackPromotionClass(AutoVariableString("m_aiEnableWallAttackPromotionClass"), m_syncArchive),
      m_eMilitaryFormation(AutoVariableString("m_eMilitaryFormation"), m_syncArchive),
      m_iDamage(AutoVariableString("m_iDamage"), m_syncArchive, true),
      m_iFortifyTurns(AutoVariableString("m_iFortifyTurns"), m_syncArchive),
      m_xMovesRemaining(AutoVariableString("m_xMovesRemaining"), m_syncArchive),
      m_iAttacksRemaining(AutoVariableString("m_iAttacksRemaining"), m_syncArchive),
      m_iOperationTimer(AutoVariableString("m_iOperationTimer"), m_syncArchive),
      m_iBuildCharges(AutoVariableString("m_iBuildCharges"), m_syncArchive),
      m_iParkCharges(AutoVariableString("m_iParkCharges"), m_syncArchive),
      m_iActionCharges(AutoVariableString("m_iActionCharges"), m_syncArchive),
      m_iAirSlotModifier(AutoVariableString("m_iAirSlotModifier"), m_syncArchive),
      m_bDominantConquer(AutoVariableString("m_bDominantConquer"), m_syncArchive),
      m_iUpgradeDiscount(AutoVariableString("m_iUpgradeDiscount"), m_syncArchive),
      m_iDisasterCharges(AutoVariableString("m_iDisasterCharges"), m_syncArchive),
      m_iEraStrengthModifier(AutoVariableString("m_iEraStrengthModifier"), m_syncArchive),
      m_iBarbarianTribeIndex(AutoVariableString("m_iBarbarianTribeIndex"), m_syncArchive, -1, false),
      m_eBarbarianPlayerTarget(AutoVariableString("m_eBarbarianPlayerTarget"), m_syncArchive, PlayerTypes::NO_PLAYER, false),
      m_bAttackAfterMoving(AutoVariableString("m_bAttackAfterMoving"), m_syncArchive),
      m_iMoveAfterAttacking(AutoVariableString("m_iMoveAfterAttacking"), m_syncArchive),
      m_bIgnoreTerrainCost(AutoVariableString("m_bIgnoreTerrainCost"), m_syncArchive),
      m_bIgnoreZOC(AutoVariableString("m_bIgnoreZOC"), m_syncArchive),
      m_bExertZOC(AutoVariableString("m_bExertZOC"), m_syncArchive),
      m_bCanSeeThroughFeatures(AutoVariableString("m_bCanSeeThroughFeatures"), m_syncArchive),
      m_bCanSeeThroughTerrain(AutoVariableString("m_bCanSeeThroughTerrain"), m_syncArchive),
      m_bNeedsMovementCompletion(AutoVariableString("m_bNeedsMovementCompletion"), m_syncArchive),
      m_bEligibleToHeal(AutoVariableString("m_bEligibleToHeal"), m_syncArchive, false, true),
      m_bHasHiddenVisibility(AutoVariableString("m_bHasHiddenVisibility"), m_syncArchive),
      m_bHiddenVisibilityForfeited(AutoVariableString("m_bHiddenVisibilityForfeited"), m_syncArchive),
      m_bNeedsAttention(AutoVariableString("m_bNeedsAttention"), m_syncArchive),
      m_bIgnoreResourceMaintenance(AutoVariableString("m_bIgnoreResourceMaintenance"), m_syncArchive),
      m_kHealthModifiers(AutoVariableString("m_kHealthModifiers"), m_syncArchive),
      m_kHealthReligionModifiers(AutoVariableString("m_kHealthReligionModifiers"), m_syncArchive),
      m_kCombatModifers(AutoVariableString("m_kCombatModifers"), m_syncArchive),
      m_kMovementModifiers(AutoVariableString("m_kMovementModifiers"), m_syncArchive),
      m_kSightModifiers(AutoVariableString("m_kSightModifiers"), m_syncArchive),
      m_kAttackRangeModifiers(AutoVariableString("m_kAttackRangeModifiers"), m_syncArchive),
      m_kArchaeology(AutoVariableString("m_kArchaeology"), m_syncArchive),
      m_kEspionage(AutoVariableString("m_kEspionage"), m_syncArchive),
      m_kExperience(AutoVariableString("m_kExperience"), m_syncArchive),
      m_kGreatPerson(AutoVariableString("m_kGreatPerson"), m_syncArchive),
      m_kReligion(AutoVariableString("m_kReligion"), m_syncArchive),
      m_kRockBand(AutoVariableString("m_kRockBand"), m_syncArchive),
      m_kTrade(AutoVariableString("m_kTrade"), m_syncArchive),
      m_kSightPlots(AutoVariableString("m_kSightPlots"), m_syncArchive),
      m_formationID(AutoVariableString("m_formationID"), m_syncArchive),
      m_pkFormation(nullptr),
      m_aiPlanner(nullptr),
      m_kOperationsDisabled(AutoVariableString("m_kOperationsDisabled"), m_syncArchive),
      m_kOperations(AutoVariableString("m_kOperations"), m_syncArchive),
      m_kHero(),
      m_ModifierObject() {
    m_kArchaeology.edit().Initialize(this);
    m_kEspionage.edit().Initialize(this);
    m_kExperience.edit().Initialize(this);
    m_kGreatPerson.edit().Initialize(this);
    m_kTrade.edit().Initialize(this);
    m_kReligion.edit().Initialize(this);
    m_kRockBand.edit().Initialize(this);
    m_kHero.edit().Initialize(this);
    m_formationID.SetDeltaDesyncCallback(
        fastdelegate::FastDelegate1<FAutoVariableBase*, void>(this, &Instance::OnFormationIDChanged));
    m_syncArchive.getHeader().SetPriority(1);
    m_syncArchive.SetDebugFullPayloadDeltaUnion(true);
}

// Linux XP2 RVA 0x2c263c0
void Instance::OnFormationIDChanged(FAutoVariableBase*) {
    m_pkFormation = Context::Globals::GetPlayer(m_eOwner.get()).GetFormations().Find(m_formationID.get());
}

// Linux XP2 RVA 0x2c263f0
// Linux XP2 RVA 0x2c26a70
Instance::~Instance() {
    SetModifierObject(nullptr);
    if (auto* gameEffects = Context::Globals::GetGame()->GetGameEffects()) {
        GameEffects::Validation validation(*gameEffects);
        validation.Check_NoUnitReferences(this);
    }
}

// Linux XP2 RVA 0x2c27140
int Instance::GetMaxNumAttacks() const {
    int iNumAttacks = Context::Globals::GetParameters()->COMBAT_MAX_NUM_ATTACKS();
    int iAttackCount = iNumAttacks;
    if (iAttackCount == 0) iAttackCount = 1;
    return m_kCombatModifers.get().GetBonusAttacks() + iAttackCount;
}

// Linux XP2 RVA 0x2c27360
bool Instance::IsBusy() const {
    return GetOperationTimer() > 0;
}

// Linux XP2 RVA 0x2c27440
void Instance::SetMilitaryFormation(GameCore::MilitaryFormationTypes eMilitaryFormation) {
    if (m_eMilitaryFormation != eMilitaryFormation) {
        m_eMilitaryFormation = eMilitaryFormation;
        GameCore::Game::Instance* game = Context::Globals::GetGame();
        GameCore::Game::Signals& gameSignals = game->GetSignals();
        if (eMilitaryFormation == static_cast<GameCore::MilitaryFormationTypes>(1)) {
            Reporting::Event::Send(Reporting::Event::Type(0x577efb25u), GetComponentID());
            gameSignals.OnUnitCorpsFormed.Dispatch(this);
        } else if (eMilitaryFormation == static_cast<GameCore::MilitaryFormationTypes>(2)) {
            Reporting::Event::Send(Reporting::Event::Type(0x1c3f4eb5u), GetComponentID());
            gameSignals.OnUnitArmyFormed.Dispatch(this);
        }
    }
}

// Linux XP2 RVA 0x2c273d0
bool Instance::CanBeLevied(GameCore::PlayerTypes subjectPlayer) const {
    bool bCanBeLevied = false;
    if (GetOriginalOwner() == subjectPlayer && !IsDelayedDeath()) {
        bCanBeLevied = true;
        if (!IsCombat()) {
            bCanBeLevied = GetFormationClass() == static_cast<GameCore::FormationClassTypes>(1);
        }
    }
    return bCanBeLevied;
}

// Linux XP2 RVA 0x2c27520
void Instance::SetDamage(int iNewValue) {
    const int iOldValue = m_iDamage.get();
    const int iMaxDamage = Context::Globals::GetParameters()->COMBAT_MAX_HIT_POINTS();
    m_iDamage = GameCore::Utilities::Range(iNewValue, 0, iMaxDamage);
    if (iOldValue != m_iDamage.get()) {
        Reporting::Event::Send(Reporting::Event::Type(0xf8a5ab14u), GetComponentID(), m_iDamage.get(), iOldValue, GetMaxDamage());
    }
    if (m_iDamage.get() <= 0 && HasPendingOperations()) {
        const auto& queue = GetOperationQueue();
        if (queue.Front()->eOperation == GameCore::Unit::Operations::Heal::GetOperationType()) {
            GameCore::Unit::Operations::Manager::Edit().Clear(this);
        }
    }
}

// Linux XP2 RVA 0x2c27630
void Instance::ChangeDamage(int iChange) {
    SetDamage(m_iDamage.get() + iChange);
}

// Linux XP2 RVA 0x2c27f70
void Instance::SetProcessedTurn(bool bNewValue) {
    if (m_bProcessedTurn != bNewValue) {
        m_bProcessedTurn = bNewValue;
        if (m_bProcessedTurn.get()) {
            Reporting::Event::Send(Reporting::Event::Type(0xd70ba51fu), GetComponentID());
        }
    }
}

// Linux XP2 RVA 0x2c276c0
void Instance::ChangeTerritoryHealingReligion(GameCore::TerritoryTypes eTerritory, int iChange) {
    switch (eTerritory) {
    case TerritoryTypes::ALL_TERRITORIES:
        return m_kHealthReligionModifiers.edit().ChangeUniversalHealingReligion(iChange);
    case TerritoryTypes::FRIENDLY_TERRITORY:
        return m_kHealthReligionModifiers.edit().ChangeFriendlyTerritoryHealReligion(iChange);
    case TerritoryTypes::NEUTRAL_TERRITORY:
        return m_kHealthReligionModifiers.edit().ChangeNeutralTerritoryHealReligion(iChange);
    case TerritoryTypes::ENEMY_TERRITORY:
        return m_kHealthReligionModifiers.edit().ChangeEnemyTerritoryHealReligion(iChange);
    default:
        return;
    }
}

// Linux XP2 RVA 0x2c27740
GameCore::FixedPoint Instance::GetMovementMovesRemaining() const {
    if (MovementDisabledThisTurn()) return GameCore::FixedPoint(0);
    return m_xMovesRemaining.get();
}

// Linux XP2 RVA 0x2c27780
bool Instance::MovementDisabledThisTurn() const {
    if (HasAttacked()) return !GetCanMoveAfterAttacking();
    return false;
}

// Linux XP2 RVA 0x2c277a0
GameCore::FixedPoint Instance::GetFormationMovesRemaining() const {
    const auto* pkFormation = GetFormation();
    if (pkFormation) return pkFormation->GetMovesRemaining();
    return GameCore::FixedPoint(-1);
}

// Linux XP2 RVA 0x2c277d0
int Instance::GetFormationMaxMoves() const {
    const auto* pkFormation = GetFormation();
    if (pkFormation) return pkFormation->GetMaxMoves();
    return -1;
}

// Linux XP2 RVA 0x2c27930
bool Instance::CanMove() const {
    return GetMovesRemaining() > GameCore::FixedPoint(0);
}

// Linux XP2 RVA 0x2c277f0
bool Instance::ChangeMovesRemaining(GameCore::FixedPoint xDelta) {
    GameCore::FixedPoint xNewMovesRemaining = m_xMovesRemaining.get() + xDelta;
    if (xNewMovesRemaining < GameCore::FixedPoint(0)) xNewMovesRemaining = 0;
    if (m_xMovesRemaining != xNewMovesRemaining) {
        m_xMovesRemaining = xNewMovesRemaining;
        Reporting::Event::Send(Reporting::Event::Type(0xc50d66d6u), GetComponentID(), m_xMovesRemaining.get());
        if (m_xMovesRemaining.get() == GameCore::FixedPoint(0)) {
            Reporting::Event::Send(Reporting::Event::Type(0xe992f3cdu), GetComponentID());
        }
        if (EditFormation()) EditFormation()->SyncMovesRemaining();
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2c27970
bool Instance::HasAttacked() const {
    return m_iAttacksRemaining.get() < GetMaxNumAttacks();
}

// Linux XP2 RVA 0x2c27d40
void Instance::FinishMoves() {
    const GameCore::FixedPoint xZero(0);
    if (m_xMovesRemaining == xZero) return;
    auto* pkFormation = EditFormation();
    if (!pkFormation) return;
    m_xMovesRemaining = xZero;
    m_bNeedsAttention = false;
    Reporting::Event::Send(Reporting::Event::Type(0xc50d66d6u), GetComponentID(), m_xMovesRemaining.get());
    Reporting::Event::Send(Reporting::Event::Type(0xe992f3cdu), GetComponentID());
    pkFormation->SyncMovesRemaining();
}

// Linux XP2 RVA 0x2c27ba0
Instance::TerrainTypesVector Instance::GetInvalidTerrains() const {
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

// Linux XP2 RVA 0x2c27c30
bool Instance::GetInvalidTerrain(GameCore::TerrainTypes eTerrain) const {
    const int size = static_cast<int>(m_abInvalidTerrainTypes.get().size());
    if (eTerrain == static_cast<GameCore::TerrainTypes>(-1) || size <= static_cast<int>(eTerrain)) return false;
    return m_abInvalidTerrainTypes.get()[static_cast<std::size_t>(eTerrain)];
}

// Linux XP2 RVA 0x2c27c70
void Instance::RemoveInvalidTerrain(GameCore::TerrainTypes eTerrain) {
    const int size = static_cast<int>(m_abInvalidTerrainTypes.get().size());
    if (eTerrain != static_cast<GameCore::TerrainTypes>(-1) && size > static_cast<int>(eTerrain)) {
        m_abInvalidTerrainTypes.edit()[static_cast<std::size_t>(eTerrain)] = false;
    }
}

// Linux XP2 RVA 0x2c27cc0
bool Instance::GetIgnoreTerrain(GameCore::TerrainTypes eTerrain) const {
    const int size = static_cast<int>(m_abInvalidTerrainTypes.get().size());
    if (eTerrain == static_cast<GameCore::TerrainTypes>(-1) || size <= static_cast<int>(eTerrain)) return false;
    return m_abIgnoreTerrainTypes.get()[static_cast<std::size_t>(eTerrain)];
}

// Linux XP2 RVA 0x2c27d00
bool Instance::GetIgnoreFeature(GameCore::FeatureTypes eFeature) const {
    const int size = static_cast<int>(m_abIgnoreFeatureTypes.get().size());
    if (eFeature == static_cast<GameCore::FeatureTypes>(-1) || size <= static_cast<int>(eFeature)) return false;
    return m_abIgnoreFeatureTypes.get()[static_cast<std::size_t>(eFeature)];
}

// Linux XP2 RVA 0x2c27e40
bool Instance::ChangeAttacksRemaining(int iDelta) {
    const int iOldValue = m_iAttacksRemaining.get();
    int iNewAttacksRemaining = iOldValue + iDelta;
    if (iNewAttacksRemaining < 0) iNewAttacksRemaining = 0;
    if (iNewAttacksRemaining == iOldValue) return false;
    m_iAttacksRemaining = iNewAttacksRemaining;
    Reporting::Event::Send(Reporting::Event::Type(0x35597c21u), GetComponentID(), m_iAttacksRemaining.get());
    return true;
}

// Linux XP2 RVA 0x2c27eb0
void Instance::SetAttacksRemaining(int iNewAttacksRemaining) {
    if (m_iAttacksRemaining.get() == iNewAttacksRemaining) return;
    m_iAttacksRemaining = iNewAttacksRemaining;
    Reporting::Event::Send(Reporting::Event::Type(0x35597c21u), GetComponentID(), m_iAttacksRemaining.get());
}

// Linux XP2 RVA 0x2c27f20
bool Instance::GetCanAttackAfterMoving() const {
    if (!m_bAttackAfterMoving.get()) {
        const GameCore::Definition::Unit* pUnitDef = GetDefinition();
        if (!pUnitDef) return false;
        return GetMaxMoves() > pUnitDef->GetBaseMoves();
    }
    return m_bAttackAfterMoving.get();
}

// Linux XP2 RVA 0x2c27180
int Instance::GetMaxMoves() const {
    int iMovement = GetBaseMoves(static_cast<GameCore::DomainTypes>(-1));
    iMovement += m_kMovementModifiers.get().GetExtraMoves();
    const auto& kPlayer = Context::Globals::GetPlayer(GetOwner());
    iMovement += kPlayer.GetDiplomacy().GetCurrentDiplomaticMovementModifier();
    const GameCore::Map::Plot::Instance* pkPlot = GetPlot();
    if (pkPlot) {
        if (!IsEmbarked() && pkPlot->GetMovementCost() == 1) {
            iMovement += m_kMovementModifiers.get().GetClearTerrainStartMovement();
        }
        const auto eTerritory = Rules::Movement::Get().GetDiplomaticTerritory(m_eOwner.get(), pkPlot);
        if (eTerritory == TerritoryTypes::FRIENDLY_TERRITORY) {
            iMovement += m_kMovementModifiers.get().GetFriendlyTerritoryStartMovement();
        } else if (Rules::Movement::Get().GetDiplomaticTerritory(m_eOwner.get(), pkPlot) == TerritoryTypes::ENEMY_TERRITORY) {
            iMovement += m_kMovementModifiers.get().GetEnemyTerritoryStartMovement();
        }
    }
    return iMovement;
}

// Linux XP2 RVA 0x2c27990
int Instance::GetBaseMoves(GameCore::DomainTypes eMovementDomain) const {
    const GameCore::Definition::Unit*const pUnitInfo = GetDefinition();
    int iMovement = 0;
    if (!pUnitInfo) return iMovement;
    const GameCore::DomainTypes eUnitsBaseDomain = GetDomain();
    if (eMovementDomain != static_cast<GameCore::DomainTypes>(0)) {
        const bool bNoMovementDomain = eMovementDomain == static_cast<GameCore::DomainTypes>(-1);
        if (bNoMovementDomain && eUnitsBaseDomain != GameCore::DomainTypes::DOMAIN_AIR && IsEmbarked()) {
            goto embarked;
        }
        if (eUnitsBaseDomain == eMovementDomain || bNoMovementDomain ||
            eUnitsBaseDomain == GameCore::DomainTypes::DOMAIN_HOVER ||
            eUnitsBaseDomain == GameCore::DomainTypes::DOMAIN_AIR) return pUnitInfo->GetBaseMoves();
        return iMovement;
    } else {
        if (CanEmbark()) goto embarked;
        if (eUnitsBaseDomain != eMovementDomain) return iMovement;
    }
    return pUnitInfo->GetBaseMoves();

embarked:
    if (GetCombatModifiers().CanFightWhileEmbarked()) return pUnitInfo->GetBaseMoves();
    const int iEmbarkedMovement = Context::Globals::GetParameters()->MOVEMENT_WHILE_EMBARKED_BASE();
    const auto& kPlayer = Context::Globals::GetPlayer(GetOwner());
    return iEmbarkedMovement + kPlayer.GetUnits().GetEmbarkedMovementModifier();
}

// Linux XP2 RVA 0x2c27a90
bool Instance::CanEmbark() const {
    if (GetDomain() == GameCore::DomainTypes::DOMAIN_SEA) return false;
    if (Context::Globals::GetPlayer(GetOwner()).GetUnits().CanEmbark(GetType())) return true;
    if (GetOriginalOwner() == GetOwner()) return false;
    if (!Player::Manager::GetInstance().IsValid(GetOriginalOwner())) return false;
    return Context::Globals::GetPlayer(GetOriginalOwner()).GetUnits().CanEmbark(GetType());
}

// Linux XP2 RVA 0x2c27b50
bool Instance::HasMoved() const {
    const GameCore::FixedPoint xMovesRemaining = GetMovesRemaining();
    const GameCore::FixedPoint xMaxMoves(GetMaxMoves());
    return xMovesRemaining < xMaxMoves;
}

// Linux XP2 RVA 0x2c281e0
int Instance::GetFormationUnitCount() const {
    const auto* pkFormation = GetFormation();
    if (pkFormation) return pkFormation->GetUnitCount();
    return -1;
}

// Linux XP2 RVA 0x2c28320
bool Instance::IsReadyToAutomate() const {
    if (!CanMove()) return false;
    return !HasPendingOperations();
}

// Linux XP2 RVA 0x2c28340
void Instance::SetFormation(GameCore::Formation::Instance* newFormation) {
    m_pkFormation = newFormation;
    if (newFormation) {
        m_formationID = newFormation->GetID();
    } else {
        m_formationID = INVALID_ID;
    }
}

// Linux XP2 RVA 0x2c28180
bool Instance::IsFormationMemberReadyToMove(const GameCore::Unit::Instance* compUnit) const {
    if (!compUnit) return true;
    if (compUnit->IsDelayedDeath()) return false;
    if (!compUnit->CanMove()) return false;
    if (compUnit->HasPendingOperations()) return false;
    if (static_cast<int>(compUnit->GetActivityType()) != 0x6b25012e) return false;
    if (static_cast<int>(compUnit->GetAutomateType()) != -1) return false;
    if (compUnit->IsBusy()) return false;
    return true;
}

// Linux XP2 RVA 0x2c280f0
bool Instance::CanCyclePast() const {
    if (!GetLocation().IsValid() || IsDelayedDeath() || !GetFormation()) return true;
    if (NeedsAttention() || HasAdjacentMove()) return false;
    if (GameCore::Unit::Commands::Manager::Edit().HoldCycling(this)) return false;
    return !GameCore::Unit::Operations::Manager::Edit().HoldCycling(this);
}

// Linux XP2 RVA 0x2c28200
bool Instance::HasAdjacentMove() const {
    const GameCore::FixedPoint xMovesRemaining = GetMovesRemaining();
    for (int i = 0; i < 6; ++i) {
        const GameCore::Map::Instance* map = Context::Globals::GetMap();
        const auto* pkAdjacentPlot = map->GetAdjacentPlot(GetLocation(), static_cast<GameCore::DirectionTypes>(i));
        if (!pkAdjacentPlot) continue;
        const GameCore::PlotCoord location = pkAdjacentPlot->GetLocation();
        if (!location.IsValid()) continue;
        GameCore::PlotCoord output;
        if (GameCore::Unit::Placement::IsValidLocation(this, location, 1, &output, INT_MAX, {}) != 1) continue;
        if (!HasMoved() || pkAdjacentPlot->GetMovementCost() <= xMovesRemaining.AsInt()) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2c28020
bool Instance::IsReadyToMove() const {
    if (!IsFormationMemberReadyToMove(this)) return false;
    if (GetFormationUnitCount() < 2) return true;
    const GameCore::Formation::Instance*const pkFormation = GetFormation();
    const GameCore::Player::Units& pkUnits = Context::Globals::GetPlayer(pkFormation->GetOwner()).GetUnits();
    const uint formationID = GetID();
    for (uint i = 0; i < pkFormation->GetUnitCount(); ++i) {
        const uint unitID = pkFormation->GetUnitID(i);
        if (unitID == formationID) continue;
        const GameCore::Unit::Instance* formationUnit = pkUnits.Find(unitID);
        if (formationUnit && !IsFormationMemberReadyToMove(formationUnit)) return false;
    }
    return true;
}

// Linux XP2 RVA 0x2c27ff0
bool Instance::IsReadyToSelect() const {
    if (!IsReadyToMove() || IsAutomated()) return false;
    return !CanCyclePast();
}

// Linux XP2 RVA 0x2c289f0
int Instance::GetRange() const {
    return m_kAttackRangeModifiers.get().m_iAttackRange;
}

// Linux XP2 RVA 0x2c28da0
bool Instance::IsFortifyable() const {
    return IsEverFortifyable();
}

// Linux XP2 RVA 0x2c28db0
bool Instance::IsEverFortifyable() const {
    if (!IsCombat() || NoDefensiveBonus()) return false;
    if (GetDomain() != GameCore::DomainTypes::DOMAIN_LAND &&
        GetDomain() != GameCore::DomainTypes::DOMAIN_IMMOBILE) return false;
    return true;
}

// Linux XP2 RVA 0x2c28df0
bool Instance::NoDefensiveBonus() const {
    return GetDomain() == GameCore::DomainTypes::DOMAIN_SEA;
}

// Linux XP2 RVA 0x2c28e10
bool Instance::ExertsZOC() const {
    if (IsEmbarked()) return false;
    return m_bExertZOC.get();
}

// Linux XP2 RVA 0x2c28e30
bool Instance::HasMovedIntoZOC() const {
    if (!m_pkFormation) return false;
    return m_pkFormation->HasMovedIntoZOC();
}

// Linux XP2 RVA 0x2c29020
void Instance::SetFortifyTurns(int iTurns) {
    m_iFortifyTurns = iTurns >= 0 ? iTurns : 0;
}

// Linux XP2 RVA 0x2c29090
int Instance::GetBonusPointsPerKill(GameCore::GreatPersonClassTypes eClass) const {
    const int index = static_cast<int>(eClass);
    const auto& points = m_aiBonusPointsPerKill.get();
    int pointsPerKill = 0;
    if (index >= 0 && index < static_cast<int>(points.size())) {
        pointsPerKill = points[static_cast<std::size_t>(index)];
    }
    return pointsPerKill;
}

// Linux XP2 RVA 0x2c29120
int Instance::GetBonusPointsPerKillStrength(GameCore::GreatPersonClassTypes eClass) const {
    const int index = static_cast<int>(eClass);
    const auto& points = m_aiBonusPointsPerKillStrength.get();
    int pointsPerKillStrength = 0;
    if (index >= 0 && index < static_cast<int>(points.size())) {
        pointsPerKillStrength = points[static_cast<std::size_t>(index)];
    }
    return pointsPerKillStrength;
}

// Linux XP2 RVA 0x2c291b0
int Instance::GetAirSlots() const {
    const GameCore::Definition::Unit* pUnitDef = GetDefinition();
    if (!pUnitDef) return 0;
    return pUnitDef->GetAirSlots() + m_iAirSlotModifier.get();
}

// Linux XP2 RVA 0x2c293b0
bool Instance::HasAbility(GameCore::UnitAbilityTypes eAbility) const {
    const int index = static_cast<int>(Types::GetIndex(eAbility));
    const int size = static_cast<int>(m_aiAbilitiesPossessed.get().size());
    if (index == -1 || index >= size) return false;
    return m_aiAbilitiesPossessed.get()[static_cast<std::size_t>(index)] > 0;
}

// Linux XP2 RVA 0x2c29680
bool Instance::HasBypassWallsPromotionClass(GameCore::UnitPromotionClassTypes ePromotionClass) const {
    const auto* pDefinition = Definitions::GetUnitPromotionClassDefinitions().Find(static_cast<uint>(ePromotionClass));
    if (!pDefinition) return false;
    return m_aiBypassWallsPromotionClass.get().Find(pDefinition->GetTypeHash());
}

// Linux XP2 RVA 0x2c296d0
bool Instance::HasAnyBypassWallsPromotionClass() const {
    return !m_aiBypassWallsPromotionClass.get().Empty();
}

// Linux XP2 RVA 0x2c29770
bool Instance::HasEnableWallAttackPromotionClass(GameCore::UnitPromotionClassTypes ePromotionClass) const {
    const auto* pDefinition = Definitions::GetUnitPromotionClassDefinitions().Find(static_cast<uint>(ePromotionClass));
    if (!pDefinition) return false;
    return m_aiEnableWallAttackPromotionClass.get().Find(pDefinition->GetTypeHash());
}

// Linux XP2 RVA 0x2c297c0
bool Instance::HasAnyEnableWallAttackPromotionClass() const {
    return !m_aiEnableWallAttackPromotionClass.get().Empty();
}

// Linux XP2 RVA 0x2c297e0
bool Instance::IsOperationDisabled(GameCore::UnitOperationTypes eOperation) const {
    const int index = Definitions::GetUnitOperationDefinitions().FindIndex(static_cast<uint>(eOperation));
    if (!m_kOperationsDisabled.get().IsValidIndex(index)) return false;
    return m_kOperationsDisabled.get()[index];
}

// Linux XP2 RVA 0x2c29830
void Instance::SetOperationDisabled(GameCore::UnitOperationTypes eOperation, bool newValue) {
    const int index = Definitions::GetUnitOperationDefinitions().FindIndex(static_cast<uint>(eOperation));
    if (!m_kOperationsDisabled.get().IsValidIndex(index)) return;
    m_kOperationsDisabled.edit()[index] = newValue;
}

// Linux XP2 RVA 0x2c439a0
void Instance::SetLocation(const GameCore::PlotCoord& newLocation) {
    m_kLocation = newLocation;
}

// Linux XP2 RVA 0x2c439b0
void Instance::SetNeedsMovementCompletion(bool newMoveComplete) {
    m_bNeedsMovementCompletion = newMoveComplete;
}

// Linux XP2 RVA 0x2c28ae0
void Instance::ChangeBuildCharges(int iChange) {
    const int iOldCharges = m_iBuildCharges.get();
    m_iBuildCharges = Platform::Max<int>(0, iOldCharges + iChange);
    if (iChange != 0) {
        Reporting::Event::Send(Reporting::Event::Type(0xb2176dc4u), GetComponentID(), m_iBuildCharges.get(), iOldCharges);
    }
}

// Linux XP2 RVA 0x2d81920
void Instance::SetBuildCharges(int iSetValue) {
    m_iBuildCharges.edit() = iSetValue;
}

// Linux XP2 RVA 0x2c28b70
void Instance::ChangeParkCharges(int iChange) {
    const int iOldCharges = m_iParkCharges.get();
    m_iParkCharges = Platform::Max<int>(0, iOldCharges + iChange);
    if (iChange != 0) {
        Reporting::Event::Send(Reporting::Event::Type(0xb2176dc4u), GetComponentID(), m_iParkCharges.get(), iOldCharges);
    }
}

// Linux XP2 RVA 0x2d81940
void Instance::SetParkCharges(int iSetValue) {
    m_iParkCharges.edit() = iSetValue;
}

// Linux XP2 RVA 0x2c2c540
const SightModifiers& Instance::GetSightModifiers() const {
    return m_kSightModifiers.get();
}

// Linux XP2 RVA 0x2c48010
bool Instance::CanSeeThroughFeatures() const {
    return m_bCanSeeThroughFeatures.get();
}

// Linux XP2 RVA 0x2c48020
bool Instance::CanSeeThroughTerrain() const {
    return m_bCanSeeThroughTerrain.get();
}

// Linux XP2 RVA 0x20dee90
bool Instance::IsCombat() const {
    return GetCombat(false) > 0 || GetRangedCombat() > 0 || GetBombardCombat() > 0;
}

// Linux XP2 RVA 0x20df400
int Instance::GetSightRange() const {
    return m_kSightModifiers.get().GetSightRange();
}

// Linux XP2 RVA 0x21a3c00
Formation::Instance* Instance::EditFormation() {
    return m_pkFormation;
}

// Linux XP2 RVA 0x2c28450
GameCore::EraTypes Instance::GetEra() const {
    const GameCore::Definition::Unit*const pUnitInfo = GetDefinition();
    if (!pUnitInfo) return static_cast<GameCore::EraTypes>(-1);
    GameCore::EraTypes eEra = static_cast<GameCore::EraTypes>(-1);
    int iChronology = INT_MIN;
    if (const auto* pTechInfo = pUnitInfo->GetPrereqTechReference()) {
        if (const auto* pEraInfo = pTechInfo->GetEraReference()) {
            if (pEraInfo->GetChronologyIndex() != INT_MIN) {
                iChronology = pEraInfo->GetChronologyIndex();
                eEra = static_cast<GameCore::EraTypes>(pEraInfo->GetCollectionIndex());
            }
        }
    }
    if (const auto* pCivicInfo = pUnitInfo->GetPrereqCivicReference()) {
        if (const auto* pEraInfo = pCivicInfo->GetEraReference()) {
            if (pEraInfo->GetChronologyIndex() > iChronology) {
                iChronology = pEraInfo->GetChronologyIndex();
                eEra = static_cast<GameCore::EraTypes>(pEraInfo->GetCollectionIndex());
            }
        }
    }
    if (eEra != static_cast<GameCore::EraTypes>(-1)) return eEra;
    const GameCore::Tag::Repository* tags = Context::Globals::GetTags();
    if (tags->HasTag(pUnitInfo->GetTypeHash(), "CLASS_ALL_ERAS")) {
        const auto& kPlayer = Context::Globals::GetPlayer(GetOwner());
        const auto ePlayerEra = kPlayer.GetEra();
        if (ePlayerEra != EraTypes::NO_ERA) return ePlayerEra;
    }
    const auto& eras = Definitions::GetEraDefinitions();
    int iChronologyIndex = INT_MAX;
    for (const auto* pEraInfo : eras) {
        if (pEraInfo && pEraInfo->GetChronologyIndex() < iChronologyIndex) {
            iChronologyIndex = pEraInfo->GetChronologyIndex();
            eEra = static_cast<GameCore::EraTypes>(pEraInfo->GetCollectionIndex());
        }
    }
    return eEra;
}

// Linux XP2 RVA 0x2c287a0
int Instance::GetEraStrengthModifier() const {
    const GameCore::EraTypes eEra = Context::Globals::GetPlayer(GetOwner()).GetEra();
    if (eEra == static_cast<GameCore::EraTypes>(-1)) return 0;
    const auto* pEraInfo = Definitions::GetEraDefinitions().At(static_cast<uint>(eEra));
    return pEraInfo->GetChronologyIndex() * m_iEraStrengthModifier.get();
}

// Linux XP2 RVA 0x2c285d0
int Instance::GetCombat(bool bIgnoreEmbarked) const {
    const auto& kPlayer = Context::Globals::GetPlayer(GetOwner());
    const GameCore::Definition::Unit* pkDefinition = GetDefinition();
    int iCombatStrength = pkDefinition ? pkDefinition->GetCombat() : 0;
    if (pkDefinition && pkDefinition->IsUseMaxMeleeTrainedStrength()) {
        const int iMaxMeleeStrength = kPlayer.GetStats().GetMaxMeleeStrengthTrained();
        if (iMaxMeleeStrength > iCombatStrength) iCombatStrength = iMaxMeleeStrength;
    }
    if (!bIgnoreEmbarked && IsEmbarked() && !GetCombatModifiers().CanFightWhileEmbarked() &&
        GetFormationClass() != static_cast<GameCore::FormationClassTypes>(2) &&
        GetFormationClass() != static_cast<GameCore::FormationClassTypes>(1) && !GetHero().IsHero()) {
        const GameCore::EraTypes ePlayerEra = kPlayer.GetEra();
        if (ePlayerEra != static_cast<GameCore::EraTypes>(-1)) {
            iCombatStrength = Definitions::GetEraDefinitions().At(static_cast<uint>(ePlayerEra))->GetEmbarkedUnitStrength();
        }
    }
    int iModifier = GetCombatModifiers().GetCombatStrengthModifier();
    if (iModifier < 0) iModifier = 0;
    iCombatStrength += iModifier;
    if (iCombatStrength > 0) {
        const GameCore::MilitaryFormationTypes eMilitaryFormation = GetMilitaryFormation();
        bool bCorps = false;
        int iFormationModifier = 0;
        if (eMilitaryFormation == static_cast<GameCore::MilitaryFormationTypes>(1)) {
            iFormationModifier = Context::Globals::GetParameters()->COMBAT_CORPS_STRENGTH_MODIFIER();
            bCorps = true;
        } else if (eMilitaryFormation == static_cast<GameCore::MilitaryFormationTypes>(2)) {
            iFormationModifier = Context::Globals::GetParameters()->COMBAT_ARMY_STRENGTH_MODIFIER();
        } else {
            return iCombatStrength;
        }
        const bool bLand = GetDomain() != static_cast<GameCore::DomainTypes>(0);
        iCombatStrength += iFormationModifier + kPlayer.GetUnits().GetModifiedArmyCorpsStrength(bLand, bCorps);
        if (iCombatStrength > 0) iCombatStrength += GetEraStrengthModifier();
    }
    return iCombatStrength;
}

// Linux XP2 RVA 0x2c287f0
int Instance::GetRangedCombat() const {
    const auto& kPlayer = Context::Globals::GetPlayer(GetOwner());
    const GameCore::Definition::Unit* pkDefinition = GetDefinition();
    int iRangedStrength = pkDefinition ? pkDefinition->GetRangedCombat() : 0;
    int iModifier = GetCombatModifiers().GetRangedStrengthModifier();
    if (iModifier < 0) iModifier = 0;
    iRangedStrength += iModifier;
    if (iRangedStrength > 0) {
        const GameCore::MilitaryFormationTypes eMilitaryFormation = GetMilitaryFormation();
        bool bCorps = false;
        int iFormationModifier = 0;
        if (eMilitaryFormation == static_cast<GameCore::MilitaryFormationTypes>(1)) {
            iFormationModifier = Context::Globals::GetParameters()->COMBAT_CORPS_STRENGTH_MODIFIER();
            bCorps = true;
        } else if (eMilitaryFormation == static_cast<GameCore::MilitaryFormationTypes>(2)) {
            iFormationModifier = Context::Globals::GetParameters()->COMBAT_ARMY_STRENGTH_MODIFIER();
        } else {
            return iRangedStrength;
        }
        const bool bLand = GetDomain() != static_cast<GameCore::DomainTypes>(0);
        iRangedStrength += iFormationModifier + kPlayer.GetUnits().GetModifiedArmyCorpsStrength(bLand, bCorps);
        if (iRangedStrength > 0) iRangedStrength += GetEraStrengthModifier();
    }
    return iRangedStrength;
}

// Linux XP2 RVA 0x2c288d0
int Instance::GetBombardCombat() const {
    const GameCore::Definition::Unit* pkDefinition = GetDefinition();
    int iBombardStrength = pkDefinition ? pkDefinition->GetBombard() : 0;
    int iModifier = GetCombatModifiers().GetBombardStrengthModifier();
    if (iModifier < 0) iModifier = 0;
    iBombardStrength += iModifier;
    if (iBombardStrength > 0) {
        const GameCore::MilitaryFormationTypes eMilitaryFormation = GetMilitaryFormation();
        if (eMilitaryFormation == static_cast<GameCore::MilitaryFormationTypes>(1)) {
            iBombardStrength += Context::Globals::GetParameters()->COMBAT_CORPS_STRENGTH_MODIFIER();
            if (iBombardStrength > 0) iBombardStrength += GetEraStrengthModifier();
        } else if (eMilitaryFormation == static_cast<GameCore::MilitaryFormationTypes>(2)) {
            iBombardStrength += Context::Globals::GetParameters()->COMBAT_ARMY_STRENGTH_MODIFIER();
            if (iBombardStrength > 0) iBombardStrength += GetEraStrengthModifier();
        }
    }
    return iBombardStrength;
}

// Linux XP2 RVA 0x2c28960
int Instance::GetAntiAirCombat() const {
    const GameCore::Definition::Unit* pkDefinition = GetDefinition();
    int iAntiAirStrength = pkDefinition ? pkDefinition->GetAntiAirCombat() : 0;
    int iFormationModifier = 0;
    if (iAntiAirStrength > 0) {
        const GameCore::MilitaryFormationTypes eMilitaryFormation = GetMilitaryFormation();
        if (eMilitaryFormation == static_cast<GameCore::MilitaryFormationTypes>(1)) {
            iFormationModifier = Context::Globals::GetParameters()->COMBAT_CORPS_ANTIAIR_STRENGTH_MODIFIER();
        } else if (eMilitaryFormation == static_cast<GameCore::MilitaryFormationTypes>(2)) {
            iFormationModifier = Context::Globals::GetParameters()->COMBAT_ARMY_ANTIAIR_STRENGTH_MODIFIER();
        }
    }
    iAntiAirStrength += iFormationModifier;
    int iModifier = GetCombatModifiers().GetAntiAirStrengthModifier();
    if (iModifier < 0) iModifier = 0;
    iAntiAirStrength += iModifier;
    if (iAntiAirStrength > 0) iAntiAirStrength += GetEraStrengthModifier();
    return iAntiAirStrength;
}

// Linux XP2 RVA 0x24227f0
void Instance::ChangeEraStrengthModifier(int iDelta) {
    m_iEraStrengthModifier = m_iEraStrengthModifier.get() + iDelta;
}

// Linux XP2 RVA 0x2423ac0
void Instance::ChangeAirSlotModifier(int iChange) {
    m_iAirSlotModifier = m_iAirSlotModifier.get() + iChange;
}

// Linux XP2 RVA 0x26b0d10
FAutoArchive& Instance::GetAutoArchive() {
    return m_syncArchive;
}

// Linux XP2 RVA 0x2c26a90
bool Instance::IsKindOf(uint uiType) const {
    return uiType == 0;
}

// Linux XP2 RVA 0x2c26aa0
bool Instance::IsFinalKindOf(uint uiType) const {
    return uiType == 0;
}

// Linux XP2 RVA 0x2c26a20
void Instance::SetModifierObject(GameEffects::ModifierObjectReference o) const {
    const_cast<Instance*>(this)->m_ModifierObject = std::move(o);
}

// Linux XP2 RVA 0x2c29b40
GameEffects::ModifierObjectReference Instance::GetModifierObject() const {
    return m_ModifierObject;
}

// Linux XP2 RVA 0x2c27420
bool Instance::IsBarbarian() const {
    return Context::Globals::GetPlayer(m_eOwner.get()).IsBarbarian();
}

// Linux XP2 RVA 0x2c283a0
int Instance::GetFormationID() const {
    const auto* formation = GetFormation();
    return formation ? static_cast<int>(formation->GetID()) : -1;
}

// Linux XP2 RVA 0x2c28a00
void Instance::ChangeAttackRange(int iDelta) {
    m_kAttackRangeModifiers.edit().ChangeAttackRange(iDelta);
}

// Linux XP2 RVA 0x2c29040
void Instance::ChangeUpgradeDiscount(int iDiscount) {
    m_iUpgradeDiscount = m_iUpgradeDiscount.get() + iDiscount;
    if (m_iUpgradeDiscount.get() < 0) m_iUpgradeDiscount = 0;
}

// Linux XP2 RVA 0x2c295b0
int Instance::GetAbilityCount(UnitAbilityTypes eAbility) const {
    const int index = static_cast<int>(Types::GetIndex(eAbility));
    if (index == -1 || index >= static_cast<int>(m_aiAbilitiesPossessed.get().size())) return 0;
    return m_aiAbilitiesPossessed.get()[index];
}

// Linux XP2 RVA 0x2c27390
void Instance::SetLevied(bool bLevied) {
    m_bIsLevied = bLevied;
    Context::Globals::GetGame()->GetSignals().OnUnitLevied.Dispatch(this);
}

// Linux XP2 RVA 0x2c28a70
void Instance::SetEmbarked(bool bValue) {
    const int iOldValue = m_bEmbarked.get();
    if (iOldValue == bValue) return;
    m_bEmbarked = bValue;
    Reporting::Event::Send(Reporting::Event::Type(0x84c1fdd6u), GetComponentID(), m_bEmbarked.get());
}

// Linux XP2 RVA 0x2c28c00
void Instance::ChangeActionCharges(int iDelta) {
    const int iOldCharges = m_iActionCharges.get();
    m_iActionCharges = Platform::Max<int>(0, iOldCharges + iDelta);
    if (iDelta != 0) {
        Reporting::Event::Send(Reporting::Event::Type(0xb2176dc4u), GetComponentID(), m_iActionCharges.get(), iOldCharges);
    }
}

// Linux XP2 RVA 0x2c28c90
void Instance::ChangeDisasterCharges(int iChange) {
    const int previous = m_iDisasterCharges.get();
    m_iDisasterCharges = Platform::Max<int>(0, previous + iChange);
    if (iChange) {
        Reporting::Event::Send(Reporting::Event::Type(0xb2176dc4u), GetComponentID(), m_iDisasterCharges.get(), previous);
    }
}

// Linux XP2 RVA 0x2c28e50
void Instance::ChangeSightRange(int iRangeDelta) {
    if (!iRangeDelta) return;
    const int range = m_kSightModifiers.get().GetSightRange() + iRangeDelta;
    if (range < 0) return;
    const bool valid = GetLocation().IsValid();
    m_kSightModifiers.edit().SetSightRange(range);
    if (valid) Sight::Manager::UpdateMap(this, GetLocation(), true);
}

// Linux XP2 RVA 0x2c28ed0
void Instance::SetSeeHiddenType(HiddenVisibilityTypes eHiddenVisibilityType) {
    if (GetSightModifiers().GetSeeHiddenType() == eHiddenVisibilityType) return;
    const bool valid = GetLocation().IsValid();
    m_kSightModifiers.edit().SetSeeHiddenType(eHiddenVisibilityType);
    if (valid) Sight::Manager::UpdateMap(this, GetLocation(), true);
}

// Linux XP2 RVA 0x2c28f40
void Instance::SetCanSeeThroughFeatures(bool bCanSee) {
    if (m_bCanSeeThroughFeatures != bCanSee) {
        const bool valid = GetLocation().IsValid();
        m_bCanSeeThroughFeatures = bCanSee;
        if (valid) Sight::Manager::UpdateMap(this, GetLocation(), true);
    }
}

// Linux XP2 RVA 0x2c28fb0
void Instance::SetCanSeeThroughTerrain(bool bCanSee) {
    if (m_bCanSeeThroughTerrain != bCanSee) {
        const bool valid = GetLocation().IsValid();
        m_bCanSeeThroughTerrain = bCanSee;
        if (valid) Sight::Manager::UpdateMap(this, GetLocation(), true);
    }
}

// Linux XP2 RVA 0x2c290d0
void Instance::ChangeBonusPointsPerKill(GreatPersonClassTypes eClass, int iChange) {
    const int index = static_cast<int>(eClass);
    if (index >= 0 && index < static_cast<int>(m_aiBonusPointsPerKill.get().size())) {
        m_aiBonusPointsPerKill.edit()[index] += iChange;
    }
}

// Linux XP2 RVA 0x2c29160
void Instance::ChangeBonusPointsPerKillStrength(GreatPersonClassTypes eClass, int iChange) {
    const int index = static_cast<int>(eClass);
    if (index >= 0 && index < static_cast<int>(m_aiBonusPointsPerKillStrength.get().size())) {
        m_aiBonusPointsPerKillStrength.edit()[index] += iChange;
    }
}

// Linux XP2 RVA 0x2c283c0
void Instance::PostAutoArchiveCreate() {
    m_syncArchive.SetID(GetComponentID().GetBits());
    const auto& formations = Context::Globals::GetPlayer(m_eOwner.get()).GetFormations();
    if (auto* formation = formations.Find(m_formationID.get())) SetFormation(formation);
    else m_formationID = INVALID_ID;
}

// Linux XP2 RVA 0x2c28d20
const char* Instance::GetName() const {
    const auto* definition = GetDefinition();
    if (!definition) return "Unknown Unit";
    if (IsGreatPerson()) {
        if (const auto* individual = GetGreatPerson().GetIndividualDefinition()) return individual->GetName();
    }
    const char* veteran = GetExperience().GetVeteranName().c_str();
    return *veteran ? veteran : definition->GetName();
}

// Linux XP2 RVA 0x2c291e0
bool Instance::CanHaveAbility(GameCore::UnitAbilityTypes eAbility) const {
    const GameCore::Definition::Unit*const pkDefinition = GetDefinition();
    if (!pkDefinition) return false;
    const int iAbility = static_cast<int>(Types::GetIndex(eAbility));
    if (iAbility == -1) return false;
    const auto*const pkAbility = Definitions::GetUnitAbilityDefinitions().At(iAbility);
    if (pkAbility) {
        const char* pUnitTypeName = pkDefinition->GetTypeName();
        const uint abilityType = pkAbility->GetTypeHash();
        const auto* const pkTags = Context::Globals::GetTags();
        if (pkTags->HasTag(abilityType, "CLASS_ALL_UNITS")) return true;
        if (pkTags->HasTag(abilityType, "CLASS_ALL_COMBAT_UNITS") &&
            (pkDefinition->GetCombat() > 0 || pkDefinition->GetRangedCombat() > 0 ||
             pkDefinition->GetBombard() > 0)) return true;

        auto unitTags = pkTags->GetTypeTags(pUnitTypeName);
        for (auto itr = unitTags.begin(); itr != unitTags.end(); ++itr) {
            if (pkTags->HasTag(abilityType, *itr)) return true;
        }
    }
    return false;
}

// Linux XP2 RVA 0x2c29320
Instance::UnitAbilitiesTypesVector Instance::GetAbilities() const {
    UnitAbilitiesTypesVector abilities;
    const int iSize = static_cast<int>(m_aiAbilitiesPossessed.get().size());
    for (int i = 0; i < iSize; ++i) {
        const auto eAbility = static_cast<GameCore::UnitAbilityTypes>(i);
        if (m_aiAbilitiesPossessed.get()[i] > 0) {
            abilities.push_back(eAbility);
        }
    }
    return abilities;
}

// Linux XP2 RVA 0x2c27260
void Instance::AddInitialAbilities() {
    const int iSize = static_cast<int>(m_aiAbilitiesPossessed.get().size());
    for (int i = 0; i < iSize; ++i) {
        const auto*const pkAbilityInfo = Definitions::GetUnitAbilityDefinitions().At(i);
        const GameCore::UnitAbilityTypes eAbility = static_cast<GameCore::UnitAbilityTypes>(pkAbilityInfo->GetCollectionIndex());
        const auto*const pkAbilityDefinition = Definitions::GetUnitAbilityDefinitions().At(static_cast<uint>(eAbility));
        if (!CanHaveAbility(eAbility) || pkAbilityDefinition->IsInactive()) continue;
        const bool before = HasAbility(eAbility);
        ++m_aiAbilitiesPossessed.edit()[static_cast<std::size_t>(eAbility)];
        const bool after = HasAbility(eAbility);
        if (before != after) {
            if (auto* pGame = Context::Globals::GetGame()) {
                pGame->GetSignals().OnUnitAbilityEarned.Dispatch(this, eAbility);
            }
        }
    }
}

// Linux XP2 RVA 0x2c29410
bool Instance::ChangeAbilityCount(UnitAbilityTypes eAbility, int iDelta) {
    const int size = static_cast<int>(m_aiAbilitiesPossessed.get().size());
    const auto ability = Types::GetIndex(eAbility);
    const int index = static_cast<int>(ability);
    if (index >= size) return false;
    if (!iDelta) return false;
    if (index == -1) return false;
    const int previous = m_aiAbilitiesPossessed.get()[index];
    const bool earned = iDelta > 0 && previous == 0;
    if (earned && !CanHaveAbility(ability)) return false;
    const int count = std::max(0, previous + iDelta);
    const bool revoked = previous > 0 && previous + iDelta <= 0;
    m_aiAbilitiesPossessed.edit()[index] = count;
    if (revoked) {
        if (auto* game = Context::Globals::GetGame()) {
            game->GetSignals().OnUnitAbilityRevoked.Dispatch(this, ability);
            Reporting::Event::Send(Reporting::Event::Type(0x7274f04bu), GetComponentID(), index);
        }
    } else if (earned) {
        if (auto* game = Context::Globals::GetGame()) {
            game->GetSignals().OnUnitAbilityEarned.Dispatch(this, ability);
            Reporting::Event::Send(Reporting::Event::Type(0xa96df790u), GetComponentID(), index);
        }
    }
    return true;
}

// Linux XP2 RVA 0x2c240f0
void Instance::AddBypassWallsPromotionClass(UnitPromotionClassTypes ePromotionClass) {
    const auto* definition = Definitions::GetUnitPromotionClassDefinitions().Find(static_cast<uint>(ePromotionClass));
    if (!definition) return;
    auto& classes = m_aiBypassWallsPromotionClass.edit();
    classes.Reserve(1);
    const auto entry = classes.Emplace(definition->GetTypeHash(), 1);
    if (!entry.bAdded) ++*entry.pOut;
}

// Linux XP2 RVA 0x2c29600
void Instance::RemoveBypassWallsPromotionClass(UnitPromotionClassTypes ePromotionClass) {
    const auto* definition = Definitions::GetUnitPromotionClassDefinitions().Find(static_cast<uint>(ePromotionClass));
    if (!definition) return;
    const auto hash = definition->GetTypeHash();
    auto& classes = m_aiBypassWallsPromotionClass.edit();
    if (classes.Empty()) return;
    unsigned char* count = nullptr;
    if (classes.Find(hash, &count)) {
        --*count;
        if (*count == 0) classes.Erase(hash);
    }
}

// Linux XP2 RVA 0x2c24160
void Instance::AddEnableWallAttackPromotionClass(UnitPromotionClassTypes ePromotionClass) {
    const auto* definition = Definitions::GetUnitPromotionClassDefinitions().Find(static_cast<uint>(ePromotionClass));
    if (!definition) return;
    auto& classes = m_aiEnableWallAttackPromotionClass.edit();
    classes.Reserve(1);
    const auto entry = classes.Emplace(definition->GetTypeHash(), 1);
    if (!entry.bAdded) ++*entry.pOut;
}

// Linux XP2 RVA 0x2c296f0
void Instance::RemoveEnableWallAttackPromotionClass(UnitPromotionClassTypes ePromotionClass) {
    const auto* definition = Definitions::GetUnitPromotionClassDefinitions().Find(static_cast<uint>(ePromotionClass));
    if (!definition) return;
    const auto hash = definition->GetTypeHash();
    auto& classes = m_aiEnableWallAttackPromotionClass.edit();
    if (classes.Empty()) return;
    unsigned char* count = nullptr;
    if (classes.Find(hash, &count)) {
        --*count;
        if (*count == 0) classes.Erase(hash);
    }
}

} // namespace GameCore::Unit

// Linux XP2 RVA 0x24304b0
bool GameCore::Unit::Instance::IsLevied() const { return m_bIsLevied.get(); }

// Linux XP2 RVA 0x21a36e0
GameCore::MilitaryFormationTypes GameCore::Unit::Instance::GetMilitaryFormation() const { return m_eMilitaryFormation.get(); }

// Linux XP2 RVA 0x2c2c2c0
int GameCore::Unit::Instance::GetOperationTimer() const { return m_iOperationTimer.get(); }

// Linux XP2 RVA 0x2b5cb10
bool GameCore::Unit::Instance::NeedsAttention() const { return m_bNeedsAttention.get(); }

// Linux XP2 RVA 0x2c27600
int GameCore::Unit::Instance::GetMaxDamage() const {
    const Data::TypedVariant* pkValue = GetDynamicProperties().FindVariant(0x7d3fc711u);
    if (pkValue) return *pkValue;
    return GameCore::Context::Globals::GetParameters()->COMBAT_MAX_HIT_POINTS();
}

// Linux XP2 RVA 0x20a9180
int GameCore::Unit::Instance::GetDamage() const { return m_iDamage.get(); }

// Linux XP2 RVA 0x2c43a70
bool GameCore::Unit::Instance::GetNeedsMovementCompletion() const { return m_bNeedsMovementCompletion.get(); }

// Linux XP2 RVA 0x28e04f0
bool GameCore::Unit::Instance::IsCargo() const { return false; }

// Linux XP2 RVA 0x28e09a0
bool GameCore::Unit::Instance::IsSuicide() const { return false; }

// Linux XP2 RVA 0x26b0d90
int GameCore::Unit::Instance::GetAttacksRemaining() const { return m_iAttacksRemaining.get(); }

// Linux XP2 RVA 0x293e9e0
bool GameCore::Unit::Instance::GetIgnoreTerrainCost() const { return m_bIgnoreTerrainCost.get(); }

// Linux XP2 RVA 0x2702c60
const GameCore::Unit::MovementModifiers & GameCore::Unit::Instance::GetMovementModifiers() const { return m_kMovementModifiers.get(); }

// Linux XP2 RVA 0x26b0c70
const GameCore::Unit::HealthModifiers & GameCore::Unit::Instance::GetHealthModifiers() const { return m_kHealthModifiers.get(); }

// Linux XP2 RVA 0x2bf5630
const GameCore::Unit::HealthReligionModifiers & GameCore::Unit::Instance::GetHealthReligionModifiers() const { return m_kHealthReligionModifiers.get(); }

// Linux XP2 RVA 0x20deef0
int GameCore::Unit::Instance::GetBuildCharges() const { return m_iBuildCharges.get(); }

// Linux XP2 RVA 0x1fe4e00
int GameCore::Unit::Instance::GetParkCharges() const { return m_iParkCharges.get(); }

// Linux XP2 RVA 0x2bf5590
bool GameCore::Unit::Instance::IsEligibleToHeal() const { return m_bEligibleToHeal.get(); }

// Linux XP2 RVA 0x20f33b0
int GameCore::Unit::Instance::GetFortifyTurns() const { return m_iFortifyTurns.get(); }

// Linux XP2 RVA 0x20df190
bool GameCore::Unit::Instance::IgnoresZOC() const { return m_bIgnoreZOC.get(); }

// Linux XP2 RVA 0x2bab290
bool GameCore::Unit::Instance::GetIgnoreResourceMaintenance() { return m_bIgnoreResourceMaintenance.get(); }

// Linux XP2 RVA 0x2c49680
int GameCore::Unit::Instance::GetUpgradeDiscount() const { return m_iUpgradeDiscount.get(); }

// Linux XP2 RVA 0x2c299b0
bool GameCore::Unit::Instance::RestoreVisibility() {
    if (IsDead() || IsDelayedDeath() || !GetLocation().IsValid()) return false;
    const int iRevealedState = static_cast<int>(GameCore::Context::Globals::GetLocalPlayerVisibility().GetRevealedState(this));
    if (iRevealedState) {
        GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type(0xc1300ee7u), GetComponentID(), iRevealedState);
    }
    if (m_iDamage.get() != 0) {
        GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type(0xf8a5ab14u), GetComponentID(), m_iDamage.get(), 0, GetMaxDamage());
    }
    const int iBuildCharges = GetBuildCharges();
    const int iSpreadCharges = GetReligion().GetSpreadCharges();
    const int iCharges = iBuildCharges > iSpreadCharges ? iBuildCharges : iSpreadCharges;
    if (iCharges) {
        GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type(0xb2176dc4u), GetComponentID(), iCharges, 0);
    }
    const int iActivity = static_cast<int>(GetActivityType());
    if (iActivity != 0x6b25012e) {
        GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type(0xe23b112du), GetComponentID(), iActivity);
    }
    return true;
}
