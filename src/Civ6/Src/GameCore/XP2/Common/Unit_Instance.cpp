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
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/BuildCharges.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.parts/Type.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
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
#include <algorithm>
#include <utility>
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantMap.hpp"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "Reconstruction/inc/AutoVariable/Functions.hpp"
#include "Reconstruction/inc/FAutoVariableBase.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitPlanning_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitProduction.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonIndividual.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_HeroClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit_MODE.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitOperation.h"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_HeroesManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Resource_Builder.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Bonuses.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Processor.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Placement.h"
#include "Reconstruction/inc/GameCore/Rules/Movement/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Movement.h"
#include "Civ6/Src/GameCore/Shared/Base/Rules_Units_Shared.h"
#include "Civ6/Src/GameCore/Shared/Base/Rules_Player_Shared.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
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
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Upgrade_Manager.h"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.h"
#include "CivTech/Libs/Platform/Windows/Platform_Math.parts/Math.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_CombatProposals.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_RequirementSystem.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Validation.h"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiScoutUse.h"
#include "au/GameCore/Unit/Instance.cpp.h"

namespace GameCore::Unit {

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
    for (const auto* kDef : Definitions::GetUnitOperation_XP2Definitions()) {
        const int eOperation = static_cast<int>(Definitions::GetUnitOperationDefinitions().FindIndex(kDef->GetOperationTypeHash()));
        if (eOperation < 0 || !m_kOperationsDisabled.get().IsValidIndex(eOperation)) continue;
        m_kOperationsDisabled.edit()[eOperation] = kDef->IsIsDisabled();
    }
}

