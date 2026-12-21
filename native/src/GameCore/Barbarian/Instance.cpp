#include "Types/Vector.inl"
#include "GameCore/Definition/Civic.hpp"
#include "GameCore/Definition/Technology.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Tag/Repository.hpp"
#include "GameCore/Reporting/Event/Type.hpp"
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
#include "GameCore/Definition/BarbarianTribe.hpp"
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
#include "GameCore/Barbarian/Instance.hpp"
#include "AutoVariableString.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/BarbarianAttackForce.hpp"
#include "GameCore/Definition/BarbarianTribeName.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Utilities/WeightedVector.inl"

// Linux XP2 RVA 0x2825220
void GameCore::Barbarian::Instance::InitializeSignals() {
}

namespace GameCore { extern YieldTypes YIELD_FOOD; }

namespace GameCore::Barbarian {

// Linux XP2 RVA 0x28255d0
Instance::Instance() = default;

} // namespace GameCore::Barbarian

// Linux XP2 RVA 0x2708f30
GameCore::BarbarianNameTypes GameCore::Barbarian::Instance::GetTribeNameType() const { return m_tribeName; }

// Linux XP2 RVA 0x263ce50
int GameCore::Barbarian::Instance::GetTribeIndex() const { return m_tribeIndex; }

// Linux XP2 RVA 0x263d420
bool GameCore::Barbarian::Instance::IsAlive() const { return m_living; }

// Linux XP2 RVA 0x263e070
int GameCore::Barbarian::Instance::GetLocalFoodYield() const { return m_iLocalFoodYield; }

// Linux XP2 RVA 0x26a4d50
::Data::TypedVariantMap & GameCore::Barbarian::Instance::EditDynamicProperties() { return m_kProperties; }

// Linux XP2 RVA 0x263e010
const ::Data::TypedVariantMap & GameCore::Barbarian::Instance::GetDynamicProperties() const { return m_kProperties; }

// Linux XP2 RVA 0x263ce60
int GameCore::Barbarian::Instance::GetConversionPoints() const { return m_iConversionPoints; }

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
    const bool enabled = IsConversionEnabled();
    if (bEnable) {
        if (enabled) return;
        m_iConversionPoints = 0;
        const Reporting::Event::Type event(0x085098ebu);
        Reporting::Event::Send(event, m_campLocation, m_tribeIndex);
        return;
    } else {
        if (!enabled) return;
        m_iConversionPoints = -1;
        const Reporting::Event::Type event(0xb0c7744cu);
        Reporting::Event::Send(event, m_campLocation, m_tribeIndex);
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
    Utilities::WeightedVector<PlayerTypes, 1> targets;
    if (eForPlayer == PlayerTypes::NO_PLAYER) return targets;
    const auto* player = Player::Manager::GetInstance().GetValidPlayer(eForPlayer);
    if (!player) return targets;
    const auto& diplomacy = player->GetDiplomacy();
    for (const auto& item : m_aInciteTargets)
        if (item.m_Element != eForPlayer && diplomacy.HasMet(item.m_Element))
            targets.push_back(item.m_Element, item.m_iWeight);
    return targets;
}

// Linux XP2 RVA 0x2828950
PlayerTypes Instance::SelectInciteTarget(PlayerTypes eByPlayer) const {
    const auto targets = GetAvailableInciteTargetsForPlayer(eByPlayer);
    const auto first = targets.begin();
    return first == targets.end() ? PlayerTypes::NO_PLAYER : first->m_Element;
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
    const auto* name = Definitions::GetBarbarianTribeNameDefinitions().At(uint(m_tribeName));
    for (const auto* force : name->GetAttackCollection()) {
        if (force && force->IsRaidingForce() == raidingForce) {
            if (int(targetHandicap) == -1) return force;
            if (!force->GetMinDifficultyReference() ||
                int(force->GetMinDifficultyReference()->GetCollectionIndex()) <= int(targetHandicap)) {
                if (!force->GetMaxDifficultyReference() ||
                    int(force->GetMaxDifficultyReference()->GetCollectionIndex()) >= int(targetHandicap)) return force;
            }
        }
    }
    const auto* fallback = Definitions::GetBarbarianTribeNameDefinitions().At(uint(m_tribeName));
    for (const auto* force : fallback->GetTribeTypeReference()->GetAttackCollection()) {
        if (force && force->IsRaidingForce() == raidingForce) {
            if (int(targetHandicap) == -1) return force;
            if (!force->GetMinDifficultyReference() ||
                int(force->GetMinDifficultyReference()->GetCollectionIndex()) <= int(targetHandicap)) {
                if (!force->GetMaxDifficultyReference() ||
                    int(force->GetMaxDifficultyReference()->GetCollectionIndex()) >= int(targetHandicap)) return force;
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

} // namespace GameCore::Barbarian
