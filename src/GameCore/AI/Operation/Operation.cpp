#include "GameCore/Game/GarrisonParameters.inl"
#include "c6elems.hpp"
#include "GameCore/AI/BehaviorTree/DecisionState.hpp"
#include "GameCore/AI/BehaviorTree/NodeDefinition.hpp"
#include "GameCore/AI/Control/Handle.hpp"
#include "GameCore/Barbarian/Instance.hpp"
#include "GameCore/Game/GrievanceLogItem.hpp"
#include "GameCore/Map/Player/Visibility/PlayerTypeCount.hpp"
#include "GameCore/Player/CityWarWeariness.hpp"
#include "GameCore/Player/MessageData.hpp"
#include "GameCore/Unit/Sight/PlotEntry.hpp"
#include "FAutoVariableArithmetic.inl"
#include "GameCore/Player/Instance.inl"
#include "GameCore/Player/Manager.inl"
#include "GameCore/Player/AliveIDs.inl"
#include "GameCore/FreeCities/UrbanDefenses.inl"
#include "GameCore/Player/UrbanDefenses.inl"
#include "GameCore/Player/ComponentID.inl"
#include "GameCore/AI/AiTarget.hpp"
#include "GameCore/AI/BarbarianKnowledge.inl"
#include "FAutoVariableConstructor.inl"
#include "fastdelegate/FastDelegate1.inl"
#include "FAutoVariableDestructor.inl"
#include "FAutoArchiveClassContainer.inl"
#include "GameCore/AI/DistrictDefenses.hpp"
#include "GameCore/IndexList.inl"
#include "GameCore/AI/CityKnowledge.inl"
#include "GameCore/AI/CityKnowledgeOwner.inl"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/DistrictID.hpp"
#include "Types/Vector.inl"
#include "FixedPointT.inl"
#include "ASL/StdLib/Sort.inl"
#include "GameCore/AI/Operation/OperationTargetPoint.inl"
#include "AutoVariableString.hpp"
#include "FAutoArchive.hpp"
#include "FAutoVariableBase.hpp"
#include "GameCore/AI/BehaviorTree/Manager.hpp"
#include "GameCore/AI/BehaviorTree/BehaviorTree.inl"
#include "GameCore/AI/Control/Manager.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/AI/Military.hpp"
#include "GameCore/AI/Operation/OperationEvaluator.hpp"
#include "AutoVariable/Functions.hpp"
#include "Database/IDatabaseConnection1.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/IdList.hpp"
#include "GameCore/AI/Operation/OperationTeamIterators.inl"
#include "GameCore/AI/Operation/TeamDefinition.hpp"
#include "GameCore/AI/Operation/TeamRequirement.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Placement.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Context/Instance.hpp"
#include "GameCore/Definition/TargetType.hpp"
#include "GameCore/Definition/UnitAiType.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Rules/Players/Shared/Instance.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "RecycledIDContainer.hpp"
#include "String/Basic.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "GameCore/InvalidID.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Interfaces/ILogFile1.hpp"
#include "GameCore/Interfaces/ILoggingManager1.hpp"
#include "GameCore/AI/CityKnowledge.inl"
#include "GameCore/Combat/Manager.hpp"
#include "GameCore/Combat/Results.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/City/Placement.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/FreeCities/Instance.hpp"
#include "GameCore/FreeCities/Manager.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Map/UnitContainer.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Unit/CManager.hpp"
#include "GameCore/Unit/WallAttack.inl"
#include "au/GameCore/AI/Operation/Operation.cpp.h"
#include <algorithm>
#include <cstring>

template GameCore::AI::Operation::OperationTeam *
Types::Vector<GameCore::AI::Operation::OperationTeam, Types::LinearAlloc::Default<1, 0>>::begin();

namespace GameCore::AI {
extern AiTargetType TARGET_MY_CITY;
extern AiTargetType TARGET_NAVAL_SUPERIORITY;
extern AiTargetType TARGET_ENEMY_COMBAT_DISTRICT;
extern AiTargetType TARGET_ENEMY_PASSIVE_DISTRICT;
extern AiTargetType TARGET_BARBARIAN_CAMP;
extern AiTargetType TARGET_SETTLE_LOCATION;
extern AiTargetType TARGET_ALLY_SUPPORT;
extern AiTargetType TARGET_SCRIPT_SUPPLIED;
extern AiTargetType TARGET_DISASTER_CAPABLE;
}

