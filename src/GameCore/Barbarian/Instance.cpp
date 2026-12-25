#include "AutoVariable/ToString.inl"
#include "GameCore/Definition/BarbarianTribeName.hpp"
#include "GameCore/Barbarian/Instance.hpp"
#include "GameCore/Game/Signals.inl"
#include "RecycledIDContainer.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Barbarian/Manager.inl"
#include "GameCore/Player/Instance.inl"
#include "GameCore/Unit/FormationAccess.inl"
#include "GameCore/Definition/Unit.inl"
#include "Types/Vector.inl"
#include "GameCore/Definition/Civic.hpp"
#include "GameCore/Definition/Technology.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Tag/Repository.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Rules/Economic/Instance.hpp"
#include "GameCore/Rules/Economic/Functions.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/AI/BehaviorTree/BehaviorTree.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Definition/BarbarianTribe_ExtraUnit.hpp"
#include "GameCore/AI/BehaviorTree/Manager.hpp"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/Control/UnitEvaluator.hpp"
#include "GameCore/AI/Governors.hpp"
#include "GameCore/AI/Military.hpp"
#include "GameCore/AI/RegionEvaluator.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/BarbarianTribe.inl"
#include "GameCore/Definition/BarbarianTribe_MapCondition.hpp"
#include "GameCore/Definition/BarbarianTribe_MapConditionSet.hpp"
#include "GameCore/Definition/Difficulty.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/ImprovementInitializationParameters.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Message/ISignal.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Rules/Cities/Instance.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Utilities/WeightedVector.hpp"
#include "GameCore/Barbarian/Instance.inl"
#include "AutoVariableString.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/BarbarianAttackForce.hpp"
#include "GameCore/Definition/BarbarianTribeName.inl"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/ComponentID.inl"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Unit/IInstance.inl"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Utilities/WeightedVector.inl"
#include "GameCore/AI/Control/Manager.hpp"
#include "GameCore/AI/Operation/Operation.hpp"
#include "GameCore/Interfaces/ILogFile1.hpp"
#include "GameCore/Interfaces/ILoggingManager1.hpp"
#include "GameCore/Map/UnitContainer.hpp"
#include "GameCore/Map/Functions.hpp"
#include "GameCore/Reporting/Notification/Functions.hpp"
#include "GameCore/Reporting/Notification/Type.inl"
#include "GameCore/Unit/Placement.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameCore/Definition/Utility.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/Message/Functions.inl"
#include "GameCore/Utilities/Functions.hpp"
#include "Localization/Functions.hpp"
#include "String/Functions.hpp"
#include <climits>
#include <cmath>

template Types::ptr64<GameCore::Utilities::WeightedVector<GameCore::PlayerTypes, 1>::WeightedElement>::
    operator GameCore::Utilities::WeightedVector<GameCore::PlayerTypes, 1>::WeightedElement*() const;
template GameCore::Utilities::WeightedVector<GameCore::PlayerTypes, 1>::const_iterator
GameCore::Utilities::WeightedVector<GameCore::PlayerTypes, 1>::ItemVectorType::end() const;

namespace GameCore::Utilities {
extern template WeightedVector<PlayerTypes, 1>::const_iterator WeightedVector<PlayerTypes, 1>::begin() const;
} // namespace GameCore::Utilities

// Linux XP2 RVA 0x2825220
void GameCore::Barbarian::Instance::InitializeSignals() {
}

namespace GameCore { extern YieldTypes YIELD_FOOD; }

namespace GameCore::Barbarian {

// Linux XP2 RVA 0x28255d0
Instance::Instance() = default;

} // namespace GameCore::Barbarian

// Linux XP2 RVA 0x263e070
int GameCore::Barbarian::Instance::GetLocalFoodYield() const { return m_iLocalFoodYield; }

// Linux XP2 RVA 0x26a4d50
::Data::TypedVariantMap & GameCore::Barbarian::Instance::EditDynamicProperties() { return m_kProperties; }

// Linux XP2 RVA 0x263e010
const ::Data::TypedVariantMap & GameCore::Barbarian::Instance::GetDynamicProperties() const { return m_kProperties; }

// Linux XP2 RVA 0x2832c90
void GameCore::Barbarian::Instance::SetAlive(bool value) { this->m_living = value; }

// Linux XP2 RVA 0x28326f0
GameCore::PlayerTypes GameCore::Barbarian::Instance::GetRampageTarget() const { return m_rampageTarget; }

