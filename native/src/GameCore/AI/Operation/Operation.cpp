#include "GameCore/Player/ComponentID.inl"
#include "GameCore/AI/AiTarget.hpp"
#include "GameCore/AI/BarbarianKnowledge.inl"
#include "FAutoVariableDestructor.inl"
#include "FAutoArchiveClassContainer.inl"
#include "GameCore/AI/DistrictDefenses.hpp"
#include "GameCore/IndexList.inl"
#include "GameCore/AI/CityKnowledge.inl"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/DistrictID.hpp"
#include "Types/Vector.inl"
#include "FAutoVariableAccess.inl"
#include "ASL/StdLib/Sort.inl"
#include "GameCore/AI/Operation/Operation.hpp"
#include "AutoVariableString.hpp"
#include "FAutoArchive.hpp"
#include "FAutoVariableBase.hpp"
#include "GameCore/AI/BehaviorTree/Manager.hpp"
#include "GameCore/AI/BehaviorTree/BehaviorTree.hpp"
#include "GameCore/AI/Control/Manager.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/AI/Military.hpp"
#include "GameCore/AI/Operation/OperationEvaluator.hpp"
#include "GameCore/AI/Operation/OperationTeam.hpp"
#include "GameCore/AI/Operation/TeamDefinition.hpp"
#include "GameCore/AI/Operation/TeamRequirement.hpp"
#include "GameCore/AI/Operation/OperationsListReader.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Placement.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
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
#include "GameCore/Unit/CombatModifiers.hpp"
#include <algorithm>

namespace GameCore::AI {
extern AiTargetType TARGET_MY_CITY;
extern AiTargetType TARGET_ENEMY_COMBAT_DISTRICT;
extern AiTargetType TARGET_ENEMY_PASSIVE_DISTRICT;
extern AiTargetType TARGET_BARBARIAN_CAMP;
extern AiTargetType TARGET_SETTLE_LOCATION;
extern AiTargetType TARGET_ALLY_SUPPORT;
extern AiTargetType TARGET_SCRIPT_SUPPLIED;
extern AiTargetType TARGET_DISASTER_CAPABLE;
}