// Linux XP2 RVA 0x2c26ab0
bool Instance::Initialize(const GameCore::Unit::InitializationParameters& kParams, bool bScratch) {
    m_aiController = ~0u;
    m_eMilitaryFormation = MilitaryFormationTypes::NO_MILITARY_FORMATION;
    Initialize(static_cast<UnitTypes>(kParams.m_eUnitTypeHash));
    const auto* unitReference = GetDefinition();
    if (unitReference) {
        m_eAIType = AI::UnitProduction::DefaultUnitAi(m_eTypeIndex.get());
        if (unitReference->GetCombat() > 0)
            m_eMilitaryFormation = MilitaryFormationTypes::STANDARD_MILITARY_FORMATION;
    }
    m_iDamage = 0;
    m_xMovesRemaining = FixedPoint(0);
    m_iAttacksRemaining = 0;
    m_iOperationTimer = 0;
    m_iFortifyTurns = 0;
    m_iUpgradeDiscount = 0;
    m_bAttackAfterMoving = false;
    m_iMoveAfterAttacking = 0;
    m_bNeedsMovementCompletion = false;
    m_bEligibleToHeal = false;
    m_bHasHiddenVisibility = false;
    m_bHiddenVisibilityForfeited = false;
    m_bNeedsAttention = false;
    m_bIgnoreResourceMaintenance = false;
    m_bIgnoreTerrainCost = false;
    m_bIgnoreZOC = false;
    m_bExertZOC = false;
    m_bCanSeeThroughFeatures = false;
    m_bCanSeeThroughTerrain = false;
    m_aiPlanner = nullptr;
    m_iBarbarianTribeIndex = -1;
    m_eBarbarianPlayerTarget = PlayerTypes::NO_PLAYER;
    m_iAirSlotModifier = 0;
    m_bDominantConquer = false;
    m_bIsLevied = kParams.m_StartsLevied;
    m_iEraStrengthModifier = 0;
    m_kHealthModifiers.edit().Reset();
    m_kHealthReligionModifiers.edit().Reset();
    m_kCombatModifers.edit().Reset();
    m_kMovementModifiers.edit().Reset();
    m_kSightModifiers.edit().Reset();
    m_kAttackRangeModifiers.edit().Reset();
    m_iAttacksRemaining = GetMaxNumAttacks();
    SetCanAttackAfterMoving(true);
    Reset();
    if (!unitReference) {
        m_kSightModifiers.edit().SetSightRange(3);
        m_xMovesRemaining = FixedPoint(2);
        return true;
    }
    m_kSightModifiers.edit().SetSightRange(unitReference->GetBaseSightRange());
    m_kAttackRangeModifiers.edit().m_iAttackRange = unitReference->GetRange();
    m_xMovesRemaining = FixedPoint(GetMaxMoves());
    m_iBuildCharges = unitReference->GetBuildCharges();
    m_iParkCharges = unitReference->GetParkCharges();
    m_iDisasterCharges.edit() = unitReference->GetDisasterCharges();
    m_kReligion.edit().Initialize(this);
    m_kRockBand.edit().Initialize(this);
    m_kHero.edit().Initialize(this);
    if (unitReference->IsExtractsArtifacts()) m_kArchaeology.edit().Initialize(this);
    if (unitReference->IsSpy()) m_kEspionage.edit().Initialize(this);
    m_bExertZOC = unitReference->IsZoneOfControl();
    const auto* mode = Definitions::GetUnit_MODEDefinitions().Find(unitReference->GetTypeHash());
    if (mode) m_iActionCharges = mode->GetActionCharges();
    SetInvalidTerrain(static_cast<TerrainTypes>(16));
    AddInitialAbilities();
    Context::Globals::EditPlayer(m_eOwner.get()).EditUnits().AssignBasePromotions(this);
    if (unitReference->GetInitialLevel() > 1 && !bScratch) {
        const int iNeededExperience = GetExperience().GetExperienceForNextLevel();
        EditExperience().ChangeExperience(iNeededExperience);
    }
    for (const auto* hero : Definitions::GetHeroClassDefinitions()) {
        if (hero->GetUnitTypeHash() == unitReference->GetTypeHash()) {
            const auto heroClass = static_cast<HeroClassTypes>(hero->GetCollectionIndex());
            EditHero().Set(heroClass);
            break;
        }
    }
    const int iInitLifespan = ::GameCore::Rules::Units::Shared::Instance::GetUnitBaseLifespan(m_eTypeIndex.get());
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
        if (eMilitaryFormation == static_cast<GameCore::MilitaryFormationTypes>(1)) {
            Reporting::Event::Send(0x577efb25u, GetComponentID());
            game->GetSignals().OnUnitCorpsFormed.Dispatch(this);
        } else if (eMilitaryFormation == static_cast<GameCore::MilitaryFormationTypes>(2)) {
            Reporting::Event::Send(0x1c3f4eb5u, GetComponentID());
            game->GetSignals().OnUnitArmyFormed.Dispatch(this);
        }
    }
}

