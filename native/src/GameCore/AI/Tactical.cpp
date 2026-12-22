#include "FAutoVariableAccess.inl"
#include "FixedPointT.inl"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/AI/Tactical.hpp"
#include "GameCore/AI/AiTarget.hpp"
#include "GameCore/AI/CombatOrders.hpp"
#include "GameCore/AI/Control/Manager.hpp"
#include "GameCore/AI/Move.hpp"
#include "GameCore/AI/MoveType.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/AI/InfluenceMap.hpp"
#include "GameCore/AI/Planning/Instance.hpp"
#include "GameCore/AI/TacticalAiRecruiter.hpp"
#include "GameCore/AI/TacticalUnit.hpp"
#include "GameCore/AI/TargetList.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/AI/UnitProduction.hpp"
#include "GameCore/Player/ComponentID.inl"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/Barbarian/Instance.hpp"
#include "GameCore/City/Commands/RangeAttack.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Interfaces/ILogFile1.hpp"
#include "GameCore/Interfaces/ILoggingManager1.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Leader.hpp"
#include "GameCore/Definition/PseudoYield.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/UnitAiType.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Signals.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Rules/Players/Shared/Instance.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Operations/CoastalRaid.hpp"
#include "GameCore/Unit/Operations/Fortify.hpp"
#include "GameCore/Unit/Operations/HarvestResource.hpp"
#include "GameCore/Unit/Operations/MakeTradeRoute.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/MoveTo.hpp"
#include "GameCore/Unit/Operations/Pillage.hpp"
#include "GameCore/Unit/Operations/Request.hpp"
#include "GameCore/Unit/Operations/RestRepair.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameCore/Utilities/WeightedVector.hpp"
#include "GameCore/Utilities/WeightedVector.inl"
#include "GameCore/Unit/Placement.hpp"
#include "GameCore/Random.hpp"
#include "RecycledIDContainer.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"
#include "Types/Vector.inl"
#include "fastdelegate/MakeDelegate.inl"

namespace GameCore::AI {
extern MoveType MOVE_ATTACK_CAMP;
extern MoveType MOVE_ATTACK_CIVILIANS;
extern MoveType MOVE_ATTACK_HIGH_PRIORITY;
extern MoveType MOVE_ATTACK_MEDIUM_PRIORITY;
extern MoveType MOVE_ATTACK_LOW_PRIORITY;
extern MoveType MOVE_CHASE_TARGET;
extern MoveType MOVE_COASTAL_RAID;
extern MoveType MOVE_DEFEND_CAMP;
extern MoveType MOVE_GATHER_GOODY_HUT;
extern MoveType MOVE_HEAL;
extern MoveType MOVE_MAKE_MILITARY_FORMATION;
extern MoveType MOVE_PILLAGE_IMPROVEMENT;
extern MoveType MOVE_PILLAGE_DISTRICT;
extern MoveType MOVE_PLUNDER_TRADER;
extern MoveType MOVE_PROMOTE_UNIT;
extern MoveType MOVE_TO_SAFETY;
extern MoveType MOVE_WANDER;
extern MoveType MOVE_WANDER_NEAR_CAMP;
extern MoveType MOVE_WANDER_NEAR_CITY;
extern MoveType MOVE_ATTACK_ENEMY_DISTRICT;
extern MoveType MOVE_AIR_ASSAULT;
extern MoveType MOVE_AIR_DEPLOY;
extern MoveType MOVE_AIR_REBASE;
extern MoveType MOVE_ATTACK_LEADER_FORMATION;
extern MoveType MOVE_ATTACK_SUPPORT_FORMATION;
extern MoveType MOVE_BARBARIAN_RAMPAGE;
extern MoveType MOVE_ZOMBIE_HORDE;
extern AiTargetType TARGET_BARBARIAN_CAMP;
extern AiTargetType TARGET_TRADER;
extern AiTargetType TARGET_ENEMY_IMPROVEMENT;
extern AiTargetType TARGET_ENEMY_PASSIVE_DISTRICT;
extern AiTargetType TARGET_HIGH_PRIORITY_UNIT;
extern AiTargetType TARGET_MEDIUM_PRIORITY_UNIT;
extern AiTargetType TARGET_LOW_PRIORITY_UNIT;
}