namespace GameCore::Utilities {
template<class T, class Reader>
int ModifySortedList(T &, const char *);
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

// Linux XP2 RVA 0x208e9c0
const GameCore::PlayerTypes Operation::GetEnemyPlayer() const {
    return m_target.get().Enemy;
}

// Linux XP2 RVA 0x214eef0
GameCore::IDType Operation::GetControlId() const {
    return m_controlId.get();
}

// Linux XP2 RVA 0x208e9d0
const GameCore::AI::AiTargetType Operation::GetTargetType() const {
    return m_target.get().TargetType;
}

// Linux XP2 RVA 0x1fcceb0
GameCore::IDType Operation::GetTreeManagerId() const {
    return m_treeManagerId.get();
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

// Linux XP2 RVA 0x215d580
int Operation::ModifyDefinitionList(const char * listName, OperationDefList & list) {
    const int count = Utilities::ModifySortedList<OperationDefList, OperationsListReader>(list, listName);
    FillInList(list);
    return count;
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
    const auto & definitions = m_opDefinition.get().Teams;
    m_teams.edit().reserve(static_cast<unsigned>(definitions.size()));
    auto & conditionFunctions = Context::Globals::GetGame()->GetGlobalAi().GetOperationsSupport();
    for (uint i = 0; i < definitions.size(); ++i) {
        const auto conditionHash = definitions[i].ConditionHash;
        if (conditionHash != UINT32_MAX && !conditionFunctions.MeetsCondition(conditionHash, this)) continue;
        m_teams.edit().emplace_back().Initialize(m_player, definitions[i]);
    }
}

// Linux XP2 RVA 0x21630f0
bool Operation::IsFinished() const {
    const auto & knowledge = m_player->GetTargets().GetKnowledgeBase();
    const auto type = m_target.get().TargetType;
    if (type == TARGET_BARBARIAN_CAMP) {
        for (const auto & camp : knowledge.GetKnownBarbCamps())
            if (camp.GetLocation() == m_target.get().Location) return false;
        return true;
    }
    if (type == TARGET_ENEMY_COMBAT_DISTRICT || type == TARGET_ENEMY_PASSIVE_DISTRICT) {
        for (const auto & city : knowledge.GetKnownCities())
            if (city.GetLocation() == m_target.get().Location) return false;
        return true;
    }
    if (type == TARGET_MY_CITY) return false;
    if (type == TARGET_SETTLE_LOCATION) return false;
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

// Linux XP2 RVA 0x2163db0
bool Operation::ChooseForRecruiting(
    ::Types::Vector<GameCore::Unit::Instance *, ::Types::LinearAlloc::Default<1, 0> > & possibleUnits,
    bool ongoingRecruitment, int range) {
    const auto * enemy = m_target.get().Enemy == GameCore::PlayerTypes{-1}
        ? nullptr : &GameCore::Player::Manager::GetInstance().GetPlayer(m_target.get().Enemy);
    ::Types::Vector<GameCore::Unit::Instance *, ::Types::LinearAlloc::Default<1, 0> > desiredUnits(possibleUnits);
    ::Types::Vector<GameCore::Unit::Instance *, ::Types::LinearAlloc::Default<1, 0> > allDesiredUnits;
    allDesiredUnits.reserve(possibleUnits.size());
    ASL::StdLib::Sort::sort(possibleUnits.begin(), possibleUnits.end(),
        [](GameCore::Unit::Instance * const & left, GameCore::Unit::Instance * const & right) {
            return left->GetID() < right->GetID();
        });
    for (auto & team : m_teams.edit()) {
        team.ChooseForRecruiting(desiredUnits, GameCore::FixedPoint{m_targetStrength.get()}, enemy,
                                 ongoingRecruitment, range, m_opDefinition.get().OpName);
        ASL::StdLib::Sort::sort(desiredUnits.begin(), desiredUnits.end(),
            [](GameCore::Unit::Instance * const & left, GameCore::Unit::Instance * const & right) {
                return left->GetID() < right->GetID();
            });
        for (const auto & unit : desiredUnits) allDesiredUnits.push_back(unit);
        auto remainingEnd = std::set_difference(
            possibleUnits.begin(), possibleUnits.end(), desiredUnits.begin(), desiredUnits.end(),
            possibleUnits.begin(),
            [](GameCore::Unit::Instance * const & left, GameCore::Unit::Instance * const & right) {
                return left->GetID() < right->GetID();
            });
        possibleUnits.erase(remainingEnd, possibleUnits.end());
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
        const int gameTurn = Context::Globals::GetGame()->GetCurrentGameTurn();
        const GameCore::PlayerTypes playerId = m_player->GetID();
        log->Message("%d, %d, %s, %s", gameTurn, playerId,
                     definition.OpName.c_str(), "Started");
    }
    return true;
}

// Linux XP2 RVA 0x215d620
bool Operation::MatchUnitsForFormation(int teamIndex, uint combatTag, uint civilianTag,
                                       uint supportTag, uint navalTag) {
    const auto & aiTypes = GameCore::Definitions::GetUnitAiTypeDefinitions();
    GameCore::UnitAITypes combatType{-1};
    if (combatTag != UINT32_MAX) {
        const auto aiTypeRef = std::find_if(aiTypes.begin(), aiTypes.end(), [combatTag](
            const GameCore::Definition::UnitAiType * const & type) {
            return type->GetAiTypeHash() == combatTag;
        });
        if (aiTypeRef != aiTypes.end()) combatType = GameCore::UnitAITypes((*aiTypeRef)->GetCollectionIndex());
    }
    GameCore::UnitAITypes civilianType{-1};
    if (civilianTag != UINT32_MAX) {
        const auto aiTypeRef = std::find_if(aiTypes.begin(), aiTypes.end(), [civilianTag](
            const GameCore::Definition::UnitAiType * const & type) {
            return type->GetAiTypeHash() == civilianTag;
        });
        if (aiTypeRef != aiTypes.end()) civilianType = GameCore::UnitAITypes((*aiTypeRef)->GetCollectionIndex());
    }
    GameCore::UnitAITypes supportType{-1};
    if (supportTag != UINT32_MAX) {
        const auto aiTypeRef = std::find_if(aiTypes.begin(), aiTypes.end(), [supportTag](
            const GameCore::Definition::UnitAiType * const & type) {
            return type->GetAiTypeHash() == supportTag;
        });
        if (aiTypeRef != aiTypes.end()) supportType = GameCore::UnitAITypes((*aiTypeRef)->GetCollectionIndex());
    }
    GameCore::UnitAITypes navalType{-1};
    if (navalTag != UINT32_MAX) {
        const auto aiTypeRef = std::find_if(aiTypes.begin(), aiTypes.end(), [navalTag](
            const GameCore::Definition::UnitAiType * const & type) {
            return type->GetAiTypeHash() == navalTag;
        });
        if (aiTypeRef != aiTypes.end()) navalType = GameCore::UnitAITypes((*aiTypeRef)->GetCollectionIndex());
    }
    if (teamIndex >= 0) {
        if (static_cast<uint>(teamIndex) >= m_teams.get().size()) return true;
        return m_teams.edit()[static_cast<uint>(teamIndex)].MatchUnitsForFormation(
            combatType, civilianType, supportType, navalType);
    }
    bool completeThisTurn = true;
    for (auto & team : m_teams.edit())
        completeThisTurn &= team.MatchUnitsForFormation(combatType, civilianType, supportType, navalType);
    return completeThisTurn;
}

// Linux XP2 RVA 0x2163470
bool Operation::IsTargetValid(bool checkForBlocked) const {
    const auto type = m_target.get().TargetType;
    const auto & location = m_target.get().Location;
    if (type == TARGET_ENEMY_COMBAT_DISTRICT) {
        auto * district = GameCore::City::CManager::EditDistrict(m_target.get().TargetId);
        if (!district) return false;
        const auto * city = district->GetCity();
        const auto cityComponent = city->GetComponentID();
        const GameCore::Player::ComponentID cityId(cityComponent);
        const auto & knowledge = m_player->GetTargets().GetKnowledgeBase();
        for (const auto & knownCity : knowledge.GetKnownCities()) {
            if (!(knownCity.GetId() == cityId)) continue;
            if (knownCity.GetNumDefenses() <= knownCity.GetNumDefensiveDistricts() ||
                m_opDefinition.get().TargetParameter == 1) return true;
            const int damageCutoff = Context::Globals::GetParameters()->COMBAT_HEAL_CITY_GARRISON();
            GameCore::Combat::Results simulatedAttack;
            simulatedAttack.SetDistrict(GameCore::Combat::MEMBER_DEFENDER, district);
            const auto owner = district->GetOwner();
            Context::Globals::GetPlayer(owner).GetCities();
            bool hasUrbanDefenses = false;
            if (owner != GameCore::PlayerTypes{-1}) {
                if (Context::Globals::GetPlayer(owner).IsFreeCities()) {
                    if (district->IsDefensible()) {
                        const auto * city = district->GetCity();
                        const auto * freeCity = GameCore::FreeCities::Manager::Get().GetFreeCityAt(city->GetLocation());
                        if (freeCity) hasUrbanDefenses = freeCity->GetUrbanDefenses() > 0;
                    }
                } else {
                    hasUrbanDefenses = Context::Globals::GetPlayer(owner).GetCities().GetCityUrbanDefenses() > 0;
                }
            }
            for (const auto & team : m_teams.get()) {
                int numAtHalfDamage = 0;
                int totalDamageToGarrison = 0;
                int totalDamageToWalls = 0;
                for (const auto unitId : team) {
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
                    if (damageToGarrison < (damageCutoff >> 1) && damageToWalls < (damageCutoff >> 1)) {
                        if (totalDamageToGarrison > damageCutoff || totalDamageToWalls > damageCutoff * 2)
                            return true;
                    } else {
                        if (numAtHalfDamage > 0) return true;
                        ++numAtHalfDamage;
                    }
                }
            }
            return false;
        }
        return false;
    }
    if (type == TARGET_ALLY_SUPPORT) {
        if (!location.IsValid()) return false;
        const auto & knowledge = m_player->GetTargets().GetKnowledgeBase();
        GameCore::AI::CivKnowledge::ArmyInfo army;
        if (knowledge.GetArmyAt(m_target.get().Enemy, location, 6, army, 10, 2, false) <= 0)
            return false;
        const auto & diplomacy = m_player->GetDiplomacy();
        if (diplomacy.HasAllied(m_target.get().Enemy)) {
            for (const auto other : GameCore::Player::Manager::GetInstance().GetAliveMajorIDs()) {
                if (diplomacy.IsAtWarWith(other) &&
                    knowledge.GetArmyAt(other, location, 6, army, 10, 2, false) > 0) return true;
            }
            return false;
        }
        if (!diplomacy.IsFightingAnyJointWarWith(m_target.get().Enemy)) return false;
        const auto target = GameCore::Game::DiplomaticRelations::Get().GetJointWarTarget(
            m_player->GetID(), m_target.get().Enemy);
        return knowledge.GetArmyAt(target, location, 6, army, 10, 2, false) > 0;
    }
    if (type == TARGET_SETTLE_LOCATION) {
        const auto playerId = m_player->GetID();
        const auto & visibility = Context::Globals::GetPlayerVisibility(playerId);
        if (!location.IsValid()) return false;
        const auto * map = Context::Globals::GetMap();
        const auto * plot = map->GetPlot(location);
        if (plot && !GameCore::City::Placement::IsValidFoundLocation(playerId, plot->GetLocation())) return false;
        const bool isVisible = visibility.IsVisible(location);
        if (!plot || !isVisible) return true;
        const auto & mapUnits = map->GetUnits();
        if (mapUnits.GetUnitCount(location) <= 0) return true;
        for (const auto & unitIdRef : mapUnits.GetUnits(location, uint{0})) {
            const GameCore::Player::ComponentID unitId = unitIdRef;
            const auto * unit = GameCore::Unit::CManager::GetUnit(unitId);
            if (unit->GetOwner() != playerId && !m_player->IsAtWarWith(unit->GetOwner()))
                return m_blockedTurns.get() <= 2 && !checkForBlocked;
        }
        return true;
    }
    if (type == TARGET_BARBARIAN_CAMP) {
        for (const auto & camp : m_player->GetTargets().GetKnowledgeBase().GetKnownBarbCamps())
            if (camp.GetLocation() == location) return true;
        return false;
    }
    if (type == TARGET_SCRIPT_SUPPLIED) return true;
    return type == TARGET_DISASTER_CAPABLE;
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

// Linux XP2 RVA 0x206dfc0
const GameCore::PlotCoord & Operation::GetTargetPoint() const {
    return m_target.get().Location;
}

// Linux XP2 RVA 0x2702c80
bool Operation::HasBackupTarget() const {
    return m_backupTarget.get().Location.IsValid() && m_backupTarget.get().TargetType == m_target.get().TargetType;
}

// Linux XP2 RVA 0x2163c80
void Operation::ClearBackupTarget() {
    m_backupTarget.edit().Enemy = PlayerTypes{-1};
    m_backupTarget.edit().Location = PlotCoord{};
    m_backupTarget.edit().Rally = PlotCoord{};
    m_backupTarget.edit().TargetType = AiTargetType{-1};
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