// Linux XP2 RVA 0x2c273d0
bool Instance::CanBeLevied(GameCore::PlayerTypes subjectPlayer) const {
    if (GetOriginalOwner() == subjectPlayer && !IsDelayedDeath()) {
        if (IsCombat()) return true;
        if (GetFormationClass() == FormationClassTypes::FORMATION_CLASS_SUPPORT) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2c27520
void Instance::SetDamage(int iNewValue) {
    const int iOldValue = m_iDamage.get();
    const int iMaxDamage = Context::Globals::GetParameters()->COMBAT_MAX_HIT_POINTS();
    m_iDamage = GameCore::Utilities::Range(iNewValue, 0, iMaxDamage);
    if (iOldValue != m_iDamage.get()) {
        Reporting::Event::Send(0xf8a5ab14u, GetComponentID(), m_iDamage.get(), iOldValue, GetMaxDamage());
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
            Reporting::Event::Send(0xd70ba51fu, GetComponentID());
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

// Linux XP2 RVA 0x2c27970
bool Instance::HasAttacked() const {
    return m_iAttacksRemaining.get() < GetMaxNumAttacks();
}

// Linux XP2 RVA 0x2c27d40
void Instance::FinishMoves() {
    if (m_xMovesRemaining.get() != FixedPoint(0)) {
        if (auto* formation = EditFormation()) {
            m_xMovesRemaining = FixedPoint(0);
            m_bNeedsAttention = false;
            Reporting::Event::Send(0xc50d66d6u, GetComponentID(), m_xMovesRemaining.get());
            Reporting::Event::Send(0xe992f3cdu, GetComponentID());
            formation->SyncMovesRemaining();
        }
    }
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
    if (iNewAttacksRemaining != iOldValue) {
        m_iAttacksRemaining = iNewAttacksRemaining;
        Reporting::Event::Send(0x35597c21u, GetComponentID(), m_iAttacksRemaining.get());
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2c27eb0
void Instance::SetAttacksRemaining(int iNewAttacksRemaining) {
    if (iNewAttacksRemaining == m_iAttacksRemaining.get()) return;
    m_iAttacksRemaining = iNewAttacksRemaining;
    Reporting::Event::Send(0x35597c21u, GetComponentID(), m_iAttacksRemaining.get());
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
    const GameCore::FixedPoint xMaxMoves(GetMaxMoves());
    return GetMovesRemaining() < xMaxMoves;
}

// Linux XP2 RVA 0x2c281e0
int Instance::GetFormationUnitCount() const {
    const auto* pkFormation = GetFormation();
    if (pkFormation) return pkFormation->GetUnitCount();
    return -1;
}

// Linux XP2 RVA 0x2c28320
bool Instance::IsReadyToAutomate() const {
    return CanMove() && !HasPendingOperations();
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

// Linux XP2 RVA 0x2c280f0
bool Instance::CanCyclePast() const {
    if (!GetLocation().IsValid() || IsDelayedDeath() || !GetFormation()) return true;
    if (NeedsAttention() || HasAdjacentMove()) return false;
    if (GameCore::Unit::Commands::Manager::Edit().HoldCycling(this)) return false;
    return !GameCore::Unit::Operations::Manager::Edit().HoldCycling(this);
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

// Linux XP2 RVA 0x2c291b0
int Instance::GetAirSlots() const {
    const GameCore::Definition::Unit* pUnitDef = GetDefinition();
    if (pUnitDef) return pUnitDef->GetAirSlots() + m_iAirSlotModifier.get();
    return 0;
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
    if (pDefinition) return m_aiBypassWallsPromotionClass.get().Find(pDefinition->GetTypeHash());
    return false;
}

// Linux XP2 RVA 0x2c296d0
bool Instance::HasAnyBypassWallsPromotionClass() const {
    return !m_aiBypassWallsPromotionClass.get().Empty();
}

// Linux XP2 RVA 0x2c29770
bool Instance::HasEnableWallAttackPromotionClass(GameCore::UnitPromotionClassTypes ePromotionClass) const {
    const auto* pDefinition = Definitions::GetUnitPromotionClassDefinitions().Find(static_cast<uint>(ePromotionClass));
    if (pDefinition) return m_aiEnableWallAttackPromotionClass.get().Find(pDefinition->GetTypeHash());
    return false;
}

// Linux XP2 RVA 0x2c297c0
bool Instance::HasAnyEnableWallAttackPromotionClass() const {
    return !m_aiEnableWallAttackPromotionClass.get().Empty();
}

// Linux XP2 RVA 0x2c297e0
bool Instance::IsOperationDisabled(GameCore::UnitOperationTypes eOperation) const {
    const int index = Definitions::GetUnitOperationDefinitions().FindIndex(static_cast<uint>(eOperation));
    if (m_kOperationsDisabled.get().IsValidIndex(index)) return m_kOperationsDisabled.get()[index];
    return false;
}

// Linux XP2 RVA 0x2c29830
void Instance::SetOperationDisabled(GameCore::UnitOperationTypes eOperation, bool newValue) {
    const int index = Definitions::GetUnitOperationDefinitions().FindIndex(static_cast<uint>(eOperation));
    if (!m_kOperationsDisabled.get().IsValidIndex(index)) return;
    m_kOperationsDisabled.edit()[index] = newValue;
}

// Linux XP2 RVA 0x2c28ae0
void Instance::ChangeBuildCharges(int iChange) {
    const int iOldCharges = m_iBuildCharges.get();
    m_iBuildCharges = Platform::Max<int>(0, iOldCharges + iChange);
    if (iChange != 0) {
        Reporting::Event::Send(0xb2176dc4u, GetComponentID(), m_iBuildCharges.get(), iOldCharges);
    }
}

// Linux XP2 RVA 0x2c28b70
void Instance::ChangeParkCharges(int iChange) {
    const int iOldCharges = m_iParkCharges.get();
    m_iParkCharges = Platform::Max<int>(0, iOldCharges + iChange);
    if (iChange != 0) {
        Reporting::Event::Send(0xb2176dc4u, GetComponentID(), m_iParkCharges.get(), iOldCharges);
    }
}

// Linux XP2 RVA 0x2c28450
GameCore::EraTypes Instance::GetEra() const {
    GameCore::EraTypes eEra = EraTypes::NO_ERA;
    const GameCore::Definition::Unit* const pUnitInfo = GetDefinition();
    if (pUnitInfo) {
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
        if (eEra == EraTypes::NO_ERA) {
            const GameCore::Tag::Repository* tags = Context::Globals::GetTags();
            if (tags->HasTag(pUnitInfo->GetTypeHash(), "CLASS_ALL_ERAS")) {
                const auto& kPlayer = Context::Globals::GetPlayer(GetOwner());
                const auto ePlayerEra = kPlayer.GetEra();
                eEra = ePlayerEra;
            }
            if (eEra == EraTypes::NO_ERA) {
                iChronology = INT_MAX;
                for (auto* const pEraInfo : Definitions::GetEraDefinitions()) {
                    if (pEraInfo && pEraInfo->GetChronologyIndex() < iChronology) {
                        iChronology = pEraInfo->GetChronologyIndex();
                        eEra = static_cast<GameCore::EraTypes>(pEraInfo->GetCollectionIndex());
                    }
                }
            }
        }
    }
    return eEra;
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

// Linux XP2 RVA 0x2c28c90
void Instance::ChangeDisasterCharges(int iChange) {
    const int previous = m_iDisasterCharges.get();
    m_iDisasterCharges = Platform::Max<int>(0, previous + iChange);
    if (iChange) {
        Reporting::Event::Send(0xb2176dc4u, GetComponentID(), m_iDisasterCharges.get(), previous);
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
    if (definition) {
        if (IsGreatPerson()) {
            if (const auto* individual = GetGreatPerson().GetIndividualDefinition()) return individual->GetName();
        }
        const char* veteran = GetExperience().GetVeteranName().c_str();
        return *veteran ? veteran : definition->GetName();
    }
    return "Unknown Unit";
}

// Linux XP2 RVA 0x2c291e0
bool Instance::CanHaveAbility(GameCore::UnitAbilityTypes eAbility) const {
    const GameCore::Definition::Unit*const pkDefinition = GetDefinition();
    if (pkDefinition) {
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
    const int iSize = static_cast<int>(m_aiAbilitiesPossessed.get().size());
    const auto ability = Types::GetIndex(eAbility);
    const int iIndex = static_cast<int>(ability);
    if (iIndex == -1 || iDelta == 0 || iIndex >= iSize) return false;
    int iCount = m_aiAbilitiesPossessed.get()[iIndex];
    bool bGainingAbility = false;
    bool bLosingAbility = false;
    if (iDelta != 0 && iCount == 0) {
        bGainingAbility = true;
        if (!CanHaveAbility(ability)) return false;
    } else {
        bLosingAbility = iCount > 0 && iCount + iDelta <= 0;
    }
    iCount += iDelta;
    if (iCount < 0) iCount = 0;
    m_aiAbilitiesPossessed.edit()[iIndex] = iCount;
    if (bLosingAbility) {
        if (auto* pGame = Context::Globals::GetGame()) {
            auto& abilityRevokedEvent = pGame->GetSignals().OnUnitAbilityRevoked;
            abilityRevokedEvent.Dispatch(this, ability);
            Reporting::Event::Send(0x7274f04bu, GetComponentID(), iIndex);
        }
    } else if (bGainingAbility) {
        if (auto* pGame = Context::Globals::GetGame()) {
            auto& abilityEarnedEvent = pGame->GetSignals().OnUnitAbilityEarned;
            abilityEarnedEvent.Dispatch(this, ability);
            Reporting::Event::Send(0xa96df790u, GetComponentID(), iIndex);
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

// Linux XP2 RVA 0x2c27600
int GameCore::Unit::Instance::GetMaxDamage() const {
    const Data::TypedVariant* pkValue = GetDynamicProperties().FindVariant(0x7d3fc711u);
    if (!pkValue) return GameCore::Context::Globals::GetParameters()->COMBAT_MAX_HIT_POINTS();
    return *pkValue;
}

// Linux XP2 RVA 0x2c299b0
bool GameCore::Unit::Instance::RestoreVisibility() {
    if (IsDead() || IsDelayedDeath() || !GetLocation().IsValid()) return true;
    const int iRevealedState = static_cast<int>(GameCore::Context::Globals::GetLocalPlayerVisibility().GetRevealedState(this));
    if (iRevealedState) {
        GameCore::Reporting::Event::Send(0xc1300ee7u, GetComponentID(), iRevealedState);
    }
    if (m_iDamage.get() != 0) {
        GameCore::Reporting::Event::Send(0xf8a5ab14u, GetComponentID(), m_iDamage.get(), 0, GetMaxDamage());
    }
    const int iCharges = GetBuildCharges() > GetReligion().GetSpreadCharges()
                             ? GetBuildCharges()
                             : GetReligion().GetSpreadCharges();
    if (iCharges) {
        GameCore::Reporting::Event::Send(0xb2176dc4u, GetComponentID(), iCharges, 0);
    }
    if (GetActivityType() != UnitActivityTypes::ACTIVITY_AWAKE) {
        GameCore::Reporting::Event::Send(0xe23b112du, GetComponentID(), static_cast<int>(GetActivityType()));
    }
    return true;
}

// Linux XP2 RVA 0x2c29880
bool GameCore::Unit::Instance::RestoreVisualState() {
    if (!IsDead() && !IsDelayedDeath() && GetLocation().IsValid()) {
        Context::Globals::GetLocalPlayerVisibility().GetRevealedState(this);
        Reporting::Event::Send(0xb8515a41u,
                               Reporting::Value(0xf0548bb7u, GetComponentID()),
                               Reporting::Value(0x8c468e3cu, GetLocation()),
                               Reporting::Value(0xd6fcf3e4u, GetLocationLayer()));
        RestoreVisibility();
    }
    return true;
}

#include "Reconstruction/inc/AutoVariableBodies.hpp"

namespace GameCore::Unit {

void Instance::SetCanMoveAfterAttacking(int delta) {
    m_iMoveAfterAttacking += delta;
    if (m_iMoveAfterAttacking.get() < 0) m_iMoveAfterAttacking = 0;
}

} // namespace GameCore::Unit

namespace GameCore::Unit {

int Instance::GetBonusPointsPerKillStrength(GameCore::GreatPersonClassTypes eClass) const {
    const int index = static_cast<int>(eClass);
    const auto& points = m_aiBonusPointsPerKillStrength.get();
    int pointsPerKillStrength = 0;
    if (index >= 0 && index < static_cast<int>(points.size())) {
        pointsPerKillStrength = points[static_cast<std::size_t>(index)];
    }
    return pointsPerKillStrength;
}

} // namespace GameCore::Unit

namespace GameCore::Unit {

void Instance::ChangeBonusPointsPerKillStrength(GreatPersonClassTypes eClass, int iChange) {
    const int index = static_cast<int>(eClass);
    if (index >= 0 && index < static_cast<int>(m_aiBonusPointsPerKillStrength.get().size())) {
        m_aiBonusPointsPerKillStrength.edit()[index] += iChange;
    }
}

} // namespace GameCore::Unit