// Linux XP2 RVA 0x2196370
bool GameCore::AI::Tactical::IsInitialized() const {
    return m_Initialized;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x2197260
void Tactical::PlotChaseTargetMoves() {
    GatherUnitMoveList();
    if (m_UnitsForMove.size()) ExecuteChaseTargetMoves();
}

// Linux XP2 RVA 0x21a0970
void Tactical::RemoveUnitFromTurnList(GameCore::IDType unit) {
    if (std::find(m_CurrentTurnUnits.begin(), m_CurrentTurnUnits.end(), unit) != m_CurrentTurnUnits.end())
        m_usedUnits.push_back(unit);
}

// Linux XP2 RVA 0x2196310
void Tactical::AddPlayerAgenda(GameCore::AgendaTypes agenda) {
    m_prioritizedMoves.edit().Modify(agenda, MoveListType::TACTICAL_MOVE_LIST,
                                    m_pPlayer->GetHandicap());
    m_prioritizedMoves.edit().Update();
}

// Linux XP2 RVA 0x2195f40
void Tactical::DoTurnActivate(Control::ControlPriority priority, bool firstActivation) {
    if (priority == m_controlPriority.get() && firstActivation) EstablishPriorities();
}

// Linux XP2 RVA 0x2195f60
bool Tactical::DoTurn(Control::ControlPriority priority) {
    if (priority == m_controlPriority.get() && !m_pPlayer->IsHuman()) {
        RecruitUnits();
        AssignMoves();
    }
    return true;
}

// Linux XP2 RVA 0x2196490
void Tactical::RecruitUnits() {
    m_CurrentTurnUnits.clear();
    TacticalAiRecruiter evaluator;
    m_pPlayer->GetAiControlManager().RecruitUnits(Control::ControlPriority{3},
                                                  m_controlId.get(), &evaluator, 0, false);
    m_pPlayer->GetAiControlManager().GetMyUnits(m_controlId.get(), m_CurrentTurnUnits);
}

// Linux XP2 RVA 0x2196470
void Tactical::EstablishPriorities() {
    m_prioritizedMoves.edit().Update();
}

// Linux XP2 RVA 0x2195f90
void Tactical::DoTurnEnd(Control::ControlPriority) {
    IdList myUnits;
    m_pPlayer->GetAiControlManager().GetMyUnits(m_controlId.get(), myUnits);
    IdList::iterator it = myUnits.begin();
    for (; it != myUnits.end(); ++it) {
        Unit::Instance* unit = m_pPlayer->GetUnits().Find(*it);
        if (unit) unit->SetAiController(UINT32_MAX);
    }
}

// Linux XP2 RVA 0x2196510
void Tactical::AssignMoves() {
    const MoveList& moves = m_prioritizedMoves.get();
    for (auto it = moves.begin(); it != moves.end(); ++it) {
        m_UnitsForMove.clear();
        m_usedUnits.clear();
        const MoveType currentMove = it->GetType();
        if (currentMove == MOVE_ATTACK_CAMP) PlotBarbarianCampMoves();
        else if (currentMove == MOVE_ATTACK_CIVILIANS) PlotCivilianAttackMoves();
        else if (currentMove == MOVE_ATTACK_HIGH_PRIORITY) PlotAttackUnitMoves(TARGET_HIGH_PRIORITY_UNIT, true);
        else if (currentMove == MOVE_ATTACK_MEDIUM_PRIORITY) PlotAttackUnitMoves(TARGET_MEDIUM_PRIORITY_UNIT, false);
        else if (currentMove == MOVE_ATTACK_LOW_PRIORITY) PlotAttackUnitMoves(TARGET_LOW_PRIORITY_UNIT, false);
        else if (currentMove == MOVE_CHASE_TARGET) PlotChaseTargetMoves();
        else if (currentMove == MOVE_COASTAL_RAID) PlotCoastalRaids();
        else if (currentMove == MOVE_DEFEND_CAMP) PlotCampDefenseMoves();
        else if (currentMove == MOVE_GATHER_GOODY_HUT) PlotGoodyHutMoves();
        else if (currentMove == MOVE_HEAL) PlotHealMoves();
        else if (currentMove == MOVE_MAKE_MILITARY_FORMATION) PlotMakeFormationMoves();
        else if (currentMove == MOVE_PILLAGE_IMPROVEMENT) PlotPillageMoves(TARGET_ENEMY_IMPROVEMENT);
        else if (currentMove == MOVE_PILLAGE_DISTRICT) PlotPillageMoves(TARGET_ENEMY_PASSIVE_DISTRICT);
        else if (currentMove == MOVE_PLUNDER_TRADER) PlotPlunderTrader();
        else if (currentMove == MOVE_PROMOTE_UNIT) PlotPromotionMoves();
        else if (currentMove == MOVE_TO_SAFETY) PlotMoveToSafety();
        else if (currentMove == MOVE_WANDER) PlotWanderMoves();
        else if (currentMove == MOVE_WANDER_NEAR_CAMP) PlotWanderNearCampMoves();
        else if (currentMove == MOVE_WANDER_NEAR_CITY) PlotWanderNearCityMoves();
        else if (currentMove == MOVE_ATTACK_ENEMY_DISTRICT) PlotAttackDistrictMoves();
        else if (currentMove == MOVE_AIR_ASSAULT) PlotAirAssaultMoves();
        else if (currentMove == MOVE_AIR_DEPLOY) PlotAirDeployMoves();
        else if (currentMove == MOVE_AIR_REBASE) PlotAirRebaseMoves();
        else if (currentMove == MOVE_ATTACK_LEADER_FORMATION) PlotLeaderFormationMoves();
        else if (currentMove == MOVE_ATTACK_SUPPORT_FORMATION) PlotSupportFormationMoves();
        else if (currentMove == MOVE_BARBARIAN_RAMPAGE) PlotBarbarianRampageMoves();
        else if (currentMove == MOVE_ZOMBIE_HORDE) PlotZombieHordeMoves();
        for (const unsigned int id : m_usedUnits) {
            const auto found = std::find(m_CurrentTurnUnits.begin(), m_CurrentTurnUnits.end(), id);
            if (found != m_CurrentTurnUnits.end()) m_CurrentTurnUnits.erase(found);
        }
    }
}

// Linux XP2 RVA 0x21975e0
void Tactical::PlotCampDefenseMoves() {
    GameCore::Interfaces::ILogFile1* log =
        Context::Globals::GetLogging()->GetLogFile(AI_TACTICAL_LOGGING);
    auto it = m_pPlayer->GetTargets().begin();
    for (; it != m_pPlayer->GetTargets().end(); ++it) {
        if (it->TargetType != TARGET_BARBARIAN_CAMP) continue;
        const Map::Plot::Instance* plot = Context::Globals::GetMap()->GetPlot(it->Location);
        if (!FindClosestUnit(plot, 3, UnitAITypes{4})) continue;
        if (log && log->IsEnabled()) {
            log->Message("%d, %d, %s, %s, , %s (%d), AT: %d %d",
                         Context::Globals::GetGame()->GetCurrentGameTurn(), m_pPlayer->GetID(),
                         "Barb. Camp Defense", Targets::TargetName(TARGET_BARBARIAN_CAMP),
                         Definitions::GetUnitDefinitions().At(uint(m_UnitsForMove[0].GetUnitType()))
                             ->GetUnitType(),
                         m_UnitsForMove[0].GetID(), plot->GetLocation().x,
                         plot->GetLocation().y);
        }
        ExecuteCampDefense(plot->GetLocation());
    }
}

// Linux XP2 RVA 0x2198100
void Tactical::PlotPlunderTrader() {
    const int TURNS_TO_PILLAGE = 1;
    const Map::Instance* map = Context::Globals::GetMap();
    GameCore::Interfaces::ILogFile1* log =
        Context::Globals::GetLogging()->GetLogFile(AI_TACTICAL_LOGGING);
    m_UnitsForMove.clear();
    auto it = m_pPlayer->GetTargets().begin();
    for (; it != m_pPlayer->GetTargets().end(); ++it) {
        if (it->TargetType != TARGET_TRADER) continue;
        const PlotCoord& location = it->Location;
        const Map::Plot::Instance* plot = map->GetPlot(location);
        if (!FindUnitsInStrikingDistance(plot, TURNS_TO_PILLAGE, false, false, UnitAITypes{-1}))
            continue;
        if (log && log->IsEnabled()) {
            log->Message("%d, %d, %s, %s, %s, %s (%d), Available Units: %d",
                         Context::Globals::GetGame()->GetCurrentGameTurn(), m_pPlayer->GetID(),
                         "Plunder Trader", Targets::TargetName(TARGET_TRADER), "?",
                         Definitions::GetUnitDefinitions()
                             .At(uint(m_UnitsForMove[0].GetUnitType()))->GetUnitType(),
                         m_UnitsForMove[0].GetID(), m_UnitsForMove.size());
        }
        ExecutePlunder(*it);
    }
}

// Linux XP2 RVA 0x21a3520
TacticalUnit::TacticalUnit()
    : m_intermediateLocation() {
    m_iID = 0;
    m_iAuxData = 0;
    m_iMovesToTarget = -1;
    m_pTarget = nullptr;
    m_unitType = static_cast<GameCore::UnitTypes>(-1);
    m_expectedTargetDamage = 0;
    m_expectedSelfDamage = 0;
}

// Linux XP2 RVA 0x219b860
void Tactical::PlotBarbarianRampageMoves() {
    GameCore::Interfaces::ILogFile1* log =
        Context::Globals::GetLogging()->GetLogFile(AI_TACTICAL_LOGGING);
    const Map::Instance* map = Context::Globals::GetMap();
    const Barbarian::Manager& barbarianManager = Barbarian::Manager::Get();
    const Player::Units& unitList = m_pPlayer->GetUnits();
    ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > rampagingTribes;
    barbarianManager.GetRampagingTribes(rampagingTribes);

    for (const unsigned int& unitId : m_CurrentTurnUnits) {
        Unit::Instance* unit = unitList.Find(unitId);
        if (!unit || unit->IsDelayedDeath()) continue;
        if (unit->GetBarbarianTribeIndex() < 0 ||
            std::find(rampagingTribes.begin(), rampagingTribes.end(),
                      unit->GetBarbarianTribeIndex()) == rampagingTribes.end()) continue;
        const PlayerTypes rampageTarget =
            barbarianManager.GetRampageTarget(unit->GetBarbarianTribeIndex());
        if (rampageTarget == PlayerTypes{-1}) continue;

        const AiTarget* bestTarget = nullptr;
        int closestDistance = 0;
        bool bestTargetHasNoAttack = true;
        for (const AiTarget& target : m_pPlayer->GetTargets()) {
            if (target.TargetId.GetOwner() != rampageTarget) continue;
            if (bestTarget && !bestTargetHasNoAttack &&
                closestDistance <= map->GetPlotDistance(target.Location, unit->GetLocation()))
                continue;
            const Planning::Instance::TargetInformation* targetInfo =
                unit->GetAiPlanner()->TargetInfo(target.TargetId, target.TargetType);
            if (!targetInfo) continue;
            if (targetInfo->NumAttackPositions > 0) {
                closestDistance = map->GetPlotDistance(target.Location, unit->GetLocation());
                bestTargetHasNoAttack = false;
                bestTarget = &target;
            } else {
                if (bestTarget && (!bestTargetHasNoAttack ||
                    closestDistance <= map->GetPlotDistance(target.Location, unit->GetLocation())))
                    continue;
                closestDistance = map->GetPlotDistance(target.Location, unit->GetLocation());
                bestTarget = &target;
            }
        }

        if (bestTarget) {
            TacticalUnit tacticalUnit;
            tacticalUnit.SetID(static_cast<int>(unit->GetID()));
            tacticalUnit.SetUnitType(unit->GetType());
            const Map::Plot::Instance* plot = map->GetPlot(bestTarget->Location);
            tacticalUnit.SetTarget(plot);
            m_UnitsForMove.push_back(tacticalUnit);
            if (log && log->IsEnabled()) {
                const int turn = Context::Globals::GetGame()->GetCurrentGameTurn();
                const PlayerTypes playerId = m_pPlayer->GetID();
                const char* targetName = Targets::TargetName(bestTarget->TargetType);
                const auto* definition = Definitions::GetUnitDefinitions().At(uint(unit->GetType()));
                const char* unitType = definition->GetUnitType();
                const int id = unit->GetID();
                log->Message("%d, %d, %s, %s, %s, %s (%d), %d:%d", turn, playerId,
                             "Barbarian Rampage", targetName, "?", unitType, id,
                             bestTarget->Location.x, bestTarget->Location.y);
            }
            ExecuteAttack(*bestTarget, plot, false, false);
            continue;
        }

        if (!barbarianManager.GetClansManager().IsActive()) continue;
        const Barbarian::Instance* source =
            barbarianManager.GetTribe(unit->GetBarbarianTribeIndex());
        if (!source) continue;
        const City::Instance* city = source->GetNearestPlayerCity(16, rampageTarget);
        if (city) MoveToEmptySpaceNearTarget(unit, city->GetLocation(), false);
    }
}

// Linux XP2 RVA 0x2198bd0
void Tactical::PlotWanderNearCampMoves() {
    const int BARBARIAN_WANDER_RANGE = 5;
    const Map::Instance* const& map = Context::Globals::GetMap();
    const Player::Units& unitList = m_pPlayer->GetUnits();
    const InfluenceMap& influenceMap = m_pPlayer->GetInfluenceMap();
    const Map::Player::Visibility::Instance& visibility =
        Context::Globals::GetPlayerVisibility(m_pPlayer->GetID());
    GameCore::Random::RandomNumberDelegate random =
        fastdelegate::MakeDelegate(Context::Globals::GetGame(), &Game::Instance::GetRandNum);
    GameCore::Interfaces::ILogFile1* log =
        Context::Globals::GetLogging()->GetLogFile(AI_TACTICAL_LOGGING);

    for (unsigned int& unitId : m_CurrentTurnUnits) {
        Unit::Instance* unit = unitList.Find(unitId);
        if (!unit || unit->GetAIType() < UnitAITypes{3} ||
            unit->GetBarbarianTribeIndex() < 0 || !(unit->GetMovesRemaining() > FixedPoint(0)))
            continue;

        const PlotCoord campLocation = m_pPlayer->GetSignals().RequestCampLocation.Dispatch(
            PlayerTypes(m_pPlayer->GetID()), unit->GetBarbarianTribeIndex());
        if (!campLocation.IsValid()) continue;
        const auto* campPlot = map->GetPlot(campLocation);
        const IDType cityId = campPlot->GetCityAttributes().GetOwningCity().GetID();
        Utilities::WeightedVector<PlotCoord, 1> kTargetList;
        const Planning::Instance* planning = unit->GetAiPlanner();
        const uint uiLayerID = unit->GetLocationLayer();
        for (const Planning::Instance::MoveInformation& goal : *planning) {
            const Map::ComponentIDFixedVector& plotUnits = Context::Globals::GetMap()
                ->GetUnits().GetUnits(goal.ReachablePosition, uiLayerID);
            if (Unit::Placement::HasVisibleEnemyUnit(m_pPlayer->GetID(), plotUnits) ||
                Unit::Placement::GetFriendlyUnitsOfTypeCount(unit->GetFormation(), plotUnits, false))
                continue;
            if (goal.NumTurns != 1 ||
                map->GetPlotDistance(campLocation, goal.ReachablePosition) > BARBARIAN_WANDER_RANGE)
                continue;
            if (cityId != IDType(-1) &&
                map->GetPlot(goal.ReachablePosition)->GetCityAttributes().GetOwningCity().GetID() != cityId)
                continue;
            int weight = 1 + (influenceMap.GetInfluence(goal.ReachablePosition) < 1);
            if (!visibility.IsRevealed(goal.ReachablePosition)) weight *= 2;
            kTargetList.push_back(goal.ReachablePosition, weight);
        }

        if (kTargetList.size()) {
            const PlotCoord target = kTargetList.ChooseAtRandom(&random, "Random Direction");
            Unit::Operations::Manager::Edit().Add(
                unit, Unit::Operations::MoveTo::MakeRequest(target.x, target.y, 0),
                Unit::Operations::USE_REQUEST);
            if (log && log->IsEnabled()) {
                const int turn = Context::Globals::GetGame()->GetCurrentGameTurn();
                const PlayerTypes playerId = m_pPlayer->GetID();
                const auto* definition = Definitions::GetUnitDefinitions().At(uint(unit->GetType()));
                log->Message("%d, %d, %s, , , %s (%d), Move To: %d %d", turn, playerId,
                             "Wander", definition->GetUnitType(), unit->GetID(), target.x, target.y);
            }
        } else {
            Unit::Operations::Manager::Edit().Add(
                unit, Unit::Operations::MoveTo::MakeRequest(campLocation.x, campLocation.y, 0x1000),
                Unit::Operations::USE_REQUEST);
            if (log && log->IsEnabled()) {
                const int turn = Context::Globals::GetGame()->GetCurrentGameTurn();
                const PlayerTypes playerId = m_pPlayer->GetID();
                const auto* definition = Definitions::GetUnitDefinitions().At(uint(unit->GetType()));
                log->Message("%d, %d, %s, , , %s (%d), Move To: %d %d", turn, playerId,
                             "Wander Back to Camp", definition->GetUnitType(), unit->GetID(),
                             campLocation.x, campLocation.y);
            }
        }
        unit->FinishMoves();
        unit->SetProcessedTurn(true);
    }
}

// Linux XP2 RVA 0x2195e90
void Tactical::InitArchive() {
    m_syncArchive.SetID(m_pPlayer->IsParticipant()
        ? Player::ComponentID{m_pPlayer->GetID(), 0, Player::ComponentID::AI_TACTICAL}.GetBits()
        : UINT32_MAX);
    Context::Globals::GetLogging()->SetLogFileName(
        AI_TACTICAL_LOGGING, L"AI_Tactical.csv", 0,
        "Game Turn, Player, Category, Target Type, Target Info, Unit Info, Extra");
    Context::Globals::GetLogging()->SetTypeEnabled(
        AI_TACTICAL_LOGGING, Context::Globals::GetLogging()->IsEnabled(0x10b39140u));
}

} // namespace GameCore::AI