namespace GameCore::AI::Operation {

// Linux XP2 RVA 0x214ee60
void Operation::SetIsEmergency(bool emergency) {
    m_isEmergency = emergency;
}

// Linux XP2 RVA 0x214f3a0
void Operation::SetEnemyPlayer(GameCore::PlayerTypes player) {
    m_target.edit().Enemy = player;
}

// Linux XP2 RVA 0x214f3c0
void Operation::ForceReadiness() {
    m_forceReady = true;
}

// Linux XP2 RVA 0x214f610
FAutoArchive & Operation::GetAutoArchive() {
    return m_syncArchive;
}

// Linux XP2 RVA 0x2162060
Operation::~Operation() {
    Uninitialize();
}

// Linux XP2 RVA 0x2162240
void Operation::Uninitialize() {
    m_teams.edit().clear();
    m_knownEnemies.clear();
    m_knownEnemyDistricts.clear();

    if (m_treeManagerId != GameCore::INVALID_ID) {
        m_player->GetBehaviorTreeManager().RemoveTree(m_treeManagerId.get());
        m_treeManagerId = GameCore::INVALID_ID;
        m_treeControlId = GameCore::INVALID_ID;

        auto * log = Context::Globals::GetLogging()->GetLogFile(AI_OPERATION_LOGGING);
        if (!log || Context::Globals::GetGame()->IsUninitializing()) return;

        log->Message("%d, %d, %s, %s",
                     Context::Globals::GetGame()->GetCurrentGameTurn(), m_player->GetID(),
                     m_opDefinition.get().OpName.c_str(), "Operation complete");
    }
}

// Linux XP2 RVA 0x2163cf0
void Operation::LogStatus() const {
    const int gameTurn = Context::Globals::GetGame()->GetCurrentGameTurn();
    const PlayerTypes playerId = m_player->GetID();
    Interfaces::ILogFile1* log = Context::Globals::GetLogging()->GetLogFile(0x52137a3fu);
    if (!log || !log->IsEnabled()) return;
    for (size_t i = 0; i < m_teams.get().size(); ++i)
        m_teams.get()[i].LogStatus(gameTurn, playerId, m_opDefinition.get().OpName.c_str(), static_cast<uint>(i));
}

// Linux XP2 RVA 0x26e6170
void Operation::ForceTargetSwitch() {
    m_forceTargetSwitch = true;
}

// Linux XP2 RVA 0x2702ea0
const GameCore::Player::Instance * Operation::GetOwner() const {
    return m_player;
}

// Linux XP2 RVA 0x2702eb0
void Operation::SetWarReady(bool ready) {
    m_warReady = ready;
}

} // namespace GameCore::AI::Operation