namespace GameCore::Barbarian {

// Linux XP2 RVA 0x20a8e70
PlotCoord Instance::GetCampLocation() const {
    return m_campLocation;
}

// Linux XP2 RVA 0x2708fc0
const Utilities::WeightedVector<PlayerTypes, 1> Instance::GetInciteTargets() const {
    return m_aInciteTargets;
}

// Linux XP2 RVA 0x28326e0
int Instance::GetRaidScore() const {
    return int(unsigned(m_raidingScore) + unsigned(m_turnsInEnemyTerritory));
}

// Linux XP2 RVA 0x28282c0
const Instance::ClanPlayerStats & Instance::GetStats(PlayerTypes ePlayer) const {
    return m_aClanPlayerStats[uint(ePlayer)];
}

// Linux XP2 RVA 0x28282d0
Instance::ClanPlayerStats & Instance::EditStats(PlayerTypes ePlayer) {
    return m_aClanPlayerStats[uint(ePlayer)];
}

// Linux XP2 RVA 0x28267b0
bool Instance::IsConversionEnabled() const {
    return m_iConversionPoints >= 0;
}

// Linux XP2 RVA 0x2829930
void Instance::ResetRaidScore() {
    m_raidingScore = 0;
}

// Linux XP2 RVA 0x28281c0
void Instance::SetRampageTarget(PlayerTypes ePlayer) {
    if (m_rampageTarget != ePlayer) m_rampageTarget = ePlayer;
}

// Linux XP2 RVA 0x2827580
void Instance::SetRequiredSpawn(const ::Types::Vector<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII>, ::Types::LinearAlloc::Default<1, 0> > & neededUnitTags) {
    m_neededUnitTags = neededUnitTags;
}

// Linux XP2 RVA 0x2825e70
void Instance::Reset() {
    auto& trees = m_player->GetBehaviorTreeManager();
    trees.RemoveTree(m_scoutingBehaviorTree);
    m_scoutingBehaviorTree = IDType(-1);
    trees.RemoveTree(m_raidingBehaviorTree);
    m_raidingBehaviorTree = IDType(-1);
    trees.RemoveTree(m_cityAttackBehaviorTree);
    m_cityAttackBehaviorTree = IDType(-1);
    m_aPlayerBribeTurnsRemaining.clear();
    m_aPlayerBribeTurnsRemaining.resize(64);
    m_aClanPlayerStats.clear();
    m_aClanPlayerStats.resize(64);
    m_aInciteTargets.clear();
    m_iLocalFoodYield = 0;
}

// Linux XP2 RVA 0x2825f10
void Instance::Uninitialize() {
    Reset();
    m_aPlayerBribeTurnsRemaining.clear();
    m_aClanPlayerStats.clear();
    m_aInciteTargets.clear();
}

// Linux XP2 RVA 0x2825f90
const Definition::BarbarianTribeName * Instance::GetTribeNameReference() const {
    if (int(m_tribeName) == -1) return nullptr;
    return Definitions::GetBarbarianTribeNameDefinitions().At(uint(m_tribeName));
}

// Linux XP2 RVA 0x2825f50
BarbarianTribeTypes Instance::GetTribeType() const {
    const auto* name = Definitions::GetBarbarianTribeNameDefinitions().At(uint(m_tribeName));
    const auto* type = name ? name->GetTribeTypeReference() : nullptr;
    return type ? BarbarianTribeTypes(type->GetCollectionIndex()) : BarbarianTribeTypes(-1);
}

// Linux XP2 RVA 0x2825950
void Instance::SetWarriorSpawnRate(int rate) {
    if (rate > 0) {
        m_turnsBetweenWarriorSpawn = Rules::Economic::Get().AdjustForGameSpeed(rate);
        return;
    }
    const auto* name = Definitions::GetBarbarianTribeNameDefinitions().At(uint(m_tribeName));
    const auto* tribe = name->GetTribeTypeReference();
    const bool custom = name->GetTurnsToWarriorSpawn().IsValid();
    auto& rules = Rules::Economic::Get();
    m_turnsBetweenWarriorSpawn = rules.AdjustForGameSpeed(
        custom ? name->GetTurnsToWarriorSpawn().Get() : tribe->GetTurnsToWarriorSpawn());
}

// Linux XP2 RVA 0x2826980
bool Instance::CreateMeleeUnit(const PlotCoord & location, int range) {
    const auto* name = Definitions::GetBarbarianTribeNameDefinitions().At(uint(m_tribeName));
    const auto index = name->GetTribeTypeReference()->GetCollectionIndex();
    const auto* tribe = Definitions::GetBarbarianTribeDefinitions().At(index);
    const char* tag = tribe->GetMeleeTag();
    auto units = CreateUnits(tag, location, range, 1, false);
    m_numStandardMilitaryUnits += units.size();
    return units.size() != 0;
}

// Linux XP2 RVA 0x2826a20
bool Instance::CreateRangedUnit(const PlotCoord & location, int range) {
    const auto* name = Definitions::GetBarbarianTribeNameDefinitions().At(uint(m_tribeName));
    const auto index = name->GetTribeTypeReference()->GetCollectionIndex();
    const auto* tribe = Definitions::GetBarbarianTribeDefinitions().At(index);
    const char* tag = tribe->GetRangedTag();
    auto units = CreateUnits(tag, location, range, 1, false);
    m_numStandardMilitaryUnits += units.size();
    return units.size() != 0;
}

// Linux XP2 RVA 0x2826ac0
bool Instance::CreateSiegeUnit(const PlotCoord & location, int range) {
    const auto* name = Definitions::GetBarbarianTribeNameDefinitions().At(uint(m_tribeName));
    const auto index = name->GetTribeTypeReference()->GetCollectionIndex();
    const auto* tribe = Definitions::GetBarbarianTribeDefinitions().At(index);
    const char* tag = tribe->GetSiegeTag();
    auto units = CreateUnits(tag, location, range, 1, false);
    return units.size() != 0;
}

// Linux XP2 RVA 0x2826b60
bool Instance::CreateSupportUnit(const PlotCoord & location, int range) {
    const auto* name = Definitions::GetBarbarianTribeNameDefinitions().At(uint(m_tribeName));
    const auto index = name->GetTribeTypeReference()->GetCollectionIndex();
    const auto* tribe = Definitions::GetBarbarianTribeDefinitions().At(index);
    const char* tag = tribe->GetSupportTag();
    if (!tag) return false;
    auto units = CreateUnits(tag, location, range, 1, false);
    return units.size() != 0;
}

// Linux XP2 RVA 0x2825cd0
bool Instance::CreateBonusUnits(const PlotCoord & location, int range) {
    const auto* name = Definitions::GetBarbarianTribeNameDefinitions().At(uint(m_tribeName));
    const auto index = name->GetTribeTypeReference()->GetCollectionIndex();
    const auto* tribe = Definitions::GetBarbarianTribeDefinitions().At(index);
    unsigned count = 0;
    for (const auto* extra : Definitions::GetBarbarianTribe_ExtraUnitDefinitions()) {
        if (extra->GetTribeTypeHash() == tribe->GetTribeTypeHash())
            count += CreateUnits(extra->GetUnitType(), location, range, extra->GetNumber(), true).size();
    }
    return count != 0;
}

// Linux XP2 RVA 0x2827500
void Instance::OnUnitDied(const Unit::Instance * unit) {
    if (unit->GetOwner() != m_player->GetID()) {
        m_boldness += Context::Globals::GetParameters()->BARBARIAN_BOLDNESS_PER_KILL();
    } else if (unit->GetAIType() == UnitAITypes::UNITAI_EXPLORE) {
        --m_curNumScouts;
        m_turnsSinceScoutDeath = 0;
        m_boldness += Context::Globals::GetParameters()->BARBARIAN_BOLDNESS_PER_SCOUT_LOST();
    } else {
        if (unit->GetFormationClass() != FormationClassTypes::FORMATION_CLASS_SUPPORT) --m_numStandardMilitaryUnits;
        m_boldness += Context::Globals::GetParameters()->BARBARIAN_BOLDNESS_PER_UNIT_LOST();
    }
}

// Linux XP2 RVA 0x28282e0
bool Instance::HasClanTech(TechTypes eTech) const {
    for (auto tech : m_clanTechs)
        if (tech == eTech) return true;
    return false;
}

// Linux XP2 RVA 0x2828330
void Instance::SetHasClanTech(TechTypes eTech, bool bAdd) {
    if (bAdd) {
        if (!HasClanTech(eTech)) m_clanTechs.push_back(eTech);
    } else {
        for (auto it = m_clanTechs.rbegin(); it != m_clanTechs.rend(); it++)
            if (*it == eTech) m_clanTechs.erase(it);
    }
}

// Linux XP2 RVA 0x28267c0
void Instance::StealTech(TechTypes eTech) {
    if (HasClanTech(eTech)) return;
    SetHasClanTech(eTech, true);
    m_iTechStealTurnsCooldown = Context::Globals::GetGame()->GetCurrentGameTurn();
    Context::Globals::GetGame()->GetSignals().OnBarbarianTribeStoleTech.Dispatch(this, eTech);
}

// Linux XP2 RVA 0x28281d0
void Instance::SetConversionEnabled(bool bEnable) {
    const bool bWasEnabled = IsConversionEnabled();
    if (bEnable) {
        if (bWasEnabled) return;
        m_iConversionPoints = 0;
        Reporting::Event::Send(Reporting::Event::Type(0x085098ebu), m_campLocation, m_tribeIndex);
    } else if (bWasEnabled) {
        m_iConversionPoints = -1;
        Reporting::Event::Send(Reporting::Event::Type(0xb0c7744cu), m_campLocation, m_tribeIndex);
    }
}

// Linux XP2 RVA 0x2828420
void Instance::SetConversionPoints(int iValue) {
    if (!IsConversionEnabled()) return;
    const int delta = int(unsigned(iValue) - unsigned(m_iConversionPoints));
    m_iConversionPoints = iValue;
    Context::Globals::GetGame()->GetSignals().OnBarbarianTribeConversionPointsChanged.Dispatch(this, delta);
}

// Linux XP2 RVA 0x2828470
void Instance::ChangeConversionPoints(int iDelta) {
    if (!IsConversionEnabled()) return;
    const int next = int(unsigned(m_iConversionPoints) + unsigned(iDelta));
    SetConversionPoints(next < 0 ? 0 : next);
}

// Linux XP2 RVA 0x28284b0
int Instance::GetConversionPercent() const {
    const auto& manager = Manager::Get();
    if (!manager.GetClansManager().IsActive()) return 0;
    const int threshold = manager.GetClansManager().GetConversionPointThreshold();
    return threshold > 0 ? int(unsigned(m_iConversionPoints) * 100u) / threshold : 0;
}

// Linux XP2 RVA 0x2827220
int Instance::GetPlayerBribeTurnsRemaining(PlayerTypes ePlayer) const {
    const int index = int(ePlayer);
    if (index < 0 || index >= int(m_aPlayerBribeTurnsRemaining.size())) return 0;
    return m_aPlayerBribeTurnsRemaining[index];
}

// Linux XP2 RVA 0x2828500
void Instance::SetPlayerBribeTurnsRemaining(PlayerTypes ePlayer, int iTurns) {
    const int index = int(ePlayer);
    if (index < 0 || index >= int(m_aPlayerBribeTurnsRemaining.size())) return;
    m_aPlayerBribeTurnsRemaining[index] = iTurns < 0 ? 0 : iTurns;
    if (m_aPlayerBribeTurnsRemaining[index] <= 0) return;
    auto& trees = m_player->GetBehaviorTreeManager();
    if (GetRaidingTarget() == ePlayer) {
        trees.RemoveTree(m_raidingBehaviorTree);
        m_raidingBehaviorTree = IDType(-1);
    }
    if (GetAttackTarget() == ePlayer) {
        trees.RemoveTree(m_cityAttackBehaviorTree);
        m_cityAttackBehaviorTree = IDType(-1);
    }
}

// Linux XP2 RVA 0x28286b0
void Instance::ChangePlayerBribeTurnsRemaining(PlayerTypes ePlayer, int iDelta) {
    const int index = int(ePlayer);
    if (index < 0 || index >= int(m_aPlayerBribeTurnsRemaining.size())) return;
    const int next = int(unsigned(m_aPlayerBribeTurnsRemaining[index]) + unsigned(iDelta));
    SetPlayerBribeTurnsRemaining(ePlayer, next < 0 ? 0 : next);
}

// Linux XP2 RVA 0x28285b0
PlayerTypes Instance::GetRaidingTarget() const {
    const auto& trees = m_player->GetBehaviorTreeManager();
    if (m_raidingBehaviorTree == IDType(-1)) return PlayerTypes::NO_PLAYER;
    const auto* tree = trees.FindById(m_raidingBehaviorTree);
    if (!tree) return PlayerTypes::NO_PLAYER;
    return tree->GetTrigger().City ? tree->GetTrigger().City->GetOwner() : tree->GetTrigger().CityId.GetOwner();
}

// Linux XP2 RVA 0x2828630
PlayerTypes Instance::GetAttackTarget() const {
    const auto& trees = m_player->GetBehaviorTreeManager();
    if (m_cityAttackBehaviorTree == IDType(-1)) return PlayerTypes::NO_PLAYER;
    const auto* tree = trees.FindById(m_cityAttackBehaviorTree);
    if (!tree) return PlayerTypes::NO_PLAYER;
    return tree->GetTrigger().City ? tree->GetTrigger().City->GetOwner() : tree->GetTrigger().CityId.GetOwner();
}

// Linux XP2 RVA 0x2828810
void Instance::AddInciteTarget(PlayerTypes ePlayer) {
    auto it = m_aInciteTargets.begin();
    const auto end = m_aInciteTargets.end();
    for (; it != end; ++it) {
        if (it->m_Element == ePlayer) break;
    }
    if (it == end) m_aInciteTargets.push_back(ePlayer, 1);
    else ++it->m_iWeight;
    m_aInciteTargets.StableSortItems();
}

// Linux XP2 RVA 0x2828880
const Utilities::WeightedVector<PlayerTypes, 1> Instance::GetAvailableInciteTargetsForPlayer(PlayerTypes eForPlayer) const {
    Utilities::WeightedVector<PlayerTypes, 1> aResults;
    if (eForPlayer != PlayerTypes::NO_PLAYER) {
        const Player::Instance * const pkPlayer = Player::Manager::GetInstance().GetValidPlayer(eForPlayer);
        if (pkPlayer) {
            const Player::Diplomacy & kPlayerDiplo = pkPlayer->GetDiplomacy();
            for (const auto & itr : m_aInciteTargets) {
                const PlayerTypes eTargetPlayer = itr.m_Element;
                if (eTargetPlayer == eForPlayer) continue;
                if (!kPlayerDiplo.HasMet(eTargetPlayer)) continue;
                aResults.push_back(itr.m_Element, itr.m_iWeight);
            }
        }
    }
    return aResults;
}

// Linux XP2 RVA 0x2828950
PlayerTypes Instance::SelectInciteTarget(PlayerTypes eByPlayer) const {
    const auto & kTargetsForPlayer = GetAvailableInciteTargetsForPlayer(eByPlayer);
    const auto first = kTargetsForPlayer.begin();
    if (first != kTargetsForPlayer.end()) return first->m_Element;
    return PlayerTypes::NO_PLAYER;
}

// Linux XP2 RVA 0x282b3b0
Instance::ClanPlayerStats::ClanPlayerStats()
    : m_iRaidCount(0), m_iHireCount(0), m_iBribeCount(0), m_iInciteCount(0), m_iRansomCount(0),
      m_iLastTurnRaided(-1), m_iLastTurnHired(-1), m_iLastTurnBribed(-1),
      m_iLastTurnIncited(-1), m_iLastTurnRansomed(-1) {}

// Linux XP2 RVA 0x28289b0
void Instance::ClanPlayerStats::AddHiredUnit(UnitTypes eUnitType) {
    for (auto type : m_aUnitTypesHired)
        if (type == eUnitType) return;
    m_aUnitTypesHired.push_back(eUnitType);
}

// Linux XP2 RVA 0x2825de0
void Instance::RecalculateLocalFoodYield() {
    m_iLocalFoodYield = 0;
    Context::Globals::GetMap()->IterateNeighbors(m_campLocation, 1,
        // Linux XP2 RVA 0x2828f20
        [this](const Map::Plot::Instance* plot) {
            if (plot && plot->GetOwner() == PlayerTypes::NO_PLAYER)
                m_iLocalFoodYield += plot->GetYield(YIELD_FOOD);
        });
    m_iLocalFoodYield = m_iLocalFoodYield > 0 ? m_iLocalFoodYield : 1;
}

// Linux XP2 RVA 0x2825bc0
bool Instance::CreateScouts(const PlotCoord & location, int range, int num) {
    const auto* name = Definitions::GetBarbarianTribeNameDefinitions().At(uint(m_tribeName));
    const auto index = name->GetTribeTypeReference()->GetCollectionIndex();
    const auto* tribe = Definitions::GetBarbarianTribeDefinitions().At(index);
    auto units = CreateUnits(tribe->GetScoutTag(), location, range, num, false);
    for (auto* unit : units) unit->SetAIType(UnitAITypes::UNITAI_EXPLORE);
    m_curNumScouts += units.size();
    return units.size() != 0;
}

// Linux XP2 RVA 0x28276a0
const Definition::BarbarianAttackForce * Instance::GetAttackForceForTribe(HandicapTypes targetHandicap, bool raidingForce) const {
    for (const auto& attackForce : Definitions::GetBarbarianTribeNameDefinitions().At(uint(m_tribeName))->GetAttackCollection()) {
        if (attackForce && attackForce->IsRaidingForce() == raidingForce) {
            if (int(targetHandicap) == -1 ||
                ((!attackForce->GetMinDifficultyReference() ||
                  int(attackForce->GetMinDifficultyReference()->GetCollectionIndex()) <= int(targetHandicap)) &&
                 (!attackForce->GetMaxDifficultyReference() ||
                  int(attackForce->GetMaxDifficultyReference()->GetCollectionIndex()) >= int(targetHandicap)))) {
                return attackForce;
            }
        }
    }
    for (const auto& attackForce : Definitions::GetBarbarianTribeNameDefinitions().At(uint(m_tribeName))->GetTribeTypeReference()->GetAttackCollection()) {
        if (attackForce && attackForce->IsRaidingForce() == raidingForce) {
            if (int(targetHandicap) == -1 ||
                ((!attackForce->GetMinDifficultyReference() ||
                  int(attackForce->GetMinDifficultyReference()->GetCollectionIndex()) <= int(targetHandicap)) &&
                 (!attackForce->GetMaxDifficultyReference() ||
                  int(attackForce->GetMaxDifficultyReference()->GetCollectionIndex()) >= int(targetHandicap)))) {
                return attackForce;
            }
        }
    }
    return nullptr;
}

// Linux XP2 RVA 0x2827590
void Instance::AdjustForceNeeded(uint & numMelee, uint & numRanged, uint & numSiege, uint & numSupport, HandicapTypes handicap, bool raidingForce) const {
    const auto* force = GetAttackForceForTribe(handicap, raidingForce);
    if (!force) return;
    numMelee = force->GetNumMeleeUnits();
    numRanged = force->GetNumRangeUnits();
    numSiege = force->GetNumSiegeUnits();
    numSupport = force->GetNumSupportUnits();
    if (numMelee && !HasUnit(force->GetMeleeTag())) numMelee = 0;
    if (numRanged && !HasUnit(force->GetRangeTag())) numRanged = 0;
    if (numSiege && !HasUnit(force->GetSiegeTag())) numSiege = 0;
    if (numSupport && !HasUnit(force->GetSupportTag())) numSupport = 0;
}

// Linux XP2 RVA 0x2827830
bool Instance::HasUnit(const char * tag) const {
    const auto* tags = Context::Globals::GetTags();
    if (!tag) return false;
    const auto& definitions = Definitions::GetUnitDefinitions();
    auto unit = definitions.begin();
    const auto end = definitions.end();
    for (; unit != end; ++unit) {
        if (!tags->HasTag((*unit)->GetTypeHash(), tag)) continue;
        if (!m_player->GetUnits().CanEverTrain(UnitTypes((*unit)->GetCollectionIndex()))) continue;
        if ((*unit)->GetPrereqTechReference()) {
            if (!m_player->GetTechs().HasTech(TechTypes((*unit)->GetPrereqTechReference()->GetCollectionIndex()))) continue;
        }
        if ((*unit)->GetPrereqCivicReference() &&
            !m_player->GetCulture().HasCivic(CivicTypes((*unit)->GetPrereqCivicReference()->GetCollectionIndex()))) continue;
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2825fb0
UnitTypes Instance::FindBestAvailableUnit(const char * pTag) const {
    const auto* tags = Context::Globals::GetTags();
    const auto& manager = Manager::Get();
    GetTribeType();
    auto best = UnitTypes(-1);
    int strength = 0;
    if (!pTag) return best;
    const auto& definitions = Definitions::GetUnitDefinitions();
    auto unit = definitions.begin();
    const auto end = definitions.end();
    for (; unit != end; ++unit) {
        if (!tags->HasTag((*unit)->GetTypeHash(), pTag)) continue;
        const auto type = UnitTypes((*unit)->GetCollectionIndex());
        bool eligible = manager.CanTribeTrainUnitNow(m_tribeIndex, type);
        if (manager.GetClansManager().IsActive())
            eligible |= manager.GetClansManager().CanTribeTrainUnit(this, type);
        if (eligible && (int(best) == -1 || (*unit)->GetCombat() > strength)) {
            strength = (*unit)->GetCombat();
            best = type;
        }
    }
    return best;
}

// Linux XP2 RVA 0x263d630
const eastl::vector<TechTypes, eastl::allocator> Instance::GetStolenTechs() const {
    return m_clanTechs;
}

// Linux XP2 RVA 0x28256e0
void Instance::Initialize(Player::Instance * player, int index, BarbarianNameTypes tribeType,
                          const PlotCoord & campLocation) {
    m_player = player;
    m_tribeName = tribeType;
    m_tribeIndex = index;
    m_campLocation = campLocation;
    m_living = true;
    const int invalidIndex = -1;
    m_rampageTarget = PlayerTypes(invalidIndex);
    m_boldness = 0;
    m_curNumScouts = 0;
    m_turnsSinceScoutDeath = 0;
    m_numStandardMilitaryUnits = 0;
    m_turnsSinceLastWarriorSpawn = 0;
    m_percentRangedUnits = 25;
    m_requiredMeleeSpawn = 0;
    m_requiredRangedSpawn = 0;
    m_requiredSiegeSpawn = 0;
    m_requiredSupportSpawn = 0;
    m_neededUnitTags.clear();
    m_iTechStealTurnsCooldown = invalidIndex;
    m_iConversionPoints = 0;
    m_aPlayerBribeTurnsRemaining.clear();
    m_aPlayerBribeTurnsRemaining.resize(64);
    m_aClanPlayerStats.clear();
    m_aClanPlayerStats.resize(64);
    m_aInciteTargets.clear();
    m_scoutingBehaviorTree = IDType(-1);
    m_raidingBehaviorTree = IDType(-1);
    m_cityAttackBehaviorTree = IDType(-1);
    m_raidingScore = 0;
    m_turnsInEnemyTerritory = 0;
    m_maxNumScouts = 1;
    const auto & tribeDef = Definitions::GetBarbarianTribeNameDefinitions().At(uint(tribeType));
    const auto & tribeTypeDef = tribeDef->GetTribeTypeReference();
    if (tribeDef->GetNumScouts().IsValid()) m_maxNumScouts = tribeDef->GetNumScouts().Get();
    m_maxStandardMilitaryUnits = 5;
    if (tribeDef->GetNumMilitary().IsValid())
        m_maxStandardMilitaryUnits = tribeDef->GetNumMilitary().Get();
    m_turnsBetweenWarriorSpawn = 15;
    if (tribeDef->GetTurnsToWarriorSpawn().IsValid())
        m_turnsBetweenWarriorSpawn = tribeDef->GetTurnsToWarriorSpawn().Get();
    SetWarriorSpawnRate(-1);
    if (tribeDef->GetPercentRangedUnits().IsValid())
        m_percentRangedUnits = tribeDef->GetPercentRangedUnits().Get();
    else
        m_percentRangedUnits = tribeTypeDef->GetPercentRangedUnits();

    if (campLocation.IsValid()) {
        auto * configuration = Context::Globals::GetConfiguration();
        if (configuration && !configuration->IsWorldBuilderEditor()) {
            CreateDefender(campLocation);
            CreateScouts(campLocation, 3, m_maxNumScouts);
            CreateBonusUnits(campLocation, 3);
        }
    }
    RecalculateLocalFoodYield();
}

// Linux XP2 RVA 0x2825a00
bool Instance::CreateDefender(const PlotCoord & location) {
    const auto * tribeName = Definitions::GetBarbarianTribeNameDefinitions().At(uint(m_tribeName));
    const BarbarianTribeTypes tribe =
        BarbarianTribeTypes(tribeName->GetTribeTypeReference()->GetCollectionIndex());
    const auto & tribeDef = Definitions::GetBarbarianTribeDefinitions().At(uint(tribe));
    const char * const & defenderTag = tribeDef->GetDefenderTag();
    auto * log = Context::Globals::GetLogging()->GetLogFile(0xde69960au);
    ::Types::Vector<Unit::Instance *, ::Types::LinearAlloc::Default<1, 0> > units =
        CreateUnits(defenderTag, location, 0, 1, false);
    const int iGameTurn = Context::Globals::GetGame()->GetCurrentGameTurn();
    for (Unit::Instance *& unit : units) {
        unit->SetAIType(UnitAITypes::UNITAI_DEFENDER);
        if (log && log->IsEnabled()) {
            log->Message("%d, %s, %s, %d-%d", iGameTurn,
                         Definitions::GetBarbarianTribeNameDefinitions().At(uint(m_tribeName))->GetTribeDisplayName(),
                         unit->GetDefinition()->GetUnitType(), unit->GetLocation().x, unit->GetLocation().y);
        }
    }
    return units.size() != 0;
}

// Linux XP2 RVA 0x2826820
::Types::Vector<Unit::Instance *, ::Types::LinearAlloc::Default<1, 0> > Instance::CreateUnits(
    const char * tag, const PlotCoord & location, int range, int numUnits, bool bUnitTypeNotTag) {
    UnitTypes bestUnit = static_cast<UnitTypes>(-1);
    DomainTypes domain;
    ::Types::Vector<Unit::Instance *, ::Types::LinearAlloc::Default<1, 0> > createdUnits;
    if (tag) {
        if (!bUnitTypeNotTag) {
            bestUnit = FindBestAvailableUnit(tag);
        } else {
            const auto * pUnit = Definitions::GetUnitDefinitions().Find(tag);
            if (pUnit) bestUnit = static_cast<UnitTypes>(pUnit->GetCollectionIndex());
        }
        if (int(bestUnit) != -1) {
            const auto * const pkUnitInfo = Definitions::GetUnitDefinitions().At(uint(bestUnit));
            domain = Definition::Utility::NameToDomainType(pkUnitInfo->GetDomainHash());
            int numSpawned = 0;
            int numToSpawn = numUnits;
            // Linux XP2 RVA 0x2828c30
            auto unitPlacer = [&numSpawned, &createdUnits, numToSpawn, domain, bestUnit, this](const Map::Plot::Instance * plot) {
                if (numSpawned >= numToSpawn || plot->IsImpassable() ||
                    int(plot->GetCityAttributes().GetDistrictType()) != -1 || plot->GetUnitCount() != 0 ||
                    plot->IsWater() != (domain == static_cast<DomainTypes>(0))) return;
                auto * unit = Unit::Manager::Edit().InitUnit(m_player, bestUnit, PlotCoord());
                if (!unit) return;
                unit->SetBarbarianTribeIndex(m_tribeIndex);
                PlotCoord kSpawnLoc;
                if (!Unit::Placement::IsValidLocation(unit, plot->GetLocation(), 16, &kSpawnLoc, 2, {})) {
                    Unit::Manager::Edit().Kill(unit, true, PlayerTypes(-1));
                    return;
                }
                Unit::Placement::Set(unit, kSpawnLoc, 1, 0);
                createdUnits.push_back(unit);
                ++numSpawned;
                Context::Globals::GetGame()->GetSignals().OnUnitInitialized.Dispatch(unit, nullptr);
                const int turn = Context::Globals::GetGame()->GetCurrentGameTurn();
                if (auto * log = Context::Globals::GetLogging()->GetLogFile(0x94da6ae3u))
                    log->Message("%i, %i, %s", turn, m_tribeIndex, unit->GetDefinition()->GetName());
            };
            Context::Globals::GetMap()->IterateNeighbors(location, uint(range), unitPlacer);
        }
    }
    return createdUnits;
}

// Linux XP2 RVA 0x2826c10
bool Instance::StartCityAttackBehaviorTree(const AI::GameModifierAnalysis & trigger) {
    if (m_raidingBehaviorTree != IDType(-1) || m_cityAttackBehaviorTree != IDType(-1)) return false;
    const auto * name = Definitions::GetBarbarianTribeNameDefinitions().At(uint(m_tribeName));
    const char * operation = name->GetTribeTypeReference()->GetCityAttackOperation();
    auto & military = m_player->GetMilitaryAI();
    const uint operationHash = Utilities::MakeHash(operation);
    auto * started = military.StartMilitaryOperation(operationHash, trigger.City->GetLocation(), true);
    if (!started) return false;
    started->SetTargetAndRallyPoints(trigger.City->GetLocation(), m_campLocation);
    started->SetEnemyPlayer(trigger.City->GetOwner());
    auto & behaviorManager = m_player->GetBehaviorTreeManager();
    auto * behaviorTree = behaviorManager.FindById(started->GetTreeManagerId());
    if (behaviorTree) {
        behaviorTree->AssignTrigger(trigger);
        String::Basic ownerName;
        ownerName.Format("Tribe %d", m_tribeIndex);
        behaviorTree->ChangeOwnerName(ownerName);
        m_cityAttackBehaviorTree = behaviorTree->GetTreeId();
    }
    Context::Globals::GetGame()->GetSignals().OnBarbarianInvasionStarted.Dispatch(m_tribeName, trigger.City);
    return true;
}

// Linux XP2 RVA 0x2826d80
bool Instance::StartRaidingBehaviorTree(const AI::GameModifierAnalysis & trigger) {
    if (m_raidingBehaviorTree != IDType(-1) || m_cityAttackBehaviorTree != IDType(-1)) return false;
    const auto * name = Definitions::GetBarbarianTribeNameDefinitions().At(uint(m_tribeName));
    const char * treeName = name->GetRaidingBehaviorTree();
    if (!treeName) {
        const auto * fallbackName = Definitions::GetBarbarianTribeNameDefinitions().At(uint(m_tribeName));
        treeName = fallbackName->GetTribeTypeReference()->GetRaidingBehaviorTree();
    }
    auto & military = m_player->GetMilitaryAI();
    const uint treeHash = Utilities::MakeHash(treeName);
    auto * started = military.StartMilitaryOperation(treeHash, trigger.City->GetLocation(), true);
    if (!started) return false;
    started->SetTargetAndRallyPoints(trigger.City->GetLocation(), m_campLocation);
    auto & behaviorManager = m_player->GetBehaviorTreeManager();
    auto * behaviorTree = behaviorManager.FindById(started->GetTreeManagerId());
    if (behaviorTree) {
        behaviorTree->AssignTrigger(trigger);
        String::Basic ownerName;
        ownerName.Format("Tribe %d", m_tribeIndex);
        behaviorTree->ChangeOwnerName(ownerName);
        m_raidingBehaviorTree = behaviorTree->GetTreeId();
    }
    ResetRaidScore();
    Context::Globals::GetGame()->GetSignals().OnBarbarianRaidStarted.Dispatch(m_tribeName, trigger.City);
    return true;
}

// Linux XP2 RVA 0x2827970
const City::Instance * Instance::GetNearestPlayerCity(int iMaxDistance, PlayerTypes eOwner) const {
    const City::Instance * nearest = nullptr;
    int bestDistance = iMaxDistance + 1;
    auto cityId = m_scoutedCities.begin();
    const auto scoutedEnd = m_scoutedCities.end();
    for (; cityId != scoutedEnd; ++cityId) {
        Player::ComponentID id(*cityId);
        if (eOwner != PlayerTypes(-1) && id.GetOwner() != eOwner) continue;
        const auto * city = City::CManager::GetCity(id);
        if (!city) continue;
        const int distance = Context::Globals::GetMap()->GetPlotDistance(city->GetLocation(), m_campLocation);
        if (distance < bestDistance) {
            nearest = City::CManager::GetCity(city->GetComponentID());
            bestDistance = distance;
        }
    }
    auto raidedCityId = m_raidedCities.begin();
    const auto raidedEnd = m_raidedCities.end();
    for (; raidedCityId != raidedEnd; ++raidedCityId) {
        Player::ComponentID id(*raidedCityId);
        if (eOwner != PlayerTypes(-1) && id.GetOwner() != eOwner) continue;
        const auto * city = City::CManager::GetCity(id);
        if (!city) continue;
        const int distance = Context::Globals::GetMap()->GetPlotDistance(city->GetLocation(), m_campLocation);
        if (distance < bestDistance) {
            nearest = City::CManager::GetCity(city->GetComponentID());
            bestDistance = distance;
        }
    }
    if (nearest) return nearest;
    return Rules::Cities::Shared::Instance::GetNearestPlayerCity(eOwner, m_campLocation, iMaxDistance);
}

// Linux XP2 RVA 0x2828710
Unit::Instance * Instance::FindFirstRansomUnit(PlayerTypes ePlayer) const {
    for (Unit::Instance & unit : m_player->EditUnits()) {
        if (unit.GetBarbarianTribeIndex() != m_tribeIndex) continue;
        if (unit.IsDead() || unit.IsDelayedDeath() || unit.IsCombat()) continue;
        if (unit.GetOriginalOwner() == ePlayer) return &unit;
    }
    return nullptr;
}

// Linux XP2 RVA 0x2826130
void Instance::OnTurnActivate() {
    if (!m_living || !m_campLocation.IsValid()) return;
    auto * game = Context::Globals::GetGame();
    game->GetCurrentGameTurn();
    RecalculateLocalFoodYield();
    const auto & barbarianManager = Manager::Get();
    const auto & clans = barbarianManager.GetClansManager();
    if (clans.IsActive()) {
        if (IsConversionEnabled()) {
            const int chance = game->GetParameters().BARBARIAN_CLANS_CIV_CONVERSION_INCREMENT_CHANCE();
            const int roll = game->GetRandNum(100, "[BarbarianTribe_Instance] Conversion Point Chance");
            if (chance < roll) {
                const int logPoints = int(::logf(float(m_iConversionPoints)));
                const int increment = logPoints < 2 ? 1 : int(::logf(float(m_iConversionPoints)));
                m_iConversionPoints += increment;
            }
        }
        for (int i = 0; i < int(m_aPlayerBribeTurnsRemaining.size()); ++i) {
            if (m_aPlayerBribeTurnsRemaining[i] > 0) {
                --m_aPlayerBribeTurnsRemaining[i];
                if (m_aPlayerBribeTurnsRemaining[i] == 0)
                    game->GetSignals().OnBarbarianTribeBribeExpired.Dispatch(this, PlayerTypes(i));
            }
        }
        if (m_iTechStealTurnsCooldown <= 0 || m_iTechStealTurnsCooldown-- == 1) {
            const TechTypes tech = barbarianManager.GetClansManager().GetBestTechStealForTribe(this);
            if (int(tech) != -1) {
                StealTech(tech);
                int iBaseCooldown = game->GetParameters().BARBARIAN_CLANS_TECH_STEAL_INTERVAL_STANDARD();
                iBaseCooldown = Rules::Economic::Get().AdjustForGameSpeed(iBaseCooldown);
                int iVariance = game->GetParameters().BARBARIAN_CLANS_TECH_STEAL_VARIANCE_STANDARD();
                iVariance = Rules::Economic::Get().AdjustForGameSpeed(iVariance);
                const int iRandomVariance = game->GetRandNum(uint16(iVariance),
                    "[BarbarianTribe_Instance] Tech Steal Cooldown");
                m_iTechStealTurnsCooldown = iBaseCooldown - iVariance / 2 + iRandomVariance;
            }
        }
    }
    ++m_turnsSinceLastWarriorSpawn;
    if (m_turnsSinceLastWarriorSpawn < m_turnsBetweenWarriorSpawn) {
        if (m_curNumScouts < m_maxNumScouts && ++m_turnsSinceScoutDeath > 4) {
            CreateScouts(m_campLocation, 2, 1);
            m_turnsSinceScoutDeath = 0;
        }
    } else {
        m_turnsSinceLastWarriorSpawn = 0;
        if (m_neededUnitTags.size() != 0) {
            CreateUnits(m_neededUnitTags.begin()->c_str(), m_campLocation, 1, 1, false);
            m_neededUnitTags.erase(m_neededUnitTags.begin());
        } else if (m_requiredMeleeSpawn > 0 && CreateMeleeUnit(m_campLocation, 1)) {
            --m_requiredMeleeSpawn;
        } else if (m_requiredRangedSpawn > 0 && CreateRangedUnit(m_campLocation, 1)) {
            --m_requiredRangedSpawn;
        } else if (m_requiredSiegeSpawn > 0 && CreateSiegeUnit(m_campLocation, 1)) {
            --m_requiredSiegeSpawn;
        } else if (m_requiredSupportSpawn > 0 && CreateSupportUnit(m_campLocation, 1)) {
            --m_requiredSupportSpawn;
        } else if (m_numStandardMilitaryUnits < m_maxStandardMilitaryUnits) {
            const int roll = game->GetRandNum(100, "Barbarian Ranged unit roll");
            if (m_percentRangedUnits > roll) CreateRangedUnit(m_campLocation, 1);
            else CreateMeleeUnit(m_campLocation, 1);
        }
    }
    const auto & behaviorManager = m_player->GetBehaviorTreeManager();
    if (m_scoutingBehaviorTree != IDType(-1) && !behaviorManager.FindById(m_scoutingBehaviorTree))
        m_scoutingBehaviorTree = IDType(-1);
    if (m_raidingBehaviorTree != IDType(-1) && !behaviorManager.FindById(m_raidingBehaviorTree))
        m_raidingBehaviorTree = IDType(-1);
    if (m_cityAttackBehaviorTree != IDType(-1) && !behaviorManager.FindById(m_cityAttackBehaviorTree))
        m_cityAttackBehaviorTree = IDType(-1);
    m_boldness += Context::Globals::GetParameters()->BARBARIAN_BOLDNESS_PER_TURN();
    if (m_raidedCities.size() != 0 && m_cityAttackBehaviorTree == IDType(-1)) {
        const auto & tribeDef = Definitions::GetBarbarianTribeNameDefinitions().At(uint(m_tribeName));
        const int neededBoldness = tribeDef->GetTribeTypeReference()->GetCityAttackBoldness();
        if (m_boldness < neededBoldness) return;
        AI::GameModifierAnalysis trigger;
        trigger.City = City::CManager::GetCity(m_raidedCities.back());
        if (trigger.City) {
            trigger.Count = m_tribeIndex;
            trigger.Plot = trigger.City->GetPlot();
            trigger.Handicap = Player::Manager::GetInstance().GetPlayer(trigger.City->GetOwner()).GetHandicap();
            if (!StartCityAttackBehaviorTree(trigger)) return;
        }
        m_raidedCities.pop_back();
    } else if (m_scoutedCities.size() != 0 && m_raidingBehaviorTree == IDType(-1)) {
        const auto & tribeDef = Definitions::GetBarbarianTribeNameDefinitions().At(uint(m_tribeName));
        const int neededBoldness = tribeDef->GetRaidingBoldness().IsValid()
            ? tribeDef->GetRaidingBoldness().Get()
            : tribeDef->GetTribeTypeReference()->GetRaidingBoldness();
        if (m_boldness < neededBoldness) return;
        AI::GameModifierAnalysis trigger;
        trigger.City = City::CManager::GetCity(m_scoutedCities.back());
        if (trigger.City) {
            trigger.Count = m_tribeIndex;
            trigger.Plot = trigger.City->GetPlot();
            trigger.Handicap = Player::Manager::GetInstance().GetPlayer(trigger.City->GetOwner()).GetHandicap();
            if (!StartRaidingBehaviorTree(trigger)) return;
        }
        m_scoutedCities.pop_back();
    }
}

// Linux XP2 RVA 0x2826f00
void Instance::OnBehaviorTreeNotice(IDType treeId) {
    const auto & tribeDef = Definitions::GetBarbarianTribeNameDefinitions().At(uint(m_tribeName));
    auto & behaviorManager = m_player->GetBehaviorTreeManager();
    auto * const & behaviorTree = behaviorManager.FindById(treeId);
    if (!behaviorTree) return;
    int neededBoldness = -1;
    AI::GameModifierAnalysis trigger(behaviorTree->GetTrigger());
    trigger.UnitList.clear();
    if (!trigger.City) return;
    trigger.Plot = trigger.City->GetPlot();
    trigger.Handicap = Player::Manager::GetInstance().GetPlayer(trigger.City->GetOwner()).GetHandicap();
    std::function<bool(const AI::GameModifierAnalysis &)> startTree;
    ::Types::Vector<Player::ComponentID, ::Types::LinearAlloc::Default<1, 0> > * recordCityList = &m_scoutedCities;
    bool readyForNextPhase = true;
    if (m_scoutingBehaviorTree != IDType(-1) && treeId == m_scoutingBehaviorTree) {
        neededBoldness = tribeDef->GetRaidingBoldness().IsValid() ? tribeDef->GetRaidingBoldness().Get()
            : tribeDef->GetTribeTypeReference()->GetRaidingBoldness();
        startTree = Message::Slot(this, &Instance::StartRaidingBehaviorTree);
        readyForNextPhase = m_raidingBehaviorTree == IDType(-1);
        IdList scoutingUnits;
        m_player->GetAiControlManager().GetMyUnits(treeId, scoutingUnits);
        for (const uint & scoutId : scoutingUnits) {
            Unit::Instance * scoutUnit = m_player->GetUnits().Find(scoutId);
            scoutUnit->SetBarbarianTargetPlayer(PlayerTypes(-1));
        }
    } else if (m_raidingBehaviorTree != IDType(-1) && treeId == m_raidingBehaviorTree) {
        neededBoldness = tribeDef->GetTribeTypeReference()->GetCityAttackBoldness();
        startTree = Message::Slot(this, &Instance::StartCityAttackBehaviorTree);
        recordCityList = &m_raidedCities;
    }
    if (GetPlayerBribeTurnsRemaining(trigger.City->GetOwner()) > 0) readyForNextPhase = false;
    if (m_boldness >= neededBoldness && readyForNextPhase) {
        if (startTree && !startTree(trigger))
            recordCityList->push_back(trigger.City->GetComponentID());
    } else {
        recordCityList->push_back(trigger.City->GetComponentID());
    }
}

// Linux XP2 RVA 0x2827260
void Instance::OnCitySpotted(const Unit::Instance * unit, const City::Instance * city) {
    if (m_scoutingBehaviorTree != IDType(-1) || !city ||
        !Player::Manager::GetInstance().IsMajor(city->GetOwner())) return;
    Player::Instance & opponent = Player::Manager::GetInstance().GetPlayer(city->GetOwner());
    AI::GameModifierAnalysis trigger;
    trigger.Unit = unit;
    trigger.City = city;
    trigger.Count = m_tribeIndex;
    trigger.Handicap = opponent.IsHuman() ? opponent.GetHandicap() : HandicapTypes(3);
    trigger.Plot = Context::Globals::GetMap()->GetPlotUnchecked(m_campLocation);
    trigger.UnitList.push_back(unit->GetID());
    const char * treeName = Definitions::GetBarbarianTribeNameDefinitions().At(
        uint(m_tribeName))->GetScoutingBehaviorTree();
    if (!treeName) {
        treeName = Definitions::GetBarbarianTribeNameDefinitions().At(
            uint(m_tribeName))->GetTribeTypeReference()->GetScoutingBehaviorTree();
    }
    auto & behaviorManager = m_player->GetBehaviorTreeManager();
    auto * tree = behaviorManager.CreateOneUseBehaviorTree(treeName, "Barbarian Behavior");
    if (tree) {
        tree->AssignTrigger(trigger);
        tree->AddToAiControl(*m_player, AI::Control::ControlPriority(3));
        m_scoutingBehaviorTree = tree->GetTreeId();
    }
    const_cast<Unit::Instance *>(unit)->SetBarbarianTargetPlayer(city->GetOwner());
    Context::Globals::GetGame()->GetSignals().OnBarbarianSpottedCity.Dispatch(m_tribeName, city);
    [[maybe_unused]] const auto spotted = Utilities::MakeHash("BARBARIAN_SPOTTED_CITY");
    [[maybe_unused]] const auto raid = Utilities::MakeHash("BARBARIAN_RAID_STARTED");
    Reporting::Event::Send(Reporting::Event::Type(0xb19dd18bu), city->GetComponentID(), unit->GetComponentID());
}

// Linux XP2 RVA 0x2827ba0
void Instance::ExpelForeignUnitsFromCamp() {
    Map::Instance & kMap = Map::EditInstance();
    const Map::UnitContainer & kUnits = kMap.GetUnits();
    for (int iLayerIndex = 0; iLayerIndex < int(kUnits.GetLayerCount()); ++iLayerIndex) {
        Map::ComponentIDFixedVector kPlotUnits(kMap.GetUnits().GetUnitsByIndex(m_campLocation, iLayerIndex));
        for (auto & kUnitID : kPlotUnits) {
            Unit::Instance * pkUnit = Unit::CManager::EditUnit(kUnitID);
            if (pkUnit->IsBarbarian() && pkUnit->GetBarbarianTribeIndex() == m_tribeIndex) continue;
            const Player::Instance & kUnitPlayer = Player::Manager::GetInstance().GetPlayer(pkUnit->GetOwner());
            PlotCoord kNewCoord;
            const auto eResult = Unit::Placement::IsValidLocation(pkUnit, m_campLocation, 0x20, &kNewCoord, 2, {});
            if (int(eResult) == 2) {
                Unit::Placement::Set(pkUnit, kNewCoord, 0, 0);
                pkUnit->FinishMoves();
                if (kUnitPlayer.IsHuman()) {
                    const auto * pkTribeNameInfo = GetTribeNameReference();
                    Localization::String message =
                        Localization::Lookup("LOC_NOTIFICATION_CLAN_RAID_REPRISAL_UNIT_MOVED_MESSAGE");
                    Localization::String summary =
                        Localization::Lookup("LOC_NOTIFICATION_CLAN_RAID_REPRISAL_UNIT_MOVED_SUMMARY");
                    summary << pkUnit->GetName();
                    summary << pkTribeNameInfo->GetTribeDisplayName();
                    Reporting::Notification::Send(pkUnit->GetOwner(),
                        Reporting::Notification::Type(0x1ed7d191u), kNewCoord, message, summary);
                }
            } else {
                if (kUnitPlayer.IsHuman()) {
                    const auto * pkTribeNameInfo = GetTribeNameReference();
                    Localization::String message =
                        Localization::Lookup("LOC_NOTIFICATION_CLAN_RAID_REPRISAL_UNIT_KILLED_MESSAGE");
                    Localization::String summary =
                        Localization::Lookup("LOC_NOTIFICATION_CLAN_RAID_REPRISAL_UNIT_KILLED_SUMMARY");
                    summary << pkUnit->GetName();
                    summary << pkTribeNameInfo->GetTribeDisplayName();
                    Reporting::Notification::Send(pkUnit->GetOwner(),
                        Reporting::Notification::Type(0x3f11d594u), m_campLocation, message, summary);
                }
                Unit::Manager::Edit().Kill(pkUnit, false, PlayerTypes(-1));
            }
        }
    }
}

// Linux XP2 RVA 0x2827f60
void Instance::ExpelTribeUnitsFromPlayerTerritory(PlayerTypes ePlayer) {
    std::function<bool(const Map::Plot::Instance *, const Unit::Instance *, const Definition::Unit *)> pFunc = [ePlayer](
        const Map::Plot::Instance * plot, const Unit::Instance *, const Definition::Unit *) {
        return plot->GetOwner() == ePlayer;
    };
    Manager & kBarbarianManager = Manager::Edit();
    const ClansManager & kBarbClanManager = Manager::Get().GetClansManager();
    Player::Instance & kBarbPlayer = Context::Globals::EditPlayer(kBarbarianManager.GetPlayer()->GetID());
    Player::Units & kBarbUnits = kBarbPlayer.EditUnits();
    for (Unit::Instance & kUnitID : kBarbUnits) {
        Unit::Instance * pkUnit = kBarbUnits.Find(kUnitID.GetID());
        if (pkUnit->GetBarbarianTribeIndex() != m_tribeIndex) continue;
        if (kBarbClanManager.IsClanExcludeUnitType(pkUnit->GetType())) continue;
        if (!pkUnit->GetPlot() || pkUnit->GetPlot()->GetOwner() != ePlayer) continue;
        PlotCoord alternateLocation;
        if (int(Unit::Placement::IsValidLocation(pkUnit->GetFormation(), pkUnit->GetLocation(),
                0x20, &alternateLocation, INT_MAX, pFunc)) != 2) continue;
        Unit::Placement::Set(pkUnit->EditFormation(), alternateLocation, 1, 0);
        Unit::Operations::Manager::Edit().Clear(pkUnit);
        Unit::Operations::Manager::Edit().SetActivityType(pkUnit, UnitActivityTypes::ACTIVITY_AWAKE);
    }
}

// Linux XP2 RVA 0x2825470
AutoVariableString Instance::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("Tribe: %d, name: %s, %s, Location: %d %d, Boldness: %d, Scouts: %d of %d, Next Warrior: %d of %d",
        m_tribeIndex,
        Definitions::GetBarbarianTribeNameDefinitions().At(static_cast<uint>(m_tribeName))->GetTribeNameType(),
        (m_living ? "Living" : "Dead"), m_campLocation.x, m_campLocation.y, m_boldness,
        m_curNumScouts, m_maxNumScouts, m_turnsSinceLastWarriorSpawn, m_turnsBetweenWarriorSpawn);
    text.append_sprintf(", %d military of %d",
        m_numStandardMilitaryUnits, m_maxStandardMilitaryUnits);
    text.append_sprintf(", scout died %d, Raiding: %d and %d, Trees: %d and %d, Cities: ",
        m_turnsSinceScoutDeath, m_raidingScore, m_turnsInEnemyTerritory, m_scoutingBehaviorTree,
        m_raidingBehaviorTree);
    text << m_scoutedCities;
    text << m_raidedCities;
    text.append_sprintf(", [Clans Mode] Last Tech Steal turn: %d, Conversion Points: %i ",
        m_iTechStealTurnsCooldown, m_iConversionPoints);
    text << m_clanTechs;
    return text;
}

} // namespace GameCore::Barbarian

// Linux XP2 RVA 0x2825420
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Barbarian::Instance & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
