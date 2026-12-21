#include "FAutoVariableAccess.inl"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Unit/Sight/Manager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Types/Functions.hpp"
#include "GameCore/Player/Formations.hpp"
#include "GameCore/Definitions/GetUnitPromotionClassDefinitions.hpp"
#include "GameCore/Definition/UnitPromotionClass.hpp"
#include <algorithm>
#include <utility>
#include "Data/TypedVariantMap.hpp"
#include "Data/VariantMap.hpp"
#include "FAutoArchive.hpp"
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
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/UnitOperation.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Game/HeroesManager.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Resource/Builder.hpp"
#include "GameCore/Player/Bonuses.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Governors.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Rules/Placement/Instance.hpp"
#include "GameCore/Rules/Players/Shared/Instance.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/Unit/HealthModifiers.hpp"
#include "GameCore/Unit/InitializationParameters.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Unit/Operations/Fortify.hpp"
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

namespace GameCore::Unit {

namespace {
constexpr unsigned int kInvalidUnitFormationID = ~0u;
}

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

// Linux XP2 RVA 0x213d020
Experience& Instance::EditExperience() {
    return m_kExperience.edit();
}

// Linux XP2 RVA 0x21ac9e0
const Trade& Instance::GetTrade() const {
    return m_kTrade.get();
}

// Linux XP2 RVA 0x21b9e20
void Instance::SetAiPlanner(AI::Planning::Instance* planner) {
    m_aiPlanner = planner;
}

// Linux XP2 RVA 0x241fee0
Religion& Instance::EditReligion() {
    return m_kReligion.edit();
}

// Linux XP2 RVA 0x2420460
void Instance::SetDominantOnConquer(bool bChange) {
    m_bDominantConquer.edit() = bChange;
}

// Linux XP2 RVA 0x2421030
Espionage& Instance::EditEspionage() {
    return m_kEspionage.edit();
}

// Linux XP2 RVA 0x24224d0
CombatModifiers& Instance::EditCombatModifiers() {
    return m_kCombatModifers.edit();
}

// Linux XP2 RVA 0x2422630
MovementModifiers& Instance::EditMovementModifiers() {
    return m_kMovementModifiers.edit();
}

// Linux XP2 RVA 0x2422860
void Instance::SetExertsZOC(bool bExertZOC) {
    m_bExertZOC = bExertZOC;
}

// Linux XP2 RVA 0x24228b0
Archaeology& Instance::EditArchaeology() {
    return m_kArchaeology.edit();
}

// Linux XP2 RVA 0x24229e0
GreatPerson& Instance::EditGreatPerson() {
    return m_kGreatPerson.edit();
}

// Linux XP2 RVA 0x2422c90
void Instance::SetCanAttackAfterMoving(bool bCanAttack) {
    m_bAttackAfterMoving.edit() = bCanAttack;
}

// Linux XP2 RVA 0x2423000
::Data::TypedVariantMap& Instance::EditDynamicProperties() {
    return m_kProperties.edit();
}

// Linux XP2 RVA 0x2423180
Trade& Instance::EditTrade() {
    return m_kTrade.edit();
}

// Linux XP2 RVA 0x2423e60
HealthModifiers& Instance::EditHealthModifiers() {
    return m_kHealthModifiers.edit();
}

// Linux XP2 RVA 0x242cb80
RockBand& Instance::EditRockBand() {
    return m_kRockBand.edit();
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
    if (m_bEmbarked.get() == bValue) return;
    m_bEmbarked = bValue;
    Reporting::Event::Send(Reporting::Event::Type(0x84c1fdd6u), GetComponentID(), m_bEmbarked.get());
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
    else m_formationID = kInvalidUnitFormationID;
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