namespace GameCore::AI::Operation {

// Linux XP2 RVA 0x214eef0
GameCore::IDType Operation::GetControlId() const {
    return m_controlId.get();
}

// Linux XP2 RVA 0x208e9d0
const GameCore::AI::AiTargetType Operation::GetTargetType() const {
    return m_target.get().TargetType;
}

// Linux XP2 RVA 0x214f350
Operation::const_iterator Operation::end() const {
    return m_teams.get().end();
}

// Linux XP2 RVA 0x214f340
Operation::const_iterator Operation::begin() const {
    return m_teams.get().begin();
}

// Linux XP2 RVA 0x26d7620
Operation::iterator Operation::begin() {
    return m_teams.edit().begin();
}

// Linux XP2 RVA 0x26d7640
Operation::iterator Operation::end() {
    return m_teams.edit().end();
}

// Linux XP2 RVA 0x2167480
void Operation::SetControlId(GameCore::IDType id) {
    m_controlId = id;
    InitArchive();
}

// Linux XP2 RVA 0x2162f10
bool Operation::IsActive() const {
    if (m_treeControlId != GameCore::INVALID_ID)
        return m_player->GetAiControlManager().Find(m_treeControlId.get());
    return false;
}

// Linux XP2 RVA 0x2162f60
bool Operation::MeetsMinimumRequirements() const {
    bool isReady = true;
    for (const auto & team : m_teams.get())
        isReady &= team.MeetsMinimumRequirements();
    return isReady;
}

// Linux XP2 RVA 0x215dd70
bool Operation::DoesUnitNeedFormation(GameCore::IDType unit, GameCore::IDType & partner,
                                     GameCore::PlotCoord & location) const {
    for (const auto & team : m_teams.get())
        if (team.DoesUnitNeedFormation(unit, partner, location)) return true;
    return false;
}

// Linux XP2 RVA 0x2162fb0
bool Operation::IsReady() const {
    const auto * behaviorTree = m_player->GetBehaviorTreeManager().FindById(m_treeManagerId.get());
    if (m_forceReady.get() || (behaviorTree && !behaviorTree->CanRecruit())) return true;
    bool isReady = true;
    for (const auto & team : m_teams.get())
        isReady &= team.IsReady(m_player, m_isEmergency.get());
    return isReady;
}

// Linux XP2 RVA 0x2163060
bool Operation::IsFullStrength() const {
    const auto * behaviorTree = m_player->GetBehaviorTreeManager().FindById(m_treeManagerId.get());
    bool isReady = true;
    if (m_forceReady.get() || (behaviorTree && !behaviorTree->CanRecruit())) return isReady;
    for (const auto & team : m_teams.get())
        isReady &= team.IsFullStrengfth(m_player, false);
    return isReady;
}

// Linux XP2 RVA 0x2164160
void Operation::RemoveUnit(GameCore::Unit::Instance * unit) {
    unit->SetAiController(GameCore::INVALID_ID);
    for (auto team : m_teams.edit())
        team.RemoveUnit(unit->GetID());
}

// Linux XP2 RVA 0x2163380
void Operation::SetBackupTarget(const OperationEvaluator & evaluator) {
    if (evaluator.IsValid()) {
        m_backupTarget.edit().Enemy = evaluator.GetEnemy();
        m_backupTarget.edit().Location = evaluator.GetTarget();
        m_backupTarget.edit().Rally = evaluator.GetRally();
        m_backupTarget.edit().TargetType = evaluator.GetOp()->TargetType;
    }
    if (IsTargetValid(true))
        m_blockedTurns = 0;
    else
        ++m_blockedTurns;
}

// Linux XP2 RVA 0x2164060
bool Operation::AssignToTeam(GameCore::Unit::Instance * unit, uint teamNumber) {
    if (m_treeControlId != GameCore::INVALID_ID && teamNumber < m_teams.get().size()) {
        bool alreadyInOp = false;
        if (teamNumber == 0) {
            for (const auto & team : m_teams.get()) {
                if (team.HasUnit(unit)) {
                    alreadyInOp = true;
                    break;
                }
            }
        }
        if (alreadyInOp) return true;
        unit->SetAiController(m_treeControlId.get());
        m_teams.edit()[teamNumber].AssignToTeam(unit);
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x215dec0
void Operation::InitializeTeamDefs() {
    m_teams.edit().clear();
    m_teams.edit().reserve(static_cast<unsigned>(m_opDefinition.get().Teams.size()));
    auto & conditionFunctions = Context::Globals::GetGame()->GetGlobalAi().GetOperationsSupport();
    for (uint i = 0; i < m_opDefinition.get().Teams.size(); ++i) {
        const auto & teamDef = m_opDefinition.get().Teams[i];
        if (teamDef.ConditionHash != UINT32_MAX && !conditionFunctions.MeetsCondition(teamDef.ConditionHash, this)) continue;
        m_teams.edit().emplace_back().Initialize(m_player, m_opDefinition.get().Teams[i]);
    }
}

// Linux XP2 RVA 0x21630f0
bool Operation::IsFinished() const {
    const auto & knowledge = m_player->GetTargets().GetKnowledgeBase();
    if (m_target.get().TargetType == TARGET_BARBARIAN_CAMP) {
        for (const auto & camp : knowledge.GetKnownBarbCamps())
            if (camp.GetLocation() == m_target.get().Location) return false;
        return true;
    }
    if (m_target.get().TargetType == TARGET_ENEMY_COMBAT_DISTRICT ||
        m_target.get().TargetType == TARGET_ENEMY_PASSIVE_DISTRICT) {
        for (const auto & city : knowledge.GetKnownCities())
            if (city.GetLocation() == m_target.get().Location) return false;
        return true;
    }
    if (m_target.get().TargetType == TARGET_MY_CITY ||
        m_target.get().TargetType == TARGET_SETTLE_LOCATION) return false;
    return true;
}

// Linux XP2 RVA 0x2163230
void Operation::SwitchToBackupTarget() {
    if (!m_backupTarget.get().Location.IsValid()) return;
    const GameCore::PlayerTypes enemy = m_target.get().Enemy;
    m_target = m_backupTarget.get();
    m_target.edit().Enemy = enemy;
    if (m_target.get().TargetType == TARGET_ENEMY_COMBAT_DISTRICT ||
        m_target.get().TargetType == TARGET_ENEMY_PASSIVE_DISTRICT) {
        const auto * map = Context::Globals::GetMap();
        const auto * plot = map->GetPlot(m_backupTarget.get().Location);
        m_target.edit().TargetId = plot->GetCityAttributes().GetDistrict();
    }
    for (auto & team : m_teams.edit()) {
        team.SetTargetPoint(m_target.get().Location);
        if (m_target.get().Rally.IsValid()) team.SetRallyPoint(m_target.get().Rally);
    }
    m_forceTargetSwitch = false;
}

// XP2 helper 0x2165720, called at 0x2163f73, writes the sorted difference over its first input.
// Merge forward since std::set_difference requires disjoint output.
template<class T, class Less>
static T** RemoveRecruitedUnits(T** possible, T** possibleEnd,
                                T** desired, T** desiredEnd, T** remaining, Less less) {
    while (possible != possibleEnd) {
        if (desired == desiredEnd) {
            const auto count = possibleEnd - possible;
            if (count) std::memmove(remaining, possible, count * sizeof(*possible));
            return remaining + count;
        }
        if (less(*possible, *desired)) {
            *remaining = *possible;
            ++remaining;
            ++possible;
        } else {
            if (!less(*desired, *possible)) ++possible;
            ++desired;
        }
    }
    return remaining;
}

// Linux XP2 RVA 0x2163db0
bool Operation::ChooseForRecruiting(
    ::Types::Vector<GameCore::Unit::Instance *, ::Types::LinearAlloc::Default<1, 0> > & possibleUnits,
    bool ongoingRecruitment, int range) {
    const auto * enemy = m_target.get().Enemy == static_cast<GameCore::PlayerTypes>(-1)
        ? nullptr : &GameCore::Player::Manager::GetInstance().GetPlayer(m_target.get().Enemy);
    ::Types::Vector<GameCore::Unit::Instance *, ::Types::LinearAlloc::Default<1, 0> > desiredUnits(possibleUnits);
    ::Types::Vector<GameCore::Unit::Instance *, ::Types::LinearAlloc::Default<1, 0> > allDesiredUnits;
    allDesiredUnits.reserve(possibleUnits.size());
    ASL::StdLib::Sort::sort(possibleUnits.begin(), possibleUnits.end(),
        [](const GameCore::Unit::Instance * left, const GameCore::Unit::Instance * right) {
            return left->GetID() < right->GetID();
        });
    for (auto & team : m_teams.edit()) {
        team.ChooseForRecruiting(desiredUnits, GameCore::FixedPoint{m_targetStrength.get()}, enemy,
                                 ongoingRecruitment, range, m_opDefinition.get().OpName);
        ASL::StdLib::Sort::sort(desiredUnits.begin(), desiredUnits.end(),
            [](const GameCore::Unit::Instance * left, const GameCore::Unit::Instance * right) {
                return left->GetID() < right->GetID();
            });
        std::copy(desiredUnits.begin(), desiredUnits.end(), std::back_inserter(allDesiredUnits));
        possibleUnits.erase(RemoveRecruitedUnits(
            possibleUnits.begin(), possibleUnits.end(), desiredUnits.begin(), desiredUnits.end(),
            possibleUnits.begin(), [](const GameCore::Unit::Instance * left, const GameCore::Unit::Instance * right) {
                const auto leftId = left->GetID();
                return leftId < right->GetID();
            }), possibleUnits.end());
        desiredUnits = possibleUnits;
    }
    possibleUnits = allDesiredUnits;
    return possibleUnits.size() != 0;
}

// Linux XP2 RVA 0x2162370
bool Operation::Initialize(GameCore::Player::Instance * player, GameCore::IDType id,
                           const OperationDef & definition, GameCore::PlayerTypes enemy,
                           const GameCore::PlotCoord & target, const GameCore::PlotCoord & rally) {
    if (player->IsHuman()) return false;
    m_player = player;
    m_blockedTurns = 0;
    SetControlId(id);
    const auto * map = Context::Globals::GetMap();
    m_teams.edit().clear();
    auto * log = Context::Globals::GetLogging()->GetLogFile(AI_OPERATION_LOGGING);
    m_opDefinition = definition;
    m_target.edit().Enemy = enemy;
    m_target.edit().TargetType = definition.TargetType;
    if (target.IsValid() && (m_target.get().TargetType == TARGET_ENEMY_COMBAT_DISTRICT ||
                             m_target.get().TargetType == TARGET_ENEMY_PASSIVE_DISTRICT)) {
        m_target.edit().TargetId = map->GetPlot(target)->GetCityAttributes().GetDistrict();
    }
    m_target.edit().Location = target;
    InitializeTeamDefs();
    SetTargetAndRallyPoints(target, rally);
    if (definition.BehaviorTreeName.GetLength() != 0) {
        auto & manager = m_player->GetBehaviorTreeManager();
        GameCore::AI::BehaviorTree::BehaviorTree * tree;
        {
            const ::String::Basic ownerName("Operation");
            tree = manager.CreateOneUseBehaviorTree(definition.BehaviorTreeName, ownerName);
        }
        if (tree) {
            tree->AddToAiControl(*m_player, definition.Priority);
            tree->AssignOperation(this);
            m_treeControlId = tree->GetControlId();
            m_treeManagerId = tree->GetTreeId();
        }
    }
    UpdateEnemyInfo();
    UpdateUnits(true, true);
    if (log) {
        log->Message("%d, %d, %s, %s",
                     Context::Globals::GetGame()->GetCurrentGameTurn(), m_player->GetID(),
                     definition.OpName.c_str(), "Started");
    }
    return true;
}

// Linux XP2 RVA 0x215d620
bool Operation::MatchUnitsForFormation(int teamIndex, uint combatTag, uint civilianTag,
                                       uint supportTag, uint navalTag) {
    const auto & aiTypes = GameCore::Definitions::GetUnitAiTypeDefinitions();
    GameCore::UnitAITypes combatType = static_cast<GameCore::UnitAITypes>(-1);
    if (combatTag != UINT32_MAX) {
        const auto aiTypeRef = std::find_if(aiTypes.begin(), aiTypes.end(), [&combatTag](
            const GameCore::Definition::UnitAiType * const & type) {
            return type->GetAiTypeHash() == combatTag;
        });
        if (aiTypeRef != aiTypes.end()) combatType = GameCore::UnitAITypes((*aiTypeRef)->GetCollectionIndex());
    }
    GameCore::UnitAITypes civilianType = static_cast<GameCore::UnitAITypes>(-1);
    if (civilianTag != UINT32_MAX) {
        const auto aiTypeRef = std::find_if(aiTypes.begin(), aiTypes.end(), [&civilianTag](
            const GameCore::Definition::UnitAiType * const & type) {
            return type->GetAiTypeHash() == civilianTag;
        });
        if (aiTypeRef != aiTypes.end()) civilianType = GameCore::UnitAITypes((*aiTypeRef)->GetCollectionIndex());
    }
    GameCore::UnitAITypes supportType = static_cast<GameCore::UnitAITypes>(-1);
    if (supportTag != UINT32_MAX) {
        const auto aiTypeRef = std::find_if(aiTypes.begin(), aiTypes.end(), [&supportTag](
            const GameCore::Definition::UnitAiType * const & type) {
            return type->GetAiTypeHash() == supportTag;
        });
        if (aiTypeRef != aiTypes.end()) supportType = GameCore::UnitAITypes((*aiTypeRef)->GetCollectionIndex());
    }
    GameCore::UnitAITypes navalType = static_cast<GameCore::UnitAITypes>(-1);
    if (navalTag != UINT32_MAX) {
        const auto aiTypeRef = std::find_if(aiTypes.begin(), aiTypes.end(), [&navalTag](
            const GameCore::Definition::UnitAiType * const & type) {
            return type->GetAiTypeHash() == navalTag;
        });
        if (aiTypeRef != aiTypes.end()) navalType = GameCore::UnitAITypes((*aiTypeRef)->GetCollectionIndex());
    }
    bool completeThisTurn = true;
    if (teamIndex < 0) {
        for (auto & team : m_teams.edit())
            completeThisTurn &= team.MatchUnitsForFormation(combatType, civilianType, supportType, navalType);
    } else if (teamIndex < static_cast<int>(m_teams.get().size())) {
        completeThisTurn = m_teams.edit()[teamIndex].MatchUnitsForFormation(
            combatType, civilianType, supportType, navalType);
    }
    return completeThisTurn;
}

// Linux XP2 RVA 0x2163470
bool Operation::IsTargetValid(bool checkForBlocked) const {
    if (m_target.get().TargetType == TARGET_ENEMY_COMBAT_DISTRICT) {
        auto * district = GameCore::City::CManager::EditDistrict(m_target.get().TargetId);
        if (!district) return false;
        const GameCore::Player::ComponentID cityId = district->GetCity()->GetComponentID();
        const auto & knowledge = m_player->GetTargets().GetKnowledgeBase();
        for (const auto & knownCity : knowledge.GetKnownCities()) {
            if (!(knownCity.GetId() == cityId)) continue;
            if (knownCity.GetNumDefenses() <= knownCity.GetNumDefensiveDistricts()) return true;
            if (m_opDefinition.get().TargetParameter == 1) return true;
            const int damageCutoff = Context::Globals::GetParameters()->COMBAT_HEAL_CITY_GARRISON();
            int numAtHalfDamage = 0;
            int totalDamageToWalls = 0;
            int totalDamageToGarrison = 0;
            GameCore::Combat::Results simulatedAttack;
            simulatedAttack.SetDistrict(GameCore::Combat::MEMBER_DEFENDER, district);
            const auto owner = district->GetOwner();
            [[maybe_unused]] const auto & enemyCities = Context::Globals::GetPlayer(owner).GetCities();
            bool hasUrbanDefenses = false;
            if (owner != static_cast<GameCore::PlayerTypes>(-1)) {
                const auto & enemyPlayer = Context::Globals::GetPlayer(owner);
                if (enemyPlayer.IsFreeCities()) {
                    if (district->IsDefensible()) {
                        const auto * city = district->GetCity();
                        const auto & manager = GameCore::FreeCities::Manager::Get();
                        const auto * freeCity = manager.GetFreeCityAt(city->GetLocation());
                        if (freeCity) hasUrbanDefenses = freeCity->GetUrbanDefenses() > 0;
                    }
                } else {
                    hasUrbanDefenses = enemyPlayer.GetCities().GetCityUrbanDefenses() > 0;
                }
            }
            for (const auto & team : m_teams.get()) {
                for (const auto & unitId : team) {
                    auto * unit = m_player->GetUnits().Find(unitId);
                    if (!unit || unit->IsDelayedDeath()) continue;
                    if (!hasUrbanDefenses &&
                        (unit->GetCombatModifiers().IsBypassWalls() ||
                         unit->GetCombatModifiers().IsEnableWallAttack() ||
                         unit->HasAnyBypassWallsPromotionClass() ||
                         unit->HasAnyEnableWallAttackPromotionClass())) return true;
                    simulatedAttack.SetUnit(GameCore::Combat::MEMBER_ATTACKER, unit);
                    GameCore::Combat::Manager::SetCombatTypeFromMembers(&simulatedAttack);
                    GameCore::Combat::Manager::AddSupportMembers(&simulatedAttack, 0x40);
                    GameCore::Combat::Manager::GenerateCombatResults(&simulatedAttack, true, true);
                    const int damageToGarrison = simulatedAttack.GetDamageTo(GameCore::Combat::MEMBER_DEFENDER);
                    const int damageToWalls = simulatedAttack.GetDefenseDamageTo(GameCore::Combat::MEMBER_DEFENDER);
                    if (damageToGarrison >= damageCutoff || damageToWalls >= damageCutoff) return true;
                    totalDamageToGarrison += damageToGarrison;
                    totalDamageToWalls += damageToWalls;
                    if (damageToGarrison >= (damageCutoff >> 1) || damageToWalls >= (damageCutoff >> 1)) {
                        if (++numAtHalfDamage > 1) return true;
                    } else if (totalDamageToWalls > damageCutoff * 2 || totalDamageToGarrison > damageCutoff) {
                        return true;
                    }
                }
            }
            return false;
        }
        return false;
    } else if (m_target.get().TargetType == TARGET_ALLY_SUPPORT) {
        if (!m_target.get().Location.IsValid()) return false;
        const int searchDistance = 6;
        const auto & knowledge = m_player->GetTargets().GetKnowledgeBase();
        GameCore::AI::CivKnowledge::ArmyInfo army;
        if (knowledge.GetArmyAt(m_target.get().Enemy, m_target.get().Location, searchDistance, army, 10, 2, false) <= 0)
            return false;
        if (m_player->GetDiplomacy().HasAllied(m_target.get().Enemy)) {
            for (const auto & other : GameCore::Player::Manager::GetInstance().GetAliveMajorIDs()) {
                if (m_player->GetDiplomacy().IsAtWarWith(other) &&
                    knowledge.GetArmyAt(other, m_target.get().Location, searchDistance, army, 10, 2, false) > 0) return true;
            }
        } else if (m_player->GetDiplomacy().IsFightingAnyJointWarWith(m_target.get().Enemy)) {
            const auto target = GameCore::Game::DiplomaticRelations::Get().GetJointWarTarget(
                m_player->GetID(), m_target.get().Enemy);
            if (knowledge.GetArmyAt(target, m_target.get().Location, searchDistance, army, 10, 2, false) > 0) return true;
        }
        return false;
    } else if (m_target.get().TargetType == TARGET_SETTLE_LOCATION) {
        const auto & visibility = Context::Globals::GetPlayerVisibility(m_player->GetID());
        if (!m_target.get().Location.IsValid()) return false;
        const auto * plot = Context::Globals::GetMap()->GetPlot(m_target.get().Location);
        if (plot) {
            if (!GameCore::City::Placement::IsValidFoundLocation(m_player->GetID(), plot->GetLocation())) return false;
        }
        if (visibility.IsVisible(m_target.get().Location) && plot) {
            const auto & mapUnits = Context::Globals::GetMap()->GetUnits();
            const int blockedTurnsForInvalid = 2;
            if (mapUnits.GetUnitCount(m_target.get().Location) > 0) {
                for (const auto unitId : mapUnits.GetUnits(m_target.get().Location, uint{0})) {
                    const auto * unit = GameCore::Unit::CManager::GetUnit(unitId);
                    if (m_player->GetID() != unit->GetOwner() && !m_player->IsAtWarWith(unit->GetOwner())) {
                        if (m_blockedTurns.get() > blockedTurnsForInvalid || checkForBlocked) return false;
                        break;
                    }
                }
            }
        }
        return true;
    } else if (m_target.get().TargetType == TARGET_BARBARIAN_CAMP) {
        for (const auto & camp : m_player->GetTargets().GetKnowledgeBase().GetKnownBarbCamps())
            if (camp.GetLocation() == m_target.get().Location) return true;
        return false;
    }
    if (m_target.get().TargetType == TARGET_SCRIPT_SUPPLIED ||
        m_target.get().TargetType == TARGET_DISASTER_CAPABLE) return true;
    return false;
}

} // namespace GameCore::AI::Operation

// Linux XP2 RVA 0x214f330
bool GameCore::AI::Operation::Operation::IsWarReady() const { return m_warReady.get(); }

// Linux XP2 RVA 0x2702c30
bool GameCore::AI::Operation::Operation::IsEmergencyOperation() const { return m_isEmergency.get(); }

// Linux XP2 RVA 0x214ef60
const GameCore::AI::Operation::OperationDef & GameCore::AI::Operation::Operation::GetOpDef() const { return m_opDefinition.get(); }

// Linux XP2 RVA 0x214ee50
int GameCore::AI::Operation::Operation::GetCombatStrength() const { return m_opStrength.get(); }

// Linux XP2 RVA 0x2702cf0
int GameCore::AI::Operation::Operation::GetTargetStrength() const { return m_targetStrength.get(); }

namespace GameCore::AI::Operation {

// Linux XP2 RVA 0x215c8c0
void Operation::InitArchive() {
    const Player::ComponentID key{m_player ? m_player->GetID() : PlayerTypes::NO_PLAYER, m_controlId.get(), Player::ComponentID::AI_OPERATION};
    m_syncArchive.SetID(key.GetBits());
}

// Linux XP2 RVA 0x215d5b0
GameCore::UnitTypes Operation::GetNeededUnit() const {
    for (const auto & team : m_teams.get()) {
        const GameCore::UnitTypes neededUnit = team.GetNeededUnit();
        if (neededUnit != static_cast<GameCore::UnitTypes>(-1)) return neededUnit;
    }
    return static_cast<GameCore::UnitTypes>(-1);
}

// Linux XP2 RVA 0x2702c80
bool Operation::HasBackupTarget() const {
    return m_backupTarget.get().Location.IsValid() && m_backupTarget.get().TargetType == m_target.get().TargetType;
}

// Linux XP2 RVA 0x2163c80
void Operation::ClearBackupTarget() {
    m_backupTarget.edit().Enemy = static_cast<PlayerTypes>(-1);
    m_backupTarget.edit().Location = PlotCoord{};
    m_backupTarget.edit().Rally = PlotCoord{};
    m_backupTarget.edit().TargetType = static_cast<AiTargetType>(-1);
}

// Linux XP2 RVA 0x2162610
void Operation::SetTargetAndRallyPoints(const GameCore::PlotCoord & target, const GameCore::PlotCoord & rally) {
    m_target.edit().Location = target;
    m_rallyPoint = rally;
    for (auto& team : m_teams.edit()) {
        team.SetRallyPoint(m_rallyPoint.get());
        team.SetTargetPoint(m_target.get().Location);
    }
}

} // namespace GameCore::AI::Operation


namespace GameCore::AI::Operation {

// Linux XP2 RVA 0x215d1d0
void Operation::FillInList(GameCore::AI::Operation::OperationDefList & list) {
    auto * connection = Context::Globals::GetContext()->GetGameplayDatabase();
    std::unique_ptr<Database::IDatabaseQuery1> teams(connection->Query(
        "SELECT TEAM.TeamName, TEAM.MinUnits, TEAM.MaxUnits, TEAM.InitialStrengthAdvantage, "
        "TEAM.OngoingStrengthAdvantage, Team.SafeRallyPoint, TEAM.Condition "
        "FROM AiOperationTeams TEAM WHERE TEAM.OperationName = ?", -1));
    std::unique_ptr<Database::IDatabaseQuery1> requirements(connection->Query(
        "SELECT REQ.AiType, REQ.MinNumber, REQ.MaxNumber, REQ.MinPercentage, REQ.MaxPercentage, "
        "REQ.ReconsiderWhilePreparing, REQ.AiTypeDependence FROM OpTeamRequirements REQ WHERE REQ.TeamName = ?", -1));
    if (!teams || !requirements) return;

    for (auto & definition : list) {
        definition.Teams.clear();
        teams->BindText(1, definition.OpName.c_str(), -1);
        while (teams->Step()) {
            definition.Teams.push_back();
            auto & team = definition.Teams.back();
            team.MinUnits = teams->GetInt(1);
            team.MaxUnits = teams->GetInt(2);
            team.StrengthAdvantage = static_cast<float>(teams->GetReal(3));
            team.OngoingStrengthAdvantage = static_cast<float>(teams->GetReal(4));
            team.SafeRallyPoint = teams->GetBool(5);
            team.ConditionHash = teams->GetText(6)
                ? Utilities::MakeHash(teams->GetText(6)) : UINT32_MAX;
            team.Requirements.clear();

            requirements->BindText(1, teams->GetText(0), -1);
            while (requirements->Step()) {
                team.Requirements.push_back();
                auto & requirement = team.Requirements.back();
                requirement.UnitTagHash = static_cast<int>(Utilities::MakeHash(requirements->GetText(0)));
                requirement.UnitRequirementHash = requirements->GetText(6)
                    ? static_cast<int>(Utilities::MakeHash(requirements->GetText(6))) : -1;
                if (requirements->ColumnType(1) != Database::ColumnTypes::COLTYPE_NULL)
                    requirement.MinUnits = requirements->GetInt(1);
                if (requirements->ColumnType(2) != Database::ColumnTypes::COLTYPE_NULL)
                    requirement.MaxUnits = requirements->GetInt(2);
                requirement.MinPercentage = static_cast<float>(requirements->GetReal(3));
                requirement.MaxPercentage = static_cast<float>(requirements->GetReal(4));
                requirement.ReconsiderUntilReady = requirements->GetBool(5);
            }
            requirements->Reset();
        }
        teams->Reset();
    }
}

// Linux XP2 RVA 0x215de60
void Operation::SyncTeamDefs(FAutoVariableBase * teams) {
    const unsigned long long ownerId = teams->GetOwnerID();
    const GameCore::Player::ComponentID componentId(ownerId);
    const GameCore::PlayerTypes owningPlayer = componentId.GetPlayer();
    auto & militaryAi = GameCore::Player::Manager::GetInstance()
        .GetPlayer(owningPlayer).GetMilitaryAI();
    GameCore::AI::Operation::Operation * operation =
        militaryAi.EditOperation(componentId.GetID());
    operation->InitializeTeamDefs();
}

// Linux XP2 RVA 0x21626b0
void Operation::UpdateEnemyInfo() {
    if (m_forceTargetSwitch.get() && m_backupTarget.get().Location.IsValid()) {
        SwitchToBackupTarget();
        m_forceTargetSwitch = false;
    }

    const int rangeOfConcern = 3;
    const auto & knowledge = m_player->GetTargets().GetKnowledgeBase();
    const auto * map = Context::Globals::GetMap();
    m_knownEnemyDistricts.clear();
    m_targetStrength = 0;
    int enemyTargetStrength = 0;
    m_knownEnemies.clear();
    GameCore::AI::CivKnowledge::ArmyInfo tempEnemies;
    for (const auto & playerId : GameCore::Player::Manager::GetInstance().GetAliveIDs()) {
        if (playerId == m_target.get().Enemy ||
            (m_target.get().Enemy == static_cast<GameCore::PlayerTypes>(-1) && m_player->IsAtWarWith(playerId))) {
            if (playerId == m_target.get().Enemy) {
                enemyTargetStrength = knowledge.GetArmyAt(
                    playerId, m_target.get().Location, rangeOfConcern, tempEnemies, 0, 2, false);
                m_targetStrength += enemyTargetStrength;
            } else {
                m_targetStrength += knowledge.GetArmyAt(
                    playerId, m_target.get().Location, rangeOfConcern, tempEnemies, 0, 2, false);
            }

            for (uint i = 0; i < knowledge.NumKnownCities(); ++i) {
                const auto & city = knowledge.GetKnownCity(i);
                if (city.OwnedBy(playerId) &&
                    map->GetPlotDistance(city.GetLocation(), m_target.get().Location) <= rangeOfConcern)
                    m_knownEnemyDistricts.push_back(city);
            }

            for (const auto & unitInfo : tempEnemies) {
                bool addedOn = false;
                for (auto & fullUnitInfo : m_knownEnemies) {
                    if (fullUnitInfo.UnitType == unitInfo.UnitType) {
                        fullUnitInfo.Num += unitInfo.Num;
                        addedOn = true;
                        break;
                    }
                }
                if (!addedOn) m_knownEnemies.push_back(unitInfo);
            }
        }
    }

    bool isAttackingCity = m_target.get().Enemy != static_cast<GameCore::PlayerTypes>(-1) &&
        !GameCore::Player::Manager::GetInstance().IsMajor(m_target.get().Enemy);

    for (auto & cityInfo : m_knownEnemyDistricts) {
        m_targetStrength.edit() += cityInfo.GetDefense(false);
        if (cityInfo.GetDefense(false) > 0 && !isAttackingCity) {
            if (enemyTargetStrength < GameCore::Player::Manager::GetInstance()
                    .GetPlayer(cityInfo.GetId().GetOwner())
                    .GetStats().GetMaxMeleeStrengthTrained()) {
                m_targetStrength += GameCore::Player::Manager::GetInstance()
                    .GetPlayer(cityInfo.GetId().GetOwner())
                    .GetStats().GetMaxMeleeStrengthTrained() - enemyTargetStrength;
            }
            isAttackingCity = true;
        }
    }
}

// Linux XP2 RVA 0x2162b20
void Operation::UpdateUnits(bool lockTeamUnits, bool clearNewUnits) {
    m_opStrength = 0;
    if (GetOpDef().TargetType == TARGET_NAVAL_SUPERIORITY) {
        if (auto * tree =
                m_player->GetBehaviorTreeManager().FindById(m_treeManagerId.get())) {
            const GameCore::EraTypes gameEra = m_player->GetEra();
            if (gameEra != static_cast<GameCore::EraTypes>(-1)) {
                tree->SetPresentValue(FixedPointT<8>(
                    GameCore::Definitions::GetEraDefinitions()
                        .At(static_cast<uint>(gameEra))->GetChronologyIndex() * 100));
            }
        }
    }

    GameCore::IdList myUnits;
    m_player->GetAiControlManager().GetMyUnits(m_treeControlId.get(), myUnits);
    bool addedNewUnit = false;
    for (auto & ownedUnit : myUnits) {
        bool hasUnitOnTeam = false;
        for (const auto & team : m_teams.get()) {
            if (std::find(team.begin(), team.end(), ownedUnit) != team.end())
                hasUnitOnTeam = true;
        }
        if (!hasUnitOnTeam) {
            auto * unit = m_player->GetUnits().Find(ownedUnit);
            if (unit && !unit->IsDelayedDeath()) {
                addedNewUnit = true;
                m_teams.edit()[0].AssignToTeam(unit);
            }
        }
    }

    for (auto & team : m_teams.edit()) {
        auto * const enemy = m_target.get().Enemy == static_cast<GameCore::PlayerTypes>(-1)
            ? nullptr
            : &GameCore::Player::Manager::GetInstance().GetPlayer(m_target.get().Enemy);
        m_opStrength += team.UpdateUnits(
            m_treeControlId.get(), FixedPointT<8>(m_targetStrength.get()), enemy,
            lockTeamUnits, clearNewUnits && !addedNewUnit);
        if (m_opDefinition.get().UpdateTeamPoints) team.UpdateMovePoints();
    }

    m_currentCombatStrength = 0;
    for (auto & team : m_teams.edit()) {
        m_currentCombatStrength += team.FindBattleLinesAgainst(
            m_target.get().Enemy, m_opDefinition.get().OpName.c_str());
    }
}

// Linux XP2 RVA 0x21618e0
Operation::Operation()
    : m_syncArchive(*this, "AI::Operation", AutoVariable::GetSyncManager()),
      m_player(nullptr),
      m_opDefinition("m_opDefinition", m_syncArchive),
      m_controlId("m_controlId", m_syncArchive, GameCore::INVALID_ID, false),
      m_teams("m_teams", m_syncArchive),
      m_target("m_target", m_syncArchive),
      m_rallyPoint("m_rallyPoint", m_syncArchive),
      m_blockedTurns("m_blockedTurns", m_syncArchive, 0, false),
      m_backupTarget("m_backupTarget", m_syncArchive),
      m_forceTargetSwitch("m_forceTargetSwitch", m_syncArchive, false, false),
      m_opStrength("m_opStrength", m_syncArchive, 0, false),
      m_targetStrength("m_targetStrength", m_syncArchive, 0, false),
      m_currentCombatStrength("m_currentCombatStrength", m_syncArchive, 0, false),
      m_forceReady("m_forceReady", m_syncArchive, false, false),
      m_warReady("m_warReady", m_syncArchive, false, false),
      m_isEmergency("m_isEmergency", m_syncArchive, false, false),
      m_treeControlId("m_treeControlId", m_syncArchive, GameCore::INVALID_ID, false),
      m_treeManagerId("m_treeManagerId", m_syncArchive, GameCore::INVALID_ID, false) {
    m_teams.SetDeltaDesyncCallback(
        fastdelegate::FastDelegate1<FAutoVariableBase *, void>(&Operation::SyncTeamDefs));
    Context::Globals::GetLogging()->SetLogFileName(
        AI_OPERATION_LOGGING, L"AI_Operation.csv", 0,
        "Game Turn, Player, Operation, Notes, Team, Team Notes, Team Members, Terrain");
    Context::Globals::GetLogging()->SetTypeEnabled(
        AI_OPERATION_LOGGING, Context::Globals::GetLogging()->IsEnabled(0x10b39140));
}

} // namespace GameCore::AI::Operation
