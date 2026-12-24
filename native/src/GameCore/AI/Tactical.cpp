#include "GameCore/Player/Instance.inl"
#include "FAutoVariableAccess.inl"
#include "FAutoVariableConstructor.inl"
#include "FAutoVariableDestructor.inl"
#include "AutoVariable/Functions.hpp"
#include "FixedPointT.inl"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/InvalidID.hpp"
#include "GameCore/AI/Tactical.hpp"
#include "GameCore/ObjectPairing/Manager.hpp"
#include "GameCore/AI/AiTarget.hpp"
#include "GameCore/AI/CombatOrders.hpp"
#include "GameCore/AI/Control/Manager.hpp"
#include "GameCore/AI/Move.hpp"
#include "GameCore/AI/MoveType.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/AI/Functions.hpp"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/GrandStrategic.hpp"
#include "GameCore/AI/ModifierAnalyzer.hpp"
#include "GameCore/AI/ValueHorizon.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Combat/Manager.hpp"
#include "GameCore/Definition/UnitPromotion.hpp"
#include "GameCore/AI/InfluenceMap.hpp"
#include "GameCore/AI/Planning/Instance.hpp"
#include "GameCore/AI/TacticalAiRecruiter.hpp"
#include "GameCore/AI/TacticalUnit.inl"
#include "GameCore/AI/TargetList.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/AI/TargetList.inl"
#include "GameCore/AI/UnitProduction.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Rules/Movement/Functions.hpp"
#include "GameCore/Rules/Movement/Instance.hpp"
#include "GameCore/Types/Functions.hpp"
#include "GameCore/Unit/Operations/AirAttack.hpp"
#include "GameCore/Unit/Operations/Deploy.hpp"
#include "GameCore/Unit/Operations/ReBase.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "GameCore/Player/ComponentID.inl"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/Barbarian/Instance.hpp"
#include "GameCore/City/Commands/RangeAttack.hpp"
#include "GameCore/City/CManager.hpp"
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
#include "GameCore/DefenseTypes.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Formation/Movement.hpp"
#include "GameCore/LayeredPlotCoord.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Functions.hpp"
#include "GameCore/Map/UnitContainer.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/Signals.inl"
#include "GameCore/Message/Functions.inl"
#include "GameCore/Message/Signal.inl"
#include "GameCore/AI/Control/Instance.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Rules/Players/Shared/Instance.hpp"
#include "GameCore/Rules/Units/Functions.hpp"
#include "GameCore/Rules/Units/Instance.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/Unit/CManager.hpp"
#include "GameCore/Unit/FormationAccess.inl"
#include "GameCore/Unit/Commands/CondemnHeretic.hpp"
#include "GameCore/Unit/Commands/Delete.hpp"
#include "GameCore/Unit/Commands/EnterFormation.hpp"
#include "GameCore/Unit/Commands/Promote.hpp"
#include "GameEffects/DatabaseUtility.hpp"
#include "GameEffects/Instance.hpp"
#include "GameCore/Unit/Commands/FormArmy.hpp"
#include "GameCore/Unit/Commands/FormCorps.hpp"
#include "GameCore/Unit/Commands/Manager.hpp"
#include "GameCore/Unit/Commands/PlunderTradeRoute.hpp"
#include "GameCore/Unit/Commands/Request.hpp"
#include "GameCore/Unit/Operations/CoastalRaid.hpp"
#include "GameCore/Unit/Operations/Fortify.hpp"
#include "GameCore/Unit/Operations/HarvestResource.hpp"
#include "GameCore/Unit/Operations/MakeTradeRoute.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/MoveTo.hpp"
#include "GameCore/Unit/Operations/Pillage.hpp"
#include "GameCore/Unit/Operations/Request.hpp"
#include "GameCore/Unit/Operations/RestRepair.hpp"
#include "GameCore/Unit/Operations/SkipTurn.hpp"
#include "GameCore/Unit/Operations/RangeAttack.hpp"
#include "GameCore/Unit/Operations/SwapUnits.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameCore/Utilities/WeightedVector.hpp"
#include "GameCore/Utilities/WeightedVector.inl"
#include "GameCore/Unit/Placement.hpp"
#include "GameCore/GENERALIZEDASSIGNMENT_ALGORITHM/Functions.hpp"
#include "GameCore/Random.hpp"
#include "RecycledIDContainer.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/Functions.hpp"
#include "Serialization/FieldStreams.inl"
#include "Serialization/OStream.hpp"
#include "Types/Vector.inl"
#include "fastdelegate/MakeDelegate.inl"
#include <EASTL/sort.h>
#include <cstdio>
#include <cstring>
#include <EASTL/vector.h>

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
extern AiTargetType TARGET_GOODY_HUT;
extern AiTargetType TARGET_TRADER;
extern AiTargetType TARGET_CIVILIAN;
extern AiTargetType TARGET_RELIGIOUS_UNIT;
extern AiTargetType TARGET_ENEMY_IMPROVEMENT;
extern AiTargetType TARGET_ENEMY_PASSIVE_DISTRICT;
extern AiTargetType TARGET_ENEMY_COMBAT_DISTRICT;
extern AiTargetType TARGET_HIGH_PRIORITY_UNIT;
extern AiTargetType TARGET_MEDIUM_PRIORITY_UNIT;
extern AiTargetType TARGET_LOW_PRIORITY_UNIT;
extern AiTargetType TARGET_AIR_UNIT;
extern PseudoYieldTypes PSEUDOYIELD_UNIT_SETTLER;
}

// Linux XP2 RVA 0x2196370
bool GameCore::AI::Tactical::IsInitialized() const {
    return m_Initialized;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x2195f90
void Tactical::DoTurnEnd(Control::ControlPriority) {
    IdList myUnits;
    m_pPlayer->GetAiControlManager().GetMyUnits(m_controlId.get(), myUnits);
    for (IdList::iterator it = myUnits.begin(); it != myUnits.end(); ++it) {
        Unit::Instance* unit = m_pPlayer->GetUnits().Find(*it);
        if (unit) unit->SetAiController(UINT32_MAX);
    }
}

// Linux XP2 RVA 0x2196060
void Tactical::OnTurnDeactivate(GameCore::AI::Control::ControlPriority) {
    if (m_pPlayer->IsHuman()) return;

    ::Types::Vector<Unit::Instance*, ::Types::LinearAlloc::Default<1, 0>> stranded;
    stranded.reserve(m_pPlayer->GetUnits().GetCount());
    Player::Units& playerUnits = m_pPlayer->EditUnits();
    for (auto it = playerUnits.begin(), end = playerUnits.end(); it != end; ++it) {
        Unit::Instance* unit = &*it;
        if (unit->GetDefinition()->IsSpy() || unit->GetDefinition()->IsMakeTradeRoute() ||
            unit->IsDelayedDeath() || !unit->GetPlot()) continue;

        const LayeredPlotCoord location = unit->GetLayeredLocation();
        const Map::ComponentIDFixedVector& plotUnits =
            Context::Globals::GetMap()->GetUnits().GetUnits(location);
        if (Unit::Placement::GetFriendlyUnitsOfTypeCount(unit, plotUnits, false) < 2) continue;

        const Map::Plot::Instance* alternate = Unit::Placement::FindAlternateLocation(
            unit, unit->GetLocation(), 10, true,
            [](const Map::Plot::Instance*, const Unit::Instance*, const Definition::Unit*) {
                return true;
            });
        if (alternate) {
            Unit::Placement::Set(unit->EditFormation(), alternate->GetLocation(), 1, 0);
        } else {
            stranded.push_back(unit);
        }
    }

    for (::Types::Vector<Unit::Instance*, ::Types::LinearAlloc::Default<1, 0>>::iterator it =
             stranded.begin(); it != stranded.end(); ++it) {
        Unit::Commands::Request request;
        request.eCommand = Unit::Commands::Delete::GetCommandType();
        Unit::Commands::Manager::Edit().Start(*it, request);
    }
}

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
    GameCore::Random::RandomNumberDelegate fcn =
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
        const IDType cityId =
            map->GetPlot(campLocation)->GetCityAttributes().GetOwningCity().GetID();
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

        if (kTargetList.size() > 0) {
            const PlotCoord target = kTargetList.ChooseAtRandom(&fcn, "Random Direction");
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

// Linux XP2 RVA 0x219db00
void Tactical::PlanCombatMoves(const UnitList& units, const TargetList& targets,
                               CombatOrderVector& orders, bool mustBeEqualAttack,
                               bool maximizeSurvival) {
    if (!units.size()) return;
    orders.clear();
    orders.resize(units.size());

    struct TargetDamageInfo {
        Player::ComponentID id;
        PlotCoord location;
        int threshold;
        int damage;
        int garrisonHeal;
        bool outerDefense;
        bool capture;
        bool religious;
        bool barbarian;
        bool plunder;
        ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0>> assigned;

        TargetDamageInfo()
            : location(PlotCoord()), threshold(0), damage(0), garrisonHeal(0),
              outerDefense(false), capture(false), religious(false), barbarian(false),
              plunder(false) {}
    };
    struct AttackInfo {
        int unit;
        int target;
        int damage;
        int turn;
        int profit;

        AttackInfo(int iUnit, int iTarget, int iDamage, int iTurn)
            : unit(iUnit), target(iTarget), damage(iDamage), turn(iTurn), profit(0) {}
    };
    struct PlotInfo {
        PlotCoord location;
        ::Types::Vector<AttackInfo, ::Types::LinearAlloc::Default<1, 0>> attacks;
        int assignedUnit;
        int assignedTarget;

        PlotInfo() : location(PlotCoord()), assignedUnit(-1), assignedTarget(-1) {}
    };

    const FixedPoint excessDamageFraction(1.1f);
    ::Types::Vector<TargetDamageInfo, ::Types::LinearAlloc::Default<1, 0>> targetDamageInfo;
    targetDamageInfo.reserve(targets.size());
    ::Types::Vector<PlotInfo, ::Types::LinearAlloc::Default<1, 0>> potentialAttacks;
    int targetIndex = -1;
    for (const AiTarget& target : targets) {
        ++targetIndex;
        TargetDamageInfo& current = targetDamageInfo.emplace_back();
        current.id = target.TargetId;

        if (target.TargetId.GetType() == 1) {
            const Unit::Instance* targetUnit = Unit::CManager::GetUnit(current.id);
            if (!targetUnit) continue;
            current.threshold = (excessDamageFraction * FixedPoint(targetUnit->GetMaxDamage())).AsInt() -
                                targetUnit->GetDamage();
            current.location = targetUnit->GetLocation();
            current.capture = target.TargetType == TARGET_CIVILIAN || target.TargetType == TARGET_TRADER;
            current.religious = target.TargetType == TARGET_RELIGIOUS_UNIT;
            current.barbarian = targetUnit->IsBarbarian();
            current.plunder = target.TargetType == TARGET_TRADER;
        } else if (target.TargetId.GetType() == 3) {
            const District::Instance* district = City::CManager::GetDistrict(current.id);
            if (!district || (!district->CanAttack() && !district->IsCityCenter())) continue;
            const DefenseTypes garrison = DefenseTypes::DISTRICT_DEFENSE_GARRISON;
            const DefenseTypes outer = DefenseTypes::DISTRICT_DEFENSE_OUTER;
            current.threshold = (excessDamageFraction * FixedPoint(district->GetMaxDamage(garrison))).AsInt() -
                                district->GetDamage(garrison);
            current.location = district->GetLocation();
            current.garrisonHeal = Context::Globals::GetParameters()->COMBAT_HEAL_CITY_GARRISON();
            current.outerDefense = district->GetMaxDamage(outer) > district->GetDamage(outer);
        }

        const Map::Instance* map = Context::Globals::GetMap();
        const Map::UnitContainer& mapUnits = map->GetUnits();
        uint unitIndex = 0;
        for (const Unit::Instance* unit : units) {
            if (!(unit->GetMovesRemaining() > FixedPoint(0))) {
                ++unitIndex;
                continue;
            }
            const bool unitHasMoved = unit->HasMoved();
            if (!unit->GetAiPlanner()) continue;
            const Planning::Instance* planner = unit->GetAiPlanner();
            const uint currentUnit = unitIndex++;
            const Planning::Instance::TargetInformation* attackInfo =
                planner->TargetInfo(current.id, AiTargetType{-1});
            if (!attackInfo) continue;

            const bool highPriority = target.TargetType == TARGET_HIGH_PRIORITY_UNIT;
            const bool useMaxMelee = unit->GetDefinition()->IsUseMaxMeleeTrainedStrength();
            const uint layer = unit->GetLocationLayer();
            for (int attack = 0; attack < attackInfo->NumAttackPositions; ++attack) {
                const int cost = attackInfo->ExpectedSelfDamage[attack] +
                                 attackInfo->ExpectedReturnDamage[attack];
                if (!highPriority && !useMaxMelee &&
                    ((mustBeEqualAttack && cost > attackInfo->ExpectedDamage[attack] +
                                                 attackInfo->ExpectedTargetReturnDamage[attack]) ||
                     (maximizeSurvival && cost > unit->GetMaxDamage() - unit->GetDamage())))
                    continue;

                const int turn = attackInfo->AttackTurn[attack];
                const PlotCoord& position = attackInfo->AttackPositions[attack];
                if ((unit->GetAIType() == UnitAITypes{4} || (turn == 1 && unitHasMoved)) &&
                    position != unit->GetLocation())
                    continue;

                bool validLocation = true;
                const Map::ComponentIDFixedVector& plotUnits = mapUnits.GetUnits(position, layer);
                for (const Player::ComponentID& unitId : plotUnits) {
                    const Unit::Instance* plotUnit = Unit::CManager::GetUnit(unitId);
                    if (!plotUnit || plotUnit->IsDelayedDeath() || unitId == current.id) continue;
                    if (unitId.GetOwner() == unit->GetOwner() &&
                        plotUnit->GetAiController() == unit->GetAiController() &&
                        plotUnit->GetMovesRemaining() == FixedPoint(0))
                        continue;
                    if (plotUnit->GetFormationClass() == unit->GetFormationClass()) {
                        validLocation = false;
                        break;
                    }
                }
                if (!validLocation) continue;

                auto positionInfo = std::find_if(
                    potentialAttacks.begin(), potentialAttacks.end(),
                    [&position](const PlotInfo& plot) { return plot.location == position; });
                if (positionInfo == potentialAttacks.end()) {
                    potentialAttacks.emplace_back();
                    positionInfo = potentialAttacks.end() - 1;
                    positionInfo->location = position;
                }
                positionInfo->attacks.push_back(
                    AttackInfo(static_cast<int>(currentUnit), targetIndex,
                               attackInfo->ExpectedDamage[attack], turn));
            }
        }
    }

    using namespace GENERALIZEDASSIGNMENT_ALGORITHM;
    const auto profit = [&](unsigned int unit, unsigned int plot, int) {
        int best = 0;
        for (AttackInfo& attack : potentialAttacks[plot].attacks) {
            if (attack.unit != static_cast<int>(unit)) continue;
            TargetDamageInfo& goal = targetDamageInfo[attack.target];
            const bool enoughDamage = goal.damage >= goal.threshold;
            if (std::find(goal.assigned.begin(), goal.assigned.end(), static_cast<int>(unit)) !=
                goal.assigned.end())
                return static_cast<unsigned int>(attack.damage / attack.turn + (enoughDamage ? 100 : 0));
            attack.profit = enoughDamage ? 100 - goal.damage + goal.threshold : attack.damage / attack.turn;
            if (goal.barbarian) attack.profit = static_cast<int>(float(attack.profit) * 0.8f);
            best = std::max(best, attack.profit);
        }
        return static_cast<unsigned int>(best);
    };
    const auto setup = [](IntVector&) {};
    const auto unitWeight = [](unsigned int, unsigned int) { return 1u; };
    const auto plotCapacity = [](unsigned int) { return 1u; };
    const auto assign = [&](unsigned int unit, int plot, int oldPlot, int) {
        if (oldPlot >= 0) {
            PlotInfo& previous = potentialAttacks[static_cast<unsigned int>(oldPlot)];
            for (const AttackInfo& attack : previous.attacks) {
                if (attack.unit != static_cast<int>(unit)) continue;
                TargetDamageInfo& goal = targetDamageInfo[attack.target];
                auto assigned = std::find(goal.assigned.begin(), goal.assigned.end(), static_cast<int>(unit));
                if (assigned == goal.assigned.end()) continue;
                goal.assigned.erase(assigned);
                if (attack.turn == 1) goal.damage -= attack.damage;
            }
            previous.assignedUnit = -1;
            previous.assignedTarget = -1;
        }

        PlotInfo& destination = potentialAttacks[static_cast<unsigned int>(plot)];
        const int displaced = destination.assignedUnit;
        if (displaced >= 0) {
            for (const AttackInfo& attack : destination.attacks) {
                if (attack.unit != displaced || attack.target != destination.assignedTarget) continue;
                TargetDamageInfo& goal = targetDamageInfo[attack.target];
                auto assigned = std::find(goal.assigned.begin(), goal.assigned.end(), displaced);
                if (assigned != goal.assigned.end()) {
                    goal.assigned.erase(assigned);
                    if (attack.turn == 1) goal.damage -= attack.damage;
                }
                break;
            }
        }
        const AttackInfo* bestAttack = nullptr;
        for (const AttackInfo& attack : destination.attacks) {
            if (attack.unit == static_cast<int>(unit) &&
                (!bestAttack || bestAttack->profit < attack.profit))
                bestAttack = &attack;
        }
        if (bestAttack) {
            TargetDamageInfo& goal = targetDamageInfo[bestAttack->target];
            goal.assigned.push_back(static_cast<int>(unit));
            if (bestAttack->turn == 1) goal.damage += bestAttack->damage;
            destination.assignedUnit = static_cast<int>(unit);
            destination.assignedTarget = bestAttack->target;
        }
        return displaced;
    };
    const auto singleKnapsack = [](IntVector weights, IntVector profits, unsigned int capacity) {
        IntVector selected(weights.size(), 0);
        if (capacity) {
            const auto best = std::max_element(profits.begin(), profits.end());
            if (best != profits.end() && *best > 0) selected[best - profits.begin()] = 1;
        }
        return selected;
    };
    const IntVector assignments = generalized_assignment(
        units.size(), potentialAttacks.size(), setup, profit, unitWeight, plotCapacity,
        assign, singleKnapsack, 1);

    for (uint i = 0; i < units.size(); ++i) {
        if (assignments[i] < 0) continue;
        CombatOrders& order = orders[i];
        const PlotInfo& position = potentialAttacks[static_cast<uint>(assignments[i])];
        for (const AttackInfo& attack : position.attacks) {
            if (attack.unit != static_cast<int>(i)) continue;
            const TargetDamageInfo& goal = targetDamageInfo[attack.target];
            if (std::find(goal.assigned.begin(), goal.assigned.end(), static_cast<int>(i)) ==
                goal.assigned.end())
                continue;
            order.SourceUnit.Set(units[i]->GetComponentID());
            order.MovePosition = position.location;
            order.CurrentPosition = units[i]->GetLocation();
            order.AttackPosition = attack.turn == 1 ? goal.location : PlotCoord();
            order.MoveIndex = 1;
            order.MyDamage = units[i]->GetDamage();
            order.TargetIsReligious = goal.religious;
            order.TargetMustBeCaptured = goal.capture;
            order.TargetMustBePlundered = goal.plunder;
            break;
        }
    }

    const Map::Instance* map = Context::Globals::GetMap();
    const auto orderSort = [map](const CombatOrders& left, const CombatOrders& right) {
        if (left.MovePosition.IsValid() != right.MovePosition.IsValid())
            return left.MovePosition.IsValid();
        if (left.CurrentPosition.IsValid() != right.CurrentPosition.IsValid())
            return !left.CurrentPosition.IsValid();
        if (left.MovePosition.IsValid() && left.MovePosition == right.CurrentPosition) return false;
        if (left.CurrentPosition.IsValid() && left.CurrentPosition == right.MovePosition) return true;
        const int leftDistance = map->GetPlotDistance(left.CurrentPosition, left.MovePosition);
        const int rightDistance = map->GetPlotDistance(right.CurrentPosition, right.MovePosition);
        if (leftDistance != rightDistance) return leftDistance < rightDistance;
        if (left.MyDamage != right.MyDamage) return left.MyDamage < right.MyDamage;
        return left.SourceUnit.GetID() < right.SourceUnit.GetID();
    };
    eastl::stable_sort(orders.begin(), orders.end(), orderSort);
}

// Linux XP2 RVA 0x219e910
void Tactical::ExecuteAttack(const CombatOrderVector& orders) {
    const Map::Instance* map = Context::Globals::GetMap();
    const Map::UnitContainer& mapUnits = map->GetUnits();
    const Player::Units& unitList = m_pPlayer->GetUnits();
    for (const CombatOrders& order : orders) {
        if (order.MoveIndex < 0) continue;
        Unit::Instance* unit = unitList.Find(order.SourceUnit.GetID());
        if (!unit || unit->IsDelayedDeath()) continue;
        if (unit->GetLocation() != order.MovePosition) {
            Unit::Operations::Manager::Edit().Add(
                unit, Unit::Operations::SwapUnits::MakeRequest(order.MovePosition.x, order.MovePosition.y, 0),
                Unit::Operations::USE_REQUEST);
            if (unit->GetLocation() != order.MovePosition) {
                const Map::ComponentIDFixedVector& plotUnits =
                    mapUnits.GetUnits(order.MovePosition, unit->GetLocationLayer());
                if (Unit::Placement::HasVisibleEnemyUnit(m_pPlayer->GetID(), plotUnits)) continue;
                if (Unit::Placement::GetFriendlyUnitsOfTypeCount(unit->GetFormation(), plotUnits, false)) continue;
                Unit::Operations::Request request =
                    Unit::Operations::MoveTo::MakeRequest(order.MovePosition.x, order.MovePosition.y, 0);
                Unit::Operations::Manager::Edit().Add(unit, request, Unit::Operations::USE_REQUEST);
            }
        }
    }

    for (const CombatOrders& order : orders) {
        if (order.MoveIndex < 0 || order.TargetMustBeCaptured) continue;
        Unit::Instance* unit = unitList.Find(order.SourceUnit.GetID());
        if (!unit || unit->IsDelayedDeath() || !unit->CanMove() || unit->GetBombardCombat() <= 0) continue;
        if (order.AttackPosition.IsValid()) {
            Unit::Operations::Request request;
            Unit::Operations::RangeAttack::MakeRequest(order.AttackPosition, &request);
            Unit::Operations::Manager::Edit().Add(unit, request, Unit::Operations::USE_REQUEST);
        }
        if (order.TargetMustBePlundered) {
            Unit::Commands::Request request = Unit::Commands::PlunderTradeRoute::MakeRequest();
            if (Unit::Commands::Manager::Edit().CanStart(unit, request, false, nullptr))
                Unit::Commands::Manager::Edit().Start(unit, request);
        }
        if (order.TargetIsReligious) {
            Unit::Commands::Request request = Unit::Commands::CondemnHeretic::MakeRequest();
            if (Unit::Commands::Manager::Edit().CanStart(unit, request, false, nullptr))
                Unit::Commands::Manager::Edit().Start(unit, request);
        }
        unit->FinishMoves();
        unit->SetProcessedTurn(true);
        RemoveUnitFromTurnList(unit->GetID());
    }

    for (const CombatOrders& order : orders) {
        if (order.MoveIndex < 0 || order.TargetMustBeCaptured) continue;
        Unit::Instance* unit = unitList.Find(order.SourceUnit.GetID());
        bool preferMelee = false;
        if (unit->GetCombat(false) > unit->GetRangedCombat()) {
            preferMelee = unit->GetAiPlanner() &&
                          unit->GetAiPlanner()->CanReach(order.AttackPosition, 1, false, 0, nullptr);
        }
        if (unit->IsDelayedDeath() || !unit->CanMove() || unit->GetRangedCombat() <= 0 || preferMelee)
            continue;
        if (order.AttackPosition.IsValid()) {
            Unit::Operations::Request request;
            Unit::Operations::RangeAttack::MakeRequest(order.AttackPosition, &request);
            Unit::Operations::Manager::Edit().Add(unit, request, Unit::Operations::USE_REQUEST);
        }
        if (order.TargetMustBePlundered) {
            Unit::Commands::Request request = Unit::Commands::PlunderTradeRoute::MakeRequest();
            if (Unit::Commands::Manager::Edit().CanStart(unit, request, false, nullptr))
                Unit::Commands::Manager::Edit().Start(unit, request);
        }
        if (order.TargetIsReligious) {
            Unit::Commands::Request request = Unit::Commands::CondemnHeretic::MakeRequest();
            if (Unit::Commands::Manager::Edit().CanStart(unit, request, false, nullptr))
                Unit::Commands::Manager::Edit().Start(unit, request);
        }
        unit->FinishMoves();
        unit->SetProcessedTurn(true);
        RemoveUnitFromTurnList(unit->GetID());
    }

    for (const CombatOrders& order : orders) {
        if (order.MoveIndex < 0) continue;
        Unit::Instance* unit = unitList.Find(order.SourceUnit.GetID());
        if (!unit || unit->IsDelayedDeath()) continue;
        if (order.AttackPosition.IsValid()) {
            Unit::Operations::Request request;
            Unit::Operations::MoveTo::MakeRequest(order.AttackPosition, &request);
            request.pkParameters->SetModifiers(0x10);
            Unit::Operations::Manager::Edit().Add(unit, request, Unit::Operations::USE_REQUEST);
        }
        if (order.TargetMustBePlundered) {
            Unit::Commands::Request request = Unit::Commands::PlunderTradeRoute::MakeRequest();
            if (Unit::Commands::Manager::Edit().CanStart(unit, request, false, nullptr))
                Unit::Commands::Manager::Edit().Start(unit, request);
        }
        if (order.TargetIsReligious) {
            Unit::Commands::Request request = Unit::Commands::CondemnHeretic::MakeRequest();
            if (Unit::Commands::Manager::Edit().CanStart(unit, request, false, nullptr))
                Unit::Commands::Manager::Edit().Start(unit, request);
        }
        unit->FinishMoves();
        unit->SetProcessedTurn(true);
        RemoveUnitFromTurnList(unit->GetID());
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

// Linux XP2 RVA 0x2196920
void Tactical::PlotBarbarianCampMoves() {
    Interfaces::ILogFile1* log =
        Context::Globals::GetLogging()->GetLogFile(AI_TACTICAL_LOGGING);
    auto it = m_pPlayer->GetTargets().begin();
    for (; it != m_pPlayer->GetTargets().end(); ++it) {
        if (it->TargetType != TARGET_BARBARIAN_CAMP) continue;

        const Map::Instance* map = Context::Globals::GetMap();
        const Map::Plot::Instance* plot = map->GetPlot(it->Location);
        if (!plot) continue;
        if (!FindClosestUnit(plot, 2, UnitAITypes{-1})) continue;

        if (log && log->IsEnabled()) {
            log->Message("%d, %d, %s, %s, , %s (%d), AT: %d %d",
                         Context::Globals::GetGame()->GetCurrentGameTurn(),
                         m_pPlayer->GetID(), "Barb. Camp Attack",
                         Targets::TargetName(TARGET_BARBARIAN_CAMP),
                         Definitions::GetUnitDefinitions()
                             .At(uint(m_UnitsForMove[0].GetUnitType()))
                             ->GetUnitType(),
                         m_UnitsForMove[0].GetID(), plot->GetLocation().x,
                         plot->GetLocation().y);
        }
        ExecuteMoveToPlot(it->Location, true);
    }
}

// Linux XP2 RVA 0x21977f0
void Tactical::PlotGoodyHutMoves() {
    Interfaces::ILogFile1* log =
        Context::Globals::GetLogging()->GetLogFile(AI_TACTICAL_LOGGING);
    auto it = m_pPlayer->GetTargets().begin();
    for (; it != m_pPlayer->GetTargets().end(); ++it) {
        if (it->TargetType != TARGET_GOODY_HUT) continue;

        const Map::Instance* map = Context::Globals::GetMap();
        const Map::Plot::Instance* plot = map->GetPlot(it->Location);
        if (!FindUnitsInStrikingDistance(plot, 2, false, false, UnitAITypes{-1}))
            continue;

        if (log && log->IsEnabled()) {
            log->Message("%d, %d, %s, %s, %s, %s (%d), Available Units: %d",
                         Context::Globals::GetGame()->GetCurrentGameTurn(),
                         m_pPlayer->GetID(), "Get Goody Hut",
                         Targets::TargetName(TARGET_GOODY_HUT), "Goody Hut",
                         Definitions::GetUnitDefinitions()
                             .At(uint(m_UnitsForMove[0].GetUnitType()))
                             ->GetUnitType(),
                         m_UnitsForMove[0].GetID(), m_UnitsForMove.size());
        }
        ExecuteMoveToPlot(it->Location, false);
    }
}

// Linux XP2 RVA 0x21987b0
void Tactical::PlotWanderMoves() {
    const Map::Instance* pMap = Context::Globals::GetMap();
    Player::Units& kUnitList = m_pPlayer->EditUnits();
    const ImprovementTypes eCamp =
        pMap->GetImprovementBuilder().GetBarbarianCampImprovement();
    (void)eCamp;
    const InfluenceMap& influenceMap = m_pPlayer->GetInfluenceMap();
    const Map::Player::Visibility::Instance& visibility =
        Context::Globals::GetPlayerVisibility(m_pPlayer->GetID());
    Random::RandomNumberDelegate fcn = fastdelegate::MakeDelegate(
        Context::Globals::GetGame(), &Game::Instance::GetRandNum);
    Interfaces::ILogFile1* log =
        Context::Globals::GetLogging()->GetLogFile(AI_TACTICAL_LOGGING);

    IdList::const_iterator it = m_CurrentTurnUnits.begin();
    const IdList::const_iterator turnEnd = m_CurrentTurnUnits.end();
    for (; it != turnEnd; ++it) {
        Unit::Instance* pUnit = kUnitList.Find(*it);
        if (!pUnit || static_cast<int>(pUnit->GetAIType()) < 3 ||
            pUnit->HasProcessedTurn())
            continue;

        Utilities::WeightedVector<PlotCoord, 1> kTargetList;
        const Planning::Instance* planning = pUnit->GetAiPlanner();
        if (planning) {
            const uint uiLayerID = pUnit->GetLocationLayer();
            const Map::UnitContainer& mapUnits = Context::Globals::GetMap()->GetUnits();
            for (const Planning::Instance::MoveInformation& goal : *planning) {
                if (goal.NumTurns != 1) continue;
                const Map::ComponentIDFixedVector& plotUnits =
                    mapUnits.GetUnits(goal.ReachablePosition, uiLayerID);
                if (Unit::Placement::HasVisibleEnemyUnit(m_pPlayer->GetID(), plotUnits))
                    continue;
                if (Unit::Placement::GetFriendlyUnitsOfTypeCount(
                        pUnit->GetFormation(), plotUnits, false) != 0)
                    continue;

                int weight = 2;
                if (influenceMap.GetInfluence(goal.ReachablePosition) != 0)
                    weight = plotUnits.size() == 0 ? 1 : 4;
                if (visibility.IsRevealed(goal.ReachablePosition) &&
                    plotUnits.size() == 0)
                    weight *= 2;
                kTargetList.push_back(goal.ReachablePosition, weight);
            }
        }

        if (kTargetList.size() > 0) {
            const PlotCoord kTarget =
                kTargetList.ChooseAtRandom(&fcn, "Random Direction");
            Unit::Operations::Manager::Edit().Add(
                pUnit,
                Unit::Operations::MoveTo::MakeRequest(kTarget.x, kTarget.y, 0),
                Unit::Operations::USE_REQUEST);
            if (log && log->IsEnabled()) {
                log->Message("%d, %d, %s, , , %s (%d), Move To: %d %d",
                             Context::Globals::GetGame()->GetCurrentGameTurn(),
                             m_pPlayer->GetID(), "Wander",
                             Definitions::GetUnitDefinitions()
                                 .At(uint(pUnit->GetType()))
                                 ->GetUnitType(),
                             pUnit->GetID(), kTarget.x, kTarget.y);
            }
        }
        pUnit->FinishMoves();
        pUnit->SetProcessedTurn(true);
    }
}

// Linux XP2 RVA 0x21998f0
void Tactical::PlotAttackDistrictMoves() {
    Interfaces::ILogFile1* log =
        Context::Globals::GetLogging()->GetLogFile(AI_TACTICAL_LOGGING);
    auto it = m_pPlayer->GetTargets().begin();
    for (; it != m_pPlayer->GetTargets().end(); ++it) {
        if (it->TargetType != TARGET_ENEMY_COMBAT_DISTRICT) continue;
        const District::Instance* enemy = City::CManager::GetDistrict(it->TargetId);
        if (!enemy) continue;
        if (!FindUnitsInStrikingDistance(enemy->GetPlot(), 2, true, true,
                                         UnitAITypes{-1}))
            continue;

        UnitList units;
        units.reserve(m_UnitsForMove.size());
        for (const TacticalUnit& tacUnit : m_UnitsForMove) {
            const Player::Units& unitList = m_pPlayer->GetUnits();
            units.push_back(unitList.Find(tacUnit.GetID()));
        }

        CombatOrderVector orders;
        const Map::Instance* map = Context::Globals::GetMap();
        const PlotCoord& enemyLocation = enemy->GetLocation();
        PlanCombatMoves(
            units,
            m_pPlayer->GetTargets().GetTargetList().Filter(
                // Linux XP2 RVA 0x21a12c0
                [map, enemyLocation](const AiTarget& candidate) {
                    return candidate.TargetType == TARGET_ENEMY_COMBAT_DISTRICT &&
                           map->GetPlotDistance(enemyLocation, candidate.Location) < 6;
                }),
            orders, false, true);

        if (log && log->IsEnabled()) {
            for (const CombatOrders& order : orders) {
                if (order.MoveIndex < 0) continue;
                const Player::Units& unitList = m_pPlayer->GetUnits();
                const Unit::Instance* tacUnit = unitList.Find(order.SourceUnit.GetID());
                const char* districtType =
                    Definitions::GetDistrictDefinitions()
                        .At(uint(enemy->GetType()))
                        ->GetDistrictType();
                const int districtID = enemy->GetID();
                log->Message(
                    "%d, %d, %s, %s, %s (%d), %s (%d), Expected Damage: %d",
                    Context::Globals::GetGame()->GetCurrentGameTurn(),
                    m_pPlayer->GetID(), "Attack City District",
                    Targets::TargetName(TARGET_ENEMY_COMBAT_DISTRICT),
                    Definitions::GetUnitDefinitions()
                        .At(uint(tacUnit->GetType()))
                        ->GetUnitType(),
                    tacUnit->GetID(), districtType, districtID,
                    order.ExpectedDamage);
            }
        }
        ExecuteAttack(orders);
    }
}

// Linux XP2 RVA 0x2199cf0
void Tactical::PlotAirAssaultMoves() {
    const Player::Units& unitList = m_pPlayer->GetUnits();
    const Targets& targets = m_pPlayer->GetTargets();
    const Map::Instance* map = Context::Globals::GetMap();
    Interfaces::ILogFile1* log =
        Context::Globals::GetLogging()->GetLogFile(AI_TACTICAL_LOGGING);

    IdList::const_iterator it = m_CurrentTurnUnits.begin();
    const IdList::const_iterator turnEnd = m_CurrentTurnUnits.end();
    for (; it != turnEnd; ++it) {
        Unit::Instance* unit = unitList.Find(*it);
        if (!unit || unit->IsDelayedDeath() ||
            !(unit->GetMovesRemaining() > FixedPointT<8u>(0)) ||
            unit->GetDomain() != DomainTypes{1})
            continue;

        PlotCoord attackAt;
        int bestDistance = -1;
        int bestPriority = 0;
        auto targetIt = targets.begin();
        const auto targetEnd = targets.end();
        for (; targetIt != targetEnd; ++targetIt) {
            const AiTarget& target = *targetIt;
            const int distance =
                map->GetPlotDistance(unit->GetLocation(), target.Location);
            if (distance > unit->GetRange()) continue;

            int priority;
            if (target.TargetType == TARGET_ENEMY_COMBAT_DISTRICT ||
                target.TargetType == TARGET_ENEMY_PASSIVE_DISTRICT) {
                if (!target.IsCurrentlyVisible) continue;
                if (bestPriority >= 4) {
                    if (bestPriority != 4) continue;
                    if (bestDistance >= 0 && bestDistance <= distance) {
                        bestPriority = 4;
                        continue;
                    }
                }
                if (unit->GetBombardCombat() <= unit->GetRangedCombat())
                    continue;
                priority = 4;
            } else if (target.TargetType == TARGET_ENEMY_IMPROVEMENT) {
                if (!target.IsCurrentlyVisible) continue;
                if (bestPriority >= 3) {
                    if (bestPriority != 3) continue;
                    if (bestDistance >= 0 && bestDistance <= distance) {
                        bestPriority = 3;
                        continue;
                    }
                }
                if (unit->GetBombardCombat() <= unit->GetRangedCombat())
                    continue;
                priority = 3;
            } else if (target.TargetType == TARGET_AIR_UNIT) {
                if (bestPriority >= 2) {
                    if (bestPriority != 2) continue;
                    if (bestDistance >= 0 && bestDistance <= distance) {
                        bestPriority = 2;
                        continue;
                    }
                }
                if (unit->GetBombardCombat() > unit->GetRangedCombat())
                    continue;
                priority = 2;
            } else if (target.TargetType >= TARGET_LOW_PRIORITY_UNIT &&
                       target.TargetType <= TARGET_HIGH_PRIORITY_UNIT) {
                if (bestPriority > 0) {
                    if (bestPriority != 1) continue;
                    if (bestDistance >= 0 && bestDistance <= distance) {
                        bestPriority = 1;
                        continue;
                    }
                }
                priority = 1;
            } else {
                continue;
            }

            bestPriority = priority;
            attackAt = target.Location;
            bestDistance = distance;
        }

        if (attackAt.IsValid()) {
            if (log && log->IsEnabled()) {
                log->Message("%d, %d, %s, , , %s (%d), Air Assault at: %d %d",
                             Context::Globals::GetGame()->GetCurrentGameTurn(),
                             m_pPlayer->GetID(), "AIR: Deploy",
                             Definitions::GetUnitDefinitions()
                                 .At(uint(unit->GetType()))
                                 ->GetUnitType(),
                             unit->GetID(), attackAt.x, attackAt.y);
            }
            Unit::Operations::Request req;
            Unit::Operations::AirAttack::MakeRequest(attackAt, &req);
            Unit::Operations::Manager::Edit().Add(
                unit, req, Unit::Operations::USE_REQUEST);
            unit->FinishMoves();
            unit->SetProcessedTurn(true);
        }
        unit->FinishMoves();
        unit->SetProcessedTurn(true);
    }
}

// Linux XP2 RVA 0x219a1e0
void Tactical::PlotAirDeployMoves() {
    const Player::Units& unitList = m_pPlayer->GetUnits();
    const Map::Instance* map = Context::Globals::GetMap();
    Interfaces::ILogFile1* log =
        Context::Globals::GetLogging()->GetLogFile(AI_TACTICAL_LOGGING);

    IdList::const_iterator it = m_CurrentTurnUnits.begin();
    const IdList::const_iterator turnEnd = m_CurrentTurnUnits.end();
    for (; it != turnEnd; ++it) {
        Unit::Instance* unit = unitList.Find(*it);
        if (!unit || unit->IsDelayedDeath() ||
            !(unit->GetMovesRemaining() > FixedPointT<8u>(0)) ||
            unit->GetDamage() != 0 || unit->GetDomain() != DomainTypes{1})
            continue;

        ObjectPairing::Manager& pairing = ObjectPairing::Manager::GetInstance();
        if (pairing.GetParent(unit->GetComponentID()).IsInvalid()) continue;
        if (std::strcmp(unit->GetDefinition()->GetPromotionClass(),
                        "PROMOTION_CLASS_AIR_BOMBER") == 0)
            continue;

        const PlayerTypes owner = m_pPlayer->GetID();
        PlotCoord defenseLocation;
        const Map::Plot::Instance* plot = unit->GetPlot();
        const uint range = unit->GetRange();
        auto undefendedDistrict =
            // Linux XP2 RVA 0x21a1560
            [owner, &defenseLocation](const Map::Plot::Instance* mapPlot) {
                if (defenseLocation.IsValid()) return;
                if (mapPlot->GetCityAttributes().GetDistrictType() ==
                    DistrictTypes{-1})
                    return;
                const PlotCoord location = mapPlot->GetLocation();
                if (Combat::Manager::GetBestInterceptor(
                        location, nullptr, owner, PlayerTypes{-1}, nullptr, 0))
                    return;
                defenseLocation = mapPlot->GetLocation();
            };
        map->IterateNeighbors(plot, range, undefendedDistrict);
        if (!defenseLocation.IsValid()) continue;

        if (log && log->IsEnabled()) {
            log->Message("%d, %d, %s, , , %s (%d), Move To: %d %d",
                         Context::Globals::GetGame()->GetCurrentGameTurn(),
                         m_pPlayer->GetID(), "AIR: Deploy",
                         Definitions::GetUnitDefinitions()
                             .At(uint(unit->GetType()))
                             ->GetUnitType(),
                         unit->GetID(), defenseLocation.x,
                         defenseLocation.y);
        }
        Unit::Operations::Request req;
        Unit::Operations::Deploy::MakeRequest(defenseLocation, &req);
        Unit::Operations::Manager::Edit().Add(
            unit, req, Unit::Operations::USE_REQUEST);
        unit->FinishMoves();
        unit->SetProcessedTurn(true);
    }
}

// Linux XP2 RVA 0x219a540
void Tactical::PlotAirRebaseMoves() {
    const Player::Units& unitList = m_pPlayer->GetUnits();
    const Map::Instance* map = Context::Globals::GetMap();
    Interfaces::ILogFile1* log =
        Context::Globals::GetLogging()->GetLogFile(AI_TACTICAL_LOGGING);

    IdList::const_iterator it = m_CurrentTurnUnits.begin();
    for (; it != m_CurrentTurnUnits.end(); ++it) {
        Unit::Instance* unit = unitList.Find(*it);
        if (!unit || unit->IsDelayedDeath() ||
            unit->GetDomain() != DomainTypes{1} ||
            !(unit->GetMovesRemaining() > FixedPointT<8u>(0)))
            continue;

        PlotCoord preferredRebase;
        const int damage = unit->GetDamage();
        const int maxDamage = unit->GetMaxDamage();
        eastl::vector<uint, eastl::allocator> targetPlots;
        targetPlots.reserve(0x40);
        Rules::Movement::Get().GetReBaseLocations(unit, unit->GetPlot(),
                                                  targetPlots);

        int minDistance = -1;
        bool mustRebase = false;
        for (uint& plotIndex : targetPlots) {
            const Map::Plot::Instance* const& mapPlot = map->GetPlot(plotIndex);
            const Player::CityID cityId =
                mapPlot->GetCityAttributes().GetOwningCity();
            if (!cityId.IsValid()) continue;
            const City::Instance* const city = City::CManager::GetCity(cityId);
            if (!city) continue;

            bool cityHasAircraft = false;
            for (uint district : city->GetDistricts()) {
                const Player::ComponentID districtChild(
                    city->GetOwner(), district, Player::ComponentID::DISTRICT);
                ObjectPairing::Manager& kPairingMgr =
                    ObjectPairing::Manager::GetInstance();
                const ObjectPairing::IDArray& children =
                    kPairingMgr.GetChildren(districtChild);
                for (const Player::ComponentID& districtChild : children) {
                    if (districtChild.GetType() != Player::ComponentID::UNIT)
                        continue;
                    const Unit::Instance* const childUnit =
                        Unit::CManager::GetUnit(districtChild);
                    if (childUnit && childUnit->GetDomain() == DomainTypes{1}) {
                        cityHasAircraft = true;
                        break;
                    }
                }
                if (cityHasAircraft) break;
            }

            const UnitPromotionClassTypes fighterClass =
                GameCore::Types::GetIndex(
                static_cast<UnitPromotionClassTypes>(
                    Utilities::MakeHash("PROMOTION_CLASS_AIR_FIGHTER")));
            const int numFighters =
                m_pPlayer->GetStats().GetNumUnitsOfPromotionClass(fighterClass);
            int numCitiesUnderThreat = 0;
            for (const City::Instance& playerCity : m_pPlayer->GetCities()) {
                if (playerCity.GetCityBuildAI().IsUnderThreat())
                    ++numCitiesUnderThreat;
            }

            const bool cityUnderThreat = city->GetCityBuildAI().IsUnderThreat();
            const Player::ComponentID currentCity =
                unit->GetPlot()->GetCityAttributes().GetOwningCity();
            if (numFighters >= numCitiesUnderThreat && !cityHasAircraft &&
                cityUnderThreat && cityId != currentCity) {
                preferredRebase = mapPlot->GetLocation();
                mustRebase = true;
            } else {
                const int distance =
                    map->GetPlotDistance(mapPlot->GetIndex(),
                                         unit->GetPlot()->GetIndex());
                if (minDistance >= 0 && distance >= minDistance) continue;
                preferredRebase = mapPlot->GetLocation();
                minDistance = distance;
            }
            if (mustRebase) break;
        }

        if (static_cast<float>(damage) <
            static_cast<float>(maxDamage) * 0.5f)
            continue;
        if (!preferredRebase.IsValid()) continue;

        if (log && log->IsEnabled()) {
            log->Message("%d, %d, %s, , , %s (%d), %d %d",
                         Context::Globals::GetGame()->GetCurrentGameTurn(),
                         m_pPlayer->GetID(), "AIR: Rebase",
                         Definitions::GetUnitDefinitions()
                             .At(uint(unit->GetType()))
                             ->GetUnitType(),
                         unit->GetID(), preferredRebase.x,
                         preferredRebase.y);
        }
        Unit::Operations::Request req;
        Unit::Operations::ReBase::MakeRequest(preferredRebase, &req);
        Unit::Operations::Manager::Edit().Add(
            unit, req, Unit::Operations::USE_REQUEST);
        unit->FinishMoves();
        unit->SetProcessedTurn(true);
    }
}

// Linux XP2 RVA 0x219aba0
void Tactical::PlotLeaderFormationMoves() {
    m_UnitsForMove.clear();
    Interfaces::ILogFile1* log =
        Context::Globals::GetLogging()->GetLogFile(AI_TACTICAL_LOGGING);
    IdList::const_iterator it = m_CurrentTurnUnits.begin();
    for (; it != m_CurrentTurnUnits.end(); ++it) {
        const Player::Units& unitList = m_pPlayer->GetUnits();
        Unit::Instance* unit = unitList.Find(*it);
        if (!unit || unit->IsDelayedDeath() ||
            !unit->GetGreatPerson().IsGreatPerson() ||
            unit->GetFormation()->GetUnits().size() != 1)
            continue;
        const Planning::Instance* aiPlanner = unit->GetAiPlanner();
        if (!aiPlanner) continue;

        const Unit::Instance* bestUnit = nullptr;
        const Map::Plot::Instance* bestPlot = nullptr;
        int bestCombatValue = 0;
        int bestDistance = 0;
        for (const Unit::Instance& combatUnit : m_pPlayer->GetUnits()) {
            if (combatUnit.IsDelayedDeath() ||
                !combatUnit.GetLocation().IsValid())
                continue;
            if (combatUnit.GetAiController() != UINT32_MAX &&
                combatUnit.GetAiController() != m_controlId.get())
                continue;
            if (combatUnit.GetDomain() != unit->GetDomain() ||
                combatUnit.GetCombat(false) <= 0 ||
                !combatUnit.GetFormation()->IncludesUnitOfClass(
                    unit->GetFormationClass()))
                continue;

            if (aiPlanner->CanReach(combatUnit.GetLocation(), 2, false, 0,
                                    nullptr)) {
                const int combat = combatUnit.GetCombat(false);
                if (bestUnit && combat <= bestCombatValue) continue;
                bestUnit = &combatUnit;
                bestCombatValue = combat;
                bestPlot = combatUnit.GetPlot();
            } else {
                if (bestCombatValue != 0 && bestUnit) continue;
                const int distance = Context::Globals::GetMap()->GetPlotDistance(
                    combatUnit.GetLocation(), unit->GetLocation());
                if (bestUnit && distance >= bestDistance) continue;
                bestUnit = &combatUnit;
                bestDistance = distance;
                bestPlot = combatUnit.GetPlot();
            }
        }

        if (bestUnit) {
            TacticalUnit tacUnit;
            tacUnit.SetID(unit->GetID());
            tacUnit.SetUnitType(unit->GetType());
            tacUnit.SetAuxIntData(bestUnit->GetID());
            tacUnit.SetTarget(bestPlot);
            m_UnitsForMove.push_back(tacUnit);
            if (log && log->IsEnabled()) {
                log->Message("%d, %d, %s, , , %s (%d), %d %d",
                             Context::Globals::GetGame()->GetCurrentGameTurn(),
                             m_pPlayer->GetID(), "Leader Formation",
                             Definitions::GetUnitDefinitions()
                                 .At(uint(unit->GetType()))
                                 ->GetUnitType(),
                             unit->GetID(), bestPlot->GetX(),
                             bestPlot->GetY());
            }
        }
    }
    if (m_UnitsForMove.size()) ExecuteLeaderFormationMoves();
}

// Linux XP2 RVA 0x219c9d0
void Tactical::ExecuteMoveToPlot(PlotCoord kLocation, bool bSaveMoves) {
    ExecuteMoveToPlot(m_UnitsForMove[0].GetID(), kLocation, bSaveMoves);
}

} // namespace GameCore::AI

namespace GameCore::AI {

// Linux XP2 RVA 0x21a0590
void Tactical::ExecutePromotions() {
    for (::Types::Vector<TacticalUnit, ::Types::LinearAlloc::Default<1, 0>>::iterator it =
             m_UnitsForMove.begin(); it != m_UnitsForMove.end(); ++it) {
        Unit::Instance* unit = m_pPlayer->GetUnits().Find(it->GetID());
        if (!unit) continue;

        GameEffects::DatabaseUtility& databaseUtility =
            Context::Globals::GetGame()->GetGameEffects()->GetDatabaseUtility();
        const char* const modifierQuery = GameEffects::DatabaseUtility::GetUnitPromotionModifiersSql();
        const Unit::Experience& experience = unit->GetExperience();
        FixedPoint bestValue(0);
        const FixedPoint discount = m_pPlayer->GetGrandStrategicAI().GetPlayerDiscount();
        const Definition::UnitPromotionCollection& promotions = Definitions::GetUnitPromotionDefinitions();
        auto promotionIt = promotions.begin();
        const auto promotionEnd = promotions.end();
        if (promotionIt != promotionEnd) {
            UnitPromotionTypes bestPromotion = static_cast<UnitPromotionTypes>(-1);
            for (; promotionIt != promotionEnd; ++promotionIt) {
                const Definition::UnitPromotion* promotion = *promotionIt;
                const UnitPromotionTypes promotionType =
                    static_cast<UnitPromotionTypes>(promotion->GetCollectionIndex());
                if (!experience.CanEarnPromotion(promotionType, false)) continue;

                GameEffects::ModifierDefinitionReferenceList modifiers =
                    databaseUtility.GetModifierDefinitions(modifierQuery, promotion->GetUnitPromotionType());
                ::Types::Vector<ModifierAnalyzer, ::Types::LinearAlloc::Default<1, 0>> modifierList;
                modifierList.reserve(static_cast<unsigned>(modifiers.size()));
                for (GameEffects::ModifierDefinitionReferenceList::iterator modifierIt = modifiers.begin();
                     modifierIt != modifiers.end(); ++modifierIt) {
                    ModifierAnalyzer& analyzer = modifierList.emplace_back();
                    Context::Globals::GetGame()->GetGlobalAi().GetEffectAnalyzer()
                        .InitializeModifierAnalysis(*modifierIt, analyzer);
                }

                const int horizon = Context::Globals::GetGame()->GetGlobalAi().GetHorizon(ValueHorizon::SHORT);
                const FixedPoint value = ValueManager::Value(
                    promotionType, discount, 0, horizon, *unit, &modifierList);
                if (value > bestValue) {
                    bestValue = value;
                    bestPromotion = promotionType;
                }
            }

            if (bestPromotion != static_cast<UnitPromotionTypes>(-1)) {
                Unit::Operations::Manager::Edit().Clear(unit);
                Unit::Commands::Request request;
                Unit::Commands::Promote::MakeRequests(bestPromotion, &request);
                Unit::Commands::Manager& commands = Unit::Commands::Manager::Edit();
                if (commands.CanStart(unit, request, false, nullptr)) commands.Start(unit, request);
                unit->SetProcessedTurn(true);
                RemoveUnitFromTurnList(unit->GetID());
            }
        }
    }
}

// Linux XP2 RVA 0x219d470
void Tactical::ExecuteCampDefense(const PlotCoord& campLocation) {
    const Player::Units& units = m_pPlayer->GetUnits();
    const Map::Instance* map = Context::Globals::GetMap();

    for (TacticalUnit tacticalUnit : m_UnitsForMove) {
        Unit::Instance* unit = units.Find(tacticalUnit.GetID());
        const int unitRange = unit->GetRange();
        if (!unit || unit->IsDelayedDeath()) continue;

        const Planning::Instance* planner = unit->GetAiPlanner();
        const auto& potentialTargets = planner->GetPotentialTargets();
        const int highPriorityThreats = static_cast<int>(std::count_if(
            potentialTargets.begin(), potentialTargets.end(), [](const Planning::Instance::TargetInformation& target) {
                return target.TargetType == TARGET_HIGH_PRIORITY_UNIT && target.NumAttackPositions > 0;
            }));
        bool canLeaveCamp = std::find_if(
            potentialTargets.begin(), potentialTargets.end(), [](const Planning::Instance::TargetInformation& target) {
                return target.NumAttackPositions > 0 && target.ExpectedTargetReturnDamage[0] == 0;
            }) != potentialTargets.end();

        Unit::Instance* victim = nullptr;
        PlotCoord position;
        int bestDamage = 0;
        bool plunder = false;
        bool condemn = false;
        for (auto targetIt = potentialTargets.begin();
             targetIt != potentialTargets.end(); ++targetIt) {
            const Planning::Instance::TargetInformation& target = *targetIt;
            if ((!highPriorityThreats || !victim) &&
                (target.TargetType == TARGET_TRADER || target.TargetType == TARGET_RELIGIOUS_UNIT) &&
                unit->GetLocation() == target.TargetLocation) {
                victim = Unit::CManager::EditUnit(target.TargetId);
                position = unit->GetLocation();
                plunder = target.TargetType == TARGET_TRADER;
                condemn = target.TargetType == TARGET_RELIGIOUS_UNIT;
                continue;
            }
            if (target.TargetType != TARGET_HIGH_PRIORITY_UNIT || target.NumAttackPositions <= 0) continue;

            for (int index = 0; index < target.NumAttackPositions; ++index) {
                if (target.AttackTurn[index] > 2) continue;
                const int expectedLoss = target.ExpectedSelfDamage[index] + target.ExpectedReturnDamage[index];
                if (expectedLoss >= unit->GetMaxDamage() - unit->GetDamage()) continue;
                const bool atCamp = target.AttackPositions[index] == campLocation;
                if (victim && target.ExpectedDamage[index] <= bestDamage && !(canLeaveCamp && atCamp)) continue;

                const bool eliminatesLastThreat = highPriorityThreats == 1 && target.IsKillAttack[index] &&
                                                   target.AttackTurn[index] == 1;
                if (!eliminatesLastThreat) {
                    if (unitRange > 0) {
                        if (!atCamp) continue;
                    } else {
                        if (!canLeaveCamp && !atCamp) continue;
                        if (target.ExpectedTargetReturnDamage[index] &&
                            target.ExpectedSelfDamage[index] > target.ExpectedReturnDamage[index]) continue;
                    }
                }

                Unit::Instance* candidate = Unit::CManager::EditUnit(target.TargetId);
                if (!candidate || candidate->IsDelayedDeath() || !candidate->GetLocation().IsValid()) continue;
                victim = candidate;
                canLeaveCamp = !atCamp;
                bestDamage = target.ExpectedDamage[index];
                position = target.AttackPositions[index];
                plunder = false;
                condemn = false;
            }
        }

        if (!victim) {
            ExecuteMoveToPlot(tacticalUnit.GetID(), campLocation, false);
            continue;
        }
        if (unit->GetLocation() != position) ExecuteMoveToPlot(tacticalUnit.GetID(), position, true);
        if (plunder || condemn) {
            Unit::Commands::Request request = plunder
                ? Unit::Commands::PlunderTradeRoute::MakeRequest()
                : Unit::Commands::CondemnHeretic::MakeRequest();
            Unit::Commands::Manager& commands = Unit::Commands::Manager::Edit();
            if (commands.CanStart(unit, request, false, nullptr)) commands.Start(unit, request);
        } else {
            Unit::Operations::Request request;
            if (unitRange > 0) {
                Unit::Operations::RangeAttack::MakeRequest(victim->GetLocation(), &request);
            } else {
                Unit::Operations::MoveTo::MakeRequest(victim->GetLocation(), &request);
                request.pkParameters->SetModifiers(0x10);
            }
            Unit::Operations::Manager::Edit().Add(unit, request, Unit::Operations::USE_REQUEST);
        }
    }
}

// Linux XP2 RVA 0x21991a0
void Tactical::PlotWanderNearCityMoves() {
    const Map::Instance* map = Context::Globals::GetMap();
    const Player::Units& units = m_pPlayer->GetUnits();
    const InfluenceMap& influence = m_pPlayer->GetInfluenceMap();
    const Map::Player::Visibility::Instance& visibility =
        Context::Globals::GetPlayerVisibility(m_pPlayer->GetID());
    Random::RandomNumberDelegate random = fastdelegate::MakeDelegate(
        Context::Globals::GetGame(), &Game::Instance::GetRandNum);
    Interfaces::ILogFile1* log = Context::Globals::GetLogging()->GetLogFile(AI_TACTICAL_LOGGING);
    const Player::Cities& cities = m_pPlayer->GetCities();
    if (cities.GetList().Size() == 0) return;

    const bool major = m_pPlayer->IsMajor();
    const PlotCoord baseCityLocation = cities.begin()->GetLocation();
    for (IdList::const_iterator idIt = m_CurrentTurnUnits.begin();
         idIt != m_CurrentTurnUnits.end(); ++idIt) {
        Unit::Instance* unit = units.Find(*idIt);
        if (!unit || int(unit->GetAIType()) < 2) continue;
        const bool hasMoves = unit->GetMovesRemaining() > FixedPoint(0);
        if (major) {
            if (!hasMoves || int(unit->GetAIType()) != 4) continue;
        } else if (!hasMoves) {
            continue;
        }

        PlotCoord cityLocation = baseCityLocation;
        bool wantsGarrison = false;
        const Planning::Instance* planner = unit->GetAiPlanner();
        if (major) {
            const City::Instance* city = cities.Find(unit->GetBarbarianTribeIndex());
            if (!city) continue;
            cityLocation = city->GetLocation();
            wantsGarrison = city->GetCityBuildAI().DesiresGarrison(unit);
        }

        Utilities::WeightedVector<PlotCoord, 1> targets;
        if (wantsGarrison) {
            targets.push_back(cityLocation, 1);
        } else if (planner) {
            const unsigned layer = unit->GetLocationLayer();
            const Map::UnitContainer& mapUnits = map->GetUnits();
            for (auto moveIt = planner->begin();
                 moveIt != planner->end(); ++moveIt) {
                const Planning::Instance::MoveInformation& move = *moveIt;
                if (move.NumTurns != 1 || map->GetPlotDistance(cityLocation, move.ReachablePosition) > 5)
                    continue;
                const Map::ComponentIDFixedVector& plotUnits =
                    mapUnits.GetUnits(move.ReachablePosition, layer);
                if (Unit::Placement::HasVisibleEnemyUnit(m_pPlayer->GetID(), plotUnits)) continue;
                if (Unit::Placement::GetFriendlyUnitsOfTypeCount(unit->GetFormation(), plotUnits, false))
                    continue;

                int weight = influence.GetInfluence(move.ReachablePosition) == 0 ? 2 : 1;
                if (!plotUnits.empty()) weight = 4;
                if (visibility.IsRevealed(move.ReachablePosition) && !plotUnits.empty()) weight *= 2;
                targets.push_back(move.ReachablePosition, weight);
            }
        }

        PlotCoord destination;
        if (targets.size() > 0) {
            destination = targets.ChooseAtRandom(&random, "Wander Near City");
            Unit::Operations::Manager::Edit().Add(
                unit, Unit::Operations::MoveTo::MakeRequest(destination.x, destination.y, 0),
                Unit::Operations::USE_REQUEST);
        } else if (const Map::Plot::Instance* alternate =
                       Unit::Placement::FindAlternateLocation(unit, cityLocation, 3, false, {})) {
            destination = alternate->GetLocation();
            Unit::Operations::Manager::Edit().Add(
                unit, Unit::Operations::MoveTo::MakeRequest(destination.x, destination.y, 0x1000),
                Unit::Operations::USE_REQUEST);
        } else {
            Unit::Operations::Manager::Edit().Add(
                unit, Unit::Operations::Fortify::MakeRequest(), Unit::Operations::USE_REQUEST);
            destination = cityLocation;
        }

        if (log && log->IsEnabled()) {
            const char* const unitType = Definitions::GetUnitDefinitions().At(uint(unit->GetType()))
                ->GetUnitType();
            log->Message("%d, %d, %s, , , %s (%d), %d:%d",
                         Context::Globals::GetGame()->GetCurrentGameTurn(), m_pPlayer->GetID(),
                         wantsGarrison ? "Garrison" : "Wander", unitType, unit->GetID(),
                         destination.x, destination.y);
        }
        unit->FinishMoves();
        unit->SetProcessedTurn(true);
    }
}

// Linux XP2 RVA 0x219ca30
void Tactical::ExecuteAttack(const AiTarget& target, const Map::Plot::Instance* plot,
                             bool mustBeEqualAttack, bool mustSurvive) {
    const Map::Instance* map = Context::Globals::GetMap();
    const Player::Units& units = m_pPlayer->GetUnits();
    const bool defended = Combat::Manager::GetBestDefender(
        plot->GetLocation(), PlayerTypes{-1}, m_pPlayer->GetID(), nullptr, 0) != nullptr ||
        target.TargetType == TARGET_ENEMY_COMBAT_DISTRICT;

    const bool captureCivilian = target.TargetType == TARGET_CIVILIAN ||
                                 target.TargetType == TARGET_TRADER ||
                                 target.TargetType == TARGET_RELIGIOUS_UNIT;
    for (::Types::Vector<TacticalUnit, ::Types::LinearAlloc::Default<1, 0>>::iterator it =
             m_UnitsForMove.begin(); it != m_UnitsForMove.end(); ++it) {
        Unit::Instance* unit = units.Find(it->GetID());
        if (!unit || !unit->CanMove()) continue;
        if (captureCivilian && unit->GetLocation() != target.Location) {
            Unit::Operations::Request request;
            Unit::Operations::MoveTo::MakeRequest(target.Location, &request);
            Unit::Operations::Manager::Edit().Add(unit, request, Unit::Operations::USE_REQUEST);
        }
        if (unit->GetLocation() == target.Location) {
            if (target.TargetType == TARGET_TRADER) {
                Unit::Commands::Request request = Unit::Commands::PlunderTradeRoute::MakeRequest();
                if (Unit::Commands::Manager::Edit().CanStart(unit, request, false, nullptr))
                    Unit::Commands::Manager::Edit().Start(unit, request);
            } else if (target.TargetType == TARGET_RELIGIOUS_UNIT) {
                Unit::Commands::Request request = Unit::Commands::CondemnHeretic::MakeRequest();
                if (Unit::Commands::Manager::Edit().CanStart(unit, request, false, nullptr))
                    Unit::Commands::Manager::Edit().Start(unit, request);
            }
        }
    }

    if (defended) {
        for (::Types::Vector<TacticalUnit, ::Types::LinearAlloc::Default<1, 0>>::iterator it =
                 m_UnitsForMove.begin(); it != m_UnitsForMove.end(); ++it) {
            Unit::Instance* unit = units.Find(it->GetID());
            if (!unit || !unit->CanMove()) continue;
            if (mustSurvive && it->GetExpectedSelfDamage() * 2 + unit->GetDamage() >= unit->GetMaxDamage())
                continue;
            if (mustBeEqualAttack && it->GetExpectedSelfDamage() > it->GetExpectedTargetDamage()) continue;
            if (unit->GetRangedCombat() <= 0 && unit->GetBombardCombat() <= 0) continue;

            if (map->GetPlotDistance(unit->GetLocation(), plot->GetLocation()) > unit->GetRange()) {
                const Planning::Instance* planner = unit->GetAiPlanner();
                PlotCoord position;
                if (planner) {
                    const unsigned layer = unit->GetLocationLayer();
                    const Map::UnitContainer& mapUnits = map->GetUnits();
                    for (auto moveIt = planner->begin();
                         moveIt != planner->end(); ++moveIt) {
                        const Planning::Instance::MoveInformation& move = *moveIt;
                        if (move.NumTurns != 1 || !(move.MovesRemaining > FixedPoint(0)) ||
                            map->GetPlotDistance(move.ReachablePosition, plot->GetLocation()) > unit->GetRange())
                            continue;
                        const Map::ComponentIDFixedVector& occupants =
                            mapUnits.GetUnits(move.ReachablePosition, layer);
                        if (Unit::Placement::GetFriendlyUnitsOfTypeCount(unit->GetFormation(), occupants, false) !=
                            static_cast<uint>(move.ReachablePosition == unit->GetLocation())) continue;
                        position = move.ReachablePosition;
                        break;
                    }
                }
                if (!position.IsValid()) {
                    const Formation::Instance* formation = unit->GetFormation();
                    int ringRadius = unit->GetRange();
                    if (ringRadius <= 0) ringRadius = 1;
                    Map::GetInstance().IterateRing(
                        plot, uint(ringRadius), [&position, formation](const Map::Plot::Instance* ringPlot) {
                            if (position.IsValid()) return;
                            if (Formation::Movement::TestMoveTo(
                                    formation, ringPlot->GetLocation(), 0))
                                position = ringPlot->GetLocation();
                        });
                }
                if (position.IsValid()) {
                    Unit::Operations::Request request;
                    Unit::Operations::MoveTo::MakeRequest(position, &request);
                    Unit::Operations::Manager::Edit().Add(unit, request, Unit::Operations::USE_REQUEST);
                    unit->SetProcessedTurn(true);
                }
            }

            if (map->GetPlotDistance(unit->GetLocation(), plot->GetLocation()) > unit->GetRange()) continue;
            Unit::Operations::Request request;
            Unit::Operations::RangeAttack::MakeRequest(plot->GetLocation(), &request);
            Unit::Operations::Manager::Edit().Add(unit, request, Unit::Operations::USE_REQUEST);
            unit->FinishMoves();
            unit->SetProcessedTurn(true);
            RemoveUnitFromTurnList(unit->GetID());
        }
    }

    for (::Types::Vector<TacticalUnit, ::Types::LinearAlloc::Default<1, 0>>::iterator it =
             m_UnitsForMove.begin(); it != m_UnitsForMove.end(); ++it) {
        Unit::Instance* unit = units.Find(it->GetID());
        if (!unit || !unit->CanMove()) continue;
        if (mustSurvive && it->GetExpectedSelfDamage() + unit->GetDamage() >= unit->GetMaxDamage()) continue;
        if (mustBeEqualAttack && it->GetExpectedSelfDamage() > it->GetExpectedTargetDamage()) continue;
        if (defended && (unit->GetRangedCombat() > 0 || unit->GetBombardCombat() > 0)) continue;

        const int targetX = plot->GetLocation().x;
        const int targetY = plot->GetLocation().y;
        Unit::Operations::Request request =
            Unit::Operations::MoveTo::MakeRequest(targetX, targetY, 0);
        request.pkParameters->SetModifiers(0x10);
        Unit::Operations::Manager::Edit().Add(unit, request, Unit::Operations::USE_REQUEST);
        unit->FinishMoves();
        unit->SetProcessedTurn(true);
        RemoveUnitFromTurnList(unit->GetID());
    }
}

} // namespace GameCore::AI

namespace GameCore::AI {

// Linux XP2 RVA 0x2195820
Tactical::Tactical()
    : m_syncArchive(*this, "AI::Tactical", AutoVariable::GetSyncManager()),
      m_Initialized(false), m_pPlayer(nullptr),
      m_prioritizedMoves("m_prioritizedMoves", m_syncArchive),
      m_controlId("m_controlId", m_syncArchive, UINT32_MAX),
      m_callbacks(this),
      m_controlPriority("m_controlPriority", m_syncArchive, Control::ControlPriority{1}) {}

// Linux XP2 RVA 0x2195b70
bool Tactical::Initialize(GameCore::Player::Instance* pPlayer) {
    if (!m_Initialized) {
        m_pPlayer = pPlayer;
        InitArchive();
        m_zombieType = UnitAITypes{
            Definitions::GetUnitAiTypeDefinitions().FindIndex(0x1b7a9571)};
        if (GlobalAi::HasAiPersonality(pPlayer)) {
            const LeaderTypes type = GlobalAi::GetLeaderType(pPlayer);
            if (type != LeaderTypes{-1}) {
                const Definition::Leader* leader =
                    Definitions::GetLeaderDefinitions().At(uint(type));
                const char* leaderName = leader->GetLeaderType();
                MoveList& prioritizedMoves = m_prioritizedMoves.edit();
                prioritizedMoves.Initialize(
                    leaderName, pPlayer->GetCivilizationType(),
                    MoveListType::TACTICAL_MOVE_LIST, pPlayer->GetHandicap());
            }
            m_prioritizedMoves.edit().Update();
        }
        Control::Instance* controller =
            m_pPlayer->GetAiControlManager().CreateController(&m_callbacks);
        if (controller) {
            controller->SetRunPriority(Control::ControlPriority{1});
            m_controlId = controller->GetID();
        }
        m_turnActivateSignal = m_pPlayer->GetSignals().OnTurnActivate.Subscribe(
            Message::Slot<Tactical, void, Control::ControlPriority, bool>(
                this, &Tactical::DoTurnActivate));
        m_turnSignal = m_pPlayer->GetSignals().OnDoTurn.Subscribe(
            Message::Slot<Tactical, bool, Control::ControlPriority>(this, &Tactical::DoTurn));
        m_turnEndSignal = m_pPlayer->GetSignals().OnDoTurnEnd.Subscribe(
            Message::Slot<Tactical, void, Control::ControlPriority>(this, &Tactical::DoTurnEnd));
        m_turnDeactivatedSignal = m_pPlayer->GetSignals().OnDoTurnDeactivate.Subscribe(
            Message::Slot<Tactical, void, Control::ControlPriority>(
                this, &Tactical::OnTurnDeactivate));
        m_Initialized = true;
    }
    return true;
}

// Linux XP2 RVA 0x2195510
void Tactical::Read(Serialization::IStream& stream) {
    uint version;
    int owner;
    stream >> version;
    stream >> owner;
    m_pPlayer = &Context::Globals::GetPlayer(PlayerTypes{owner});
    stream >> m_controlId;
    if (m_controlId != GameCore::INVALID_ID) {
        Control::Instance* controller =
            m_pPlayer->GetAiControlManager().Find(m_controlId.get());
        controller->Initialize(m_controlId.get(), &m_callbacks);
    }
    m_turnSignal = m_pPlayer->GetSignals().OnDoTurn.Subscribe(
        Message::Slot<Tactical, bool, Control::ControlPriority>(this, &Tactical::DoTurn));
    m_turnEndSignal = m_pPlayer->GetSignals().OnDoTurnEnd.Subscribe(
        Message::Slot<Tactical, void, Control::ControlPriority>(this, &Tactical::DoTurnEnd));
    m_turnDeactivatedSignal = m_pPlayer->GetSignals().OnDoTurnDeactivate.Subscribe(
        Message::Slot<Tactical, void, Control::ControlPriority>(this, &Tactical::OnTurnDeactivate));
    m_turnActivateSignal = m_pPlayer->GetSignals().OnTurnActivate.Subscribe(
        Message::Slot<Tactical, void, Control::ControlPriority, bool>(
            this, &Tactical::DoTurnActivate));
    stream >> m_prioritizedMoves;
    Serialization::ReadVersioned(stream, m_zombieType, version, 2, UnitAITypes{-1});
    m_zombieType = UnitAITypes{
        Definitions::GetUnitAiTypeDefinitions().FindIndex(0x1b7a9571)};
    InitArchive();
}

// Linux XP2 RVA 0x219c3c0
bool Tactical::FindUnitsInStrikingDistance(const Map::Plot::Instance* plot, int numTurns,
                                           bool allowRangeFire,
                                           bool ignoreMeleeInCombatDistrict,
                                           UnitAITypes excludedUnits) {
    m_UnitsForMove.clear();
    Player::Units& unitList = m_pPlayer->EditUnits();
    const Map::Instance* map = Context::Globals::GetMap();
    Unit::Instance* deferredDefender = nullptr;
    for (IdList::const_iterator it = m_CurrentTurnUnits.begin();
         it != m_CurrentTurnUnits.end(); ++it) {
        Unit::Instance* unit = unitList.Find(*it);
        if (!unit || unit->IsDelayedDeath()) continue;
        if (excludedUnits != UnitAITypes{-1} &&
            UnitProduction::HasUnitAiType(unit->GetType(), m_zombieType)) continue;
        if (!unit->IsCombat()) continue;
        if (ignoreMeleeInCombatDistrict && unit->GetRange() == 0 &&
            unit->GetBombardCombat() == 0) {
            const Map::Plot::Instance* unitPlot = unit->GetPlot();
            DistrictTypes districtType = unitPlot->GetCityAttributes().GetDistrictType();
            if (districtType != DistrictTypes{-1}) {
                if (Definitions::GetDistrictDefinitions().At(uint(districtType))
                        ->GetHitPoints().IsValid() &&
                    Definitions::GetDistrictDefinitions().At(uint(districtType))
                        ->GetHitPoints().Get() > 0) continue;
            }
        }
        const Planning::Instance* planning = unit->GetAiPlanner();
        if (!planning) continue;
        const bool rangeFire = allowRangeFire && unit->GetRangedCombat() > 0;
        const uint range = allowRangeFire ? uint(unit->GetRange()) : 0;
        if (!planning->CanReach(plot->GetLocation(), uint(numTurns), rangeFire, range, nullptr))
            continue;
        if (unit->GetAIType() == UnitAITypes{4} && !m_UnitsForMove.size()) {
            deferredDefender = unit;
            continue;
        }
        if (deferredDefender) {
            TacticalUnit candidate;
            candidate.SetID(deferredDefender->GetID());
            candidate.SetUnitType(deferredDefender->GetType());
            candidate.SetAuxIntData(deferredDefender->GetRangedCombat());
            candidate.SetTarget(plot);
            m_UnitsForMove.push_back(candidate);
            deferredDefender = nullptr;
        }
        TacticalUnit candidate;
        candidate.SetID(unit->GetID());
        candidate.SetUnitType(unit->GetType());
        candidate.SetAuxIntData(unit->GetRangedCombat());
        candidate.SetTarget(plot);
        m_UnitsForMove.push_back(candidate);
    }
    eastl::stable_sort(m_UnitsForMove.begin(), m_UnitsForMove.end());
    return m_UnitsForMove.size() != 0;
}

// Linux XP2 RVA 0x219c720
bool Tactical::FindClosestUnit(const Map::Plot::Instance* pPlot, int iNumTurnsAway,
                               UnitAITypes requiredType) {
    const Map::Instance* map = Context::Globals::GetMap();
    m_UnitsForMove.clear();
    for (IdList::const_iterator it = m_CurrentTurnUnits.begin(); it != m_CurrentTurnUnits.end();
         ++it) {
        Unit::Instance* unit = m_pPlayer->GetUnits().Find(*it);
        if (!unit || unit->HasProcessedTurn()) continue;
        if (requiredType != UnitAITypes{-1} && unit->GetAIType() != requiredType &&
            !UnitProduction::HasUnitAiType(unit->GetType(), requiredType)) continue;
        if (unit->GetAiPlanner()) {
            const Planning::Instance* planning = unit->GetAiPlanner();
            if (!planning->CanReach(pPlot->GetLocation(), uint(iNumTurnsAway), false, 0, nullptr))
                continue;
            m_UnitsForMove.clear();
            TacticalUnit tacticalUnit;
            tacticalUnit.SetID(unit->GetID());
            tacticalUnit.SetUnitType(unit->GetType());
            tacticalUnit.SetMovesToTarget(0);
            tacticalUnit.SetAuxIntData(unit->GetCombat(false));
            m_UnitsForMove.push_back(tacticalUnit);
            return true;
        }
        const int turns = Formation::Movement::TestMoveTo(unit->EditFormation(), pPlot, 1);
        if (!turns || turns > iNumTurnsAway) continue;
        if (requiredType != UnitAITypes{-1}) unit->SetAIType(requiredType);
        const int distance = map->GetPlotDistance(unit->GetLocation(), pPlot->GetLocation());
        TacticalUnit candidate;
        candidate.SetID(unit->GetID());
        candidate.SetUnitType(unit->GetType());
        candidate.SetMovesToTarget(distance);
        candidate.SetAuxIntData(unit->GetCombat(false));
        m_UnitsForMove.push_back(candidate);
    }
    eastl::stable_sort(m_UnitsForMove.begin(), m_UnitsForMove.end());
    return m_UnitsForMove.size() != 0;
}

// Linux XP2 RVA 0x2197290
void Tactical::PlotCoastalRaids() {
    Interfaces::ILogFile1* log = Context::Globals::GetLogging()->GetLogFile(AI_TACTICAL_LOGGING);
    auto it = m_pPlayer->GetTargets().begin();
    for (; it != m_pPlayer->GetTargets().end(); ++it) {
        if (it->TargetType != TARGET_ENEMY_IMPROVEMENT &&
            it->TargetType != TARGET_ENEMY_PASSIVE_DISTRICT) continue;
        const Map::Plot::Instance* targetPlot = Context::Globals::GetMap()->GetPlot(it->Location);
        if (!targetPlot->IsCoastalLand(-1)) continue;
        Player::Units& unitList = m_pPlayer->EditUnits();
        for (IdList::iterator unitId = m_CurrentTurnUnits.begin();
             unitId != m_CurrentTurnUnits.end(); ++unitId) {
            Unit::Instance* unit = unitList.Find(*unitId);
            if (!unit || unit->IsDelayedDeath() || unit->GetDomain() != DomainTypes{0}) continue;
            if (!unit->GetCombatModifiers().CanConductRaid()) continue;
            PlotCoord validLocation;
            const Planning::Instance* planning = unit->GetAiPlanner();
            if (!planning || !planning->CanReach(targetPlot->GetLocation(), 2, false, 1,
                                                  &validLocation)) continue;
            TacticalUnit tacticalUnit;
            tacticalUnit.SetID(unit->GetID());
            tacticalUnit.SetUnitType(unit->GetType());
            tacticalUnit.SetIntermediateLocation(validLocation);
            tacticalUnit.SetTarget(targetPlot);
            m_UnitsForMove.push_back(tacticalUnit);
            if (log && log->IsEnabled()) {
                log->Message("%d, %d, %s, %s, %s, %s (%d), Move To: %d %d",
                             Context::Globals::GetGame()->GetCurrentGameTurn(), m_pPlayer->GetID(),
                             "Coastal Raid", Targets::TargetName(it->TargetType), "?",
                             Definitions::GetUnitDefinitions().At(uint(unit->GetType()))
                                 ->GetUnitType(),
                             unit->GetID(), targetPlot->GetX(), targetPlot->GetY());
            }
        }
    }
    ExecuteCoastalRaids();
}

// Linux XP2 RVA 0x2197c00
void Tactical::PlotMakeFormationMoves() {
    m_UnitsForMove.clear();
    Interfaces::ILogFile1* log = Context::Globals::GetLogging()->GetLogFile(AI_TACTICAL_LOGGING);
    for (IdList::iterator it = m_CurrentTurnUnits.begin(); it != m_CurrentTurnUnits.end(); ++it) {
        const unsigned int unitId = *it;
        const Unit::Instance* unit = m_pPlayer->GetUnits().Find(unitId);
        if (!unit || unit->IsDelayedDeath() || !unit->GetPlot() || !unit->IsCombat()) continue;
        const MilitaryFormationTypes currentFormation = unit->GetMilitaryFormation();
        if (currentFormation == MilitaryFormationTypes{2}) continue;
        const MilitaryFormationTypes formationToMake =
            currentFormation == MilitaryFormationTypes{1} ? MilitaryFormationTypes{2}
                                                          : MilitaryFormationTypes{1};
        if (!Rules::Units::Get().CanFormMilitaryFormation(
                m_pPlayer->GetID(), unit->GetDomain(), formationToMake, nullptr)) continue;
        const UnitTypes unitType = unit->GetType();
        const PlayerTypes owner = unit->GetOwner();
        const uint layer = unit->GetLocationLayer();
        uint targetId = UINT32_MAX;
        const Map::Plot::Instance* plot = unit->GetPlot();
        Context::Globals::GetMap()->IterateRing(
            plot, 1, [&](const Map::Plot::Instance* neighbor) {
                const Map::ComponentIDFixedVector& plotUnits =
                    Context::Globals::GetMap()->GetUnits().GetUnits(neighbor->GetLocation(), layer);
                for (const Player::ComponentID& component : plotUnits) {
                    const Unit::Instance* other = Unit::CManager::GetUnit(component);
                    if (other && targetId == UINT32_MAX && other->GetOwner() == owner &&
                        other->GetType() == unitType &&
                        other->GetMilitaryFormation() == MilitaryFormationTypes{0})
                        targetId = other->GetID();
                }
            });
        if (targetId == UINT32_MAX) continue;
        TacticalUnit tacticalUnit;
        tacticalUnit.SetID(unit->GetID());
        tacticalUnit.SetUnitType(unitType);
        tacticalUnit.SetAuxIntData(int(targetId));
        m_UnitsForMove.push_back(tacticalUnit);
        if (log && log->IsEnabled()) {
            log->Message("%d, %d, %s, , , %s (%d), %d",
                         Context::Globals::GetGame()->GetCurrentGameTurn(), m_pPlayer->GetID(),
                         "Make Formation",
                         Definitions::GetUnitDefinitions().At(uint(unitType))->GetUnitType(),
                         unit->GetID(), targetId);
        }
    }
    if (m_UnitsForMove.size()) ExecuteMakeFormationMoves();
}

// Linux XP2 RVA 0x219bdc0
void Tactical::PlotZombieHordeMoves() {
    Interfaces::ILogFile1* log = Context::Globals::GetLogging()->GetLogFile(AI_TACTICAL_LOGGING);
    const Map::Instance* map = Context::Globals::GetMap();
    if (m_zombieType == UnitAITypes{-1}) return;
    Player::Units& unitList = m_pPlayer->EditUnits();
    for (IdList::const_iterator unitId = m_CurrentTurnUnits.begin();
         unitId != m_CurrentTurnUnits.end(); ++unitId) {
        Unit::Instance* unit = unitList.Find(*unitId);
        if (!unit || !UnitProduction::HasUnitAiType(unit->GetType(), m_zombieType) ||
            unit->IsDelayedDeath()) continue;
        const AiTarget* bestTarget = nullptr;
        int closestDistance = 0;
        bool bestTargetHasNoAttack = true;
        bool bestTargetHasPlan = false;
        for (const AiTarget& target : m_pPlayer->GetTargets()) {
            if (target.TargetType != TARGET_ENEMY_COMBAT_DISTRICT &&
                (target.TargetType < TARGET_RELIGIOUS_UNIT ||
                 target.TargetType > TARGET_HIGH_PRIORITY_UNIT)) continue;
            const int distance = map->GetPlotDistance(target.Location, unit->GetLocation());
            if (bestTargetHasPlan && closestDistance <= distance) continue;
            const Unit::Instance* targetUnit = Unit::CManager::GetUnit(target.TargetId);
            if (targetUnit && int(targetUnit->GetType()) == int(m_zombieType)) continue;
            const Planning::Instance* planning = unit->GetAiPlanner();
            const Planning::Instance::TargetInformation* targetInfo =
                planning->TargetInfo(target.TargetId, target.TargetType);
            if (targetInfo) {
                if (bestTargetHasPlan && targetInfo->NumAttackPositions <= 0) continue;
                bestTargetHasPlan = true;
                bestTargetHasNoAttack = targetInfo->NumAttackPositions <= 0;
            } else if (bestTargetHasPlan ||
                       (bestTarget && closestDistance <= distance)) {
                continue;
            }
            bestTarget = &target;
            closestDistance = distance;
        }
        if (bestTarget) {
            TacticalUnit tacticalUnit;
            tacticalUnit.SetID(unit->GetID());
            tacticalUnit.SetUnitType(unit->GetType());
            const Map::Plot::Instance* plot = map->GetPlot(bestTarget->Location);
            tacticalUnit.SetTarget(plot);
            m_UnitsForMove.push_back(tacticalUnit);
            if (log && log->IsEnabled()) {
                log->Message("%d, %d, %s, %s, %s, %s (%d), %d:%d",
                             Context::Globals::GetGame()->GetCurrentGameTurn(), m_pPlayer->GetID(),
                             "Zombie Horde", Targets::TargetName(bestTarget->TargetType), "?",
                             Definitions::GetUnitDefinitions().At(uint(unit->GetType()))
                                 ->GetUnitType(),
                             unit->GetID(), bestTarget->Location.x, bestTarget->Location.y);
            }
            ExecuteAttack(*bestTarget, plot, false, false);
        }
        unit->SetProcessedTurn(true);
    }
}

// Linux XP2 RVA 0x219b040
void Tactical::PlotSupportFormationMoves() {
    m_UnitsForMove.clear();
    Interfaces::ILogFile1* log = Context::Globals::GetLogging()->GetLogFile(AI_TACTICAL_LOGGING);
    const Player::Units& unitList = m_pPlayer->GetUnits();
    for (IdList::const_iterator it = m_CurrentTurnUnits.begin(); it != m_CurrentTurnUnits.end(); ++it) {
        const Unit::Instance* unit = unitList.Find(*it);
        if (!unit || unit->IsDelayedDeath()) continue;
        const bool support = unit->GetFormationClass() == FormationClassTypes{1} &&
                             unit->GetFormation()->GetUnits().size() == 1;
        const Planning::Instance* planning = unit->GetAiPlanner();
        if (support) {
            if (!planning) continue;
            const Unit::Instance* bestUnit = nullptr;
            const Map::Plot::Instance* bestPlot = nullptr;
            int bestCombatValue = 0;
            int bestDistance = 0;
            for (auto otherIt = unitList.begin(); otherIt != unitList.end();
                 ++otherIt) {
                const Unit::Instance& other = *otherIt;
                if (other.IsDelayedDeath() || !other.GetLocation().IsValid()) continue;
                const uint controller = other.GetAiController();
                if (controller != UINT32_MAX && controller != m_controlId.get()) continue;
                if (other.GetDomain() != unit->GetDomain() || other.GetCombat(false) <= 0) continue;
                if (other.GetFormation()->IncludesUnitOfClass(unit->GetFormationClass())) continue;
                if (planning->CanReach(other.GetLocation(), 2, false, 0, nullptr)) {
                    const int combat = other.GetCombat(false);
                    if (bestUnit && combat <= bestCombatValue) continue;
                    bestCombatValue = combat;
                    bestUnit = &other;
                    bestPlot = other.GetPlot();
                } else {
                    if (bestUnit && bestCombatValue != 0) continue;
                    const int distance = Context::Globals::GetMap()->GetPlotDistance(
                        other.GetLocation(), unit->GetLocation());
                    if (bestUnit && distance >= bestDistance) continue;
                    bestDistance = distance;
                    bestUnit = &other;
                    bestPlot = other.GetPlot();
                }
            }
            if (!bestUnit) continue;
            TacticalUnit tacticalUnit;
            tacticalUnit.SetID(unit->GetID());
            tacticalUnit.SetUnitType(unit->GetType());
            tacticalUnit.SetAuxIntData(bestUnit->GetID());
            tacticalUnit.SetTarget(bestPlot);
            m_UnitsForMove.push_back(tacticalUnit);
            if (log && log->IsEnabled())
                log->Message("%d, %d, %s, , , %s (%d), %d %d",
                             Context::Globals::GetGame()->GetCurrentGameTurn(), m_pPlayer->GetID(),
                             "Support Formation",
                             Definitions::GetUnitDefinitions().At(uint(unit->GetType()))
                                 ->GetUnitType(),
                             unit->GetID(), bestPlot->GetX(), bestPlot->GetY());
            continue;
        }

        if (unit->GetDomain() != DomainTypes{2} || !planning) continue;
        const Unit::Instance* bestUnit = nullptr;
        const Map::Plot::Instance* bestPlot = nullptr;
        int bestCombatValue = 0;
        int bestDistance = 0;
        for (auto otherIt = unitList.begin(); otherIt != unitList.end();
             ++otherIt) {
            const Unit::Instance& other = *otherIt;
            if (other.IsDelayedDeath() || !other.GetLocation().IsValid() ||
                other.GetAiController() != UINT32_MAX ||
                other.GetFormation()->GetUnitCount() != 1) continue;
            const Definition::Unit* definition =
                Definitions::GetUnitDefinitions().At(uint(other.GetType()));
            const Definition::PseudoYield* pseudoYield = definition->GetPseudoYieldReference();
            if (!pseudoYield || static_cast<PseudoYieldTypes>(pseudoYield->GetCollectionIndex()) !=
                                    PSEUDOYIELD_UNIT_SETTLER) continue;
            if (planning->CanReach(other.GetLocation(), 2, false, 0, nullptr)) {
                const int combat = other.GetCombat(false);
                if (bestUnit && combat <= bestCombatValue) continue;
                bestCombatValue = combat;
                bestUnit = &other;
                bestPlot = other.GetPlot();
            } else {
                if (bestUnit && bestCombatValue != 0) continue;
                const int distance = Context::Globals::GetMap()->GetPlotDistance(
                    other.GetLocation(), unit->GetLocation());
                if (bestUnit && distance >= bestDistance) continue;
                bestDistance = distance;
                bestUnit = &other;
                bestPlot = other.GetPlot();
            }
        }
        if (!bestUnit) continue;
        TacticalUnit tacticalUnit;
        tacticalUnit.SetID(unit->GetID());
        tacticalUnit.SetUnitType(unit->GetType());
        tacticalUnit.SetAuxIntData(bestUnit->GetID());
        tacticalUnit.SetTarget(bestPlot);
        m_UnitsForMove.push_back(tacticalUnit);
        if (log && log->IsEnabled())
            log->Message("%d, %d, %s, , , %s (%d), %d %d",
                         Context::Globals::GetGame()->GetCurrentGameTurn(), m_pPlayer->GetID(),
                         "Support Formation",
                         Definitions::GetUnitDefinitions().At(uint(unit->GetType()))->GetUnitType(),
                         unit->GetID(), bestPlot->GetX(), bestPlot->GetY());
    }
    if (m_UnitsForMove.size()) ExecuteLeaderFormationMoves();
}

// Linux XP2 RVA 0x219f0f0
void Tactical::ExecuteChaseTargetMoves() {
    PlotCoord targetLocation;
    Interfaces::ILogFile1* log = Context::Globals::GetLogging()->GetLogFile(AI_TACTICAL_LOGGING);
    for (::Types::Vector<TacticalUnit, ::Types::LinearAlloc::Default<1, 0>>::iterator it =
             m_UnitsForMove.begin();
         it != m_UnitsForMove.end(); ++it) {
        Unit::Instance* unit = m_pPlayer->GetUnits().Find(it->GetID());
        if (!unit || unit->GetDomain() != DomainTypes{2}) continue;
        targetLocation = FindNearbyTarget(unit, 8, TARGET_LOW_PRIORITY_UNIT);
        if (!targetLocation.IsValid() ||
            !MoveToEmptySpaceNearTarget(unit, targetLocation, false)) continue;
        if (log && log->IsEnabled()) {
            log->Message("%d, %d, %s, %s, %s (%d), Chasing target at %d, %d",
                         Context::Globals::GetGame()->GetCurrentGameTurn(), m_pPlayer->GetID(),
                         "Chase Target", Targets::TargetName(TARGET_LOW_PRIORITY_UNIT),
                         Definitions::GetUnitDefinitions().At(uint(unit->GetType()))->GetUnitType(),
                         unit->GetID(), targetLocation.x, targetLocation.y);
        }
        unit->FinishMoves();
        unit->SetProcessedTurn(true);
        RemoveUnitFromTurnList(unit->GetID());
    }
}

// Linux XP2 RVA 0x219fa50
void Tactical::ExecuteLeaderFormationMoves() {
    ::Types::Vector<TacticalUnit, ::Types::LinearAlloc::Default<1, 0> >::const_iterator it;
    for (it = m_UnitsForMove.begin(); it != m_UnitsForMove.end(); ++it) {
        Unit::Instance* unit = m_pPlayer->GetUnits().Find(it->GetID());
        if (unit) {
            Unit::Operations::Manager::Edit().Add(
                unit, Unit::Operations::MoveTo::MakeRequest(
                    it->GetTarget()->GetLocation().x, it->GetTarget()->GetLocation().y, 0),
                Unit::Operations::USE_REQUEST);
            if (unit->GetPlot() == it->GetTarget()) {
                Unit::Commands::Request request;
                Unit::Commands::EnterFormation::MakeRequests(
                    Player::UnitID(m_pPlayer->GetID(), it->GetAuxIntData()), &request);
                if (Unit::Commands::Manager::Edit().CanStart(unit, request, false, nullptr)) {
                    Unit::Commands::Manager::Edit().Start(unit, request);
                    Unit::Instance* otherUnit = m_pPlayer->GetUnits().Find(it->GetAuxIntData());
                    if (otherUnit) {
                        otherUnit->SetProcessedTurn(true);
                    }
                }
            }
            unit->SetProcessedTurn(true);
            RemoveUnitFromTurnList(unit->GetID());
        }
    }
}

// Linux XP2 RVA 0x219f320
void Tactical::ExecuteCivilianAttack(const AiTarget& target) {
    const Map::Instance* map = Context::Globals::GetMap();
    const Player::Units& unitList = m_pPlayer->GetUnits();
    ::Types::Vector<TacticalUnit, ::Types::LinearAlloc::Default<1, 0>>::const_iterator it;
    for (it =
             m_UnitsForMove.begin();
         it != m_UnitsForMove.end(); ++it) {
        Unit::Instance* unit = unitList.Find(it->GetID());
        if (unit && unit->CanMove()) {
            Unit::Operations::Request request;
            Unit::Operations::MoveTo::MakeRequest(target.Location, &request);
            request.pkParameters->SetModifiers(0x10);
            Unit::Operations::Manager::Edit().Add(unit, request, Unit::Operations::USE_REQUEST);
            if (unit->GetRangedCombat() == 0 && unit->GetBombardCombat() == 0) {
                unit->FinishMoves();
                unit->SetProcessedTurn(true);
                RemoveUnitFromTurnList(unit->GetID());
            }
            const Unit::Instance* targetUnit = Unit::CManager::GetUnit(target.TargetId);
            if (!targetUnit || targetUnit->IsDelayedDeath()) return;
        }
    }
    for (it =
             m_UnitsForMove.begin();
         it != m_UnitsForMove.end(); ++it) {
        Unit::Instance* unit = unitList.Find(it->GetID());
        if (unit && unit->CanMove()) {
            if (unit->GetRangedCombat() > 0 || unit->GetBombardCombat() > 0) {
                if (map->GetPlotDistance(unit->GetLocation(), target.Location) <= unit->GetRange()) {
                    Unit::Operations::Request request;
                    Unit::Operations::RangeAttack::MakeRequest(target.Location, &request);
                    Unit::Operations::Manager::Edit().Add(unit, request, Unit::Operations::USE_REQUEST);
                    unit->FinishMoves();
                    unit->SetProcessedTurn(true);
                    RemoveUnitFromTurnList(unit->GetID());
                }
            }
        }
    }
}

// Linux XP2 RVA 0x219f750
void Tactical::ExecuteHealMoves() {
    for (::Types::Vector<TacticalUnit, ::Types::LinearAlloc::Default<1, 0>>::iterator it =
             m_UnitsForMove.begin();
         it != m_UnitsForMove.end(); ++it) {
        Unit::Instance* unit = m_pPlayer->GetUnits().Find(it->GetID());
        if (!unit) continue;
        Unit::Operations::Request request;
        if (unit->GetDomain() == DomainTypes{0} &&
            unit->GetPlot()->GetOwner() != unit->GetOwner()) {
            PlotCoord nearestCityLocation;
            int nearestCityDistance = -1;
            const Map::Instance* map = Context::Globals::GetMap();
            const Player::Cities& cities = m_pPlayer->GetCities();
            for (auto cityIt = cities.begin(); cityIt != cities.end();
                 ++cityIt) {
                const PlotCoord cityLocation = cityIt->GetLocation();
                const int distance = map->GetPlotDistance(unit->GetLocation(), cityLocation);
                if (nearestCityDistance >= 0 && distance >= nearestCityDistance) continue;
                nearestCityLocation = cityIt->GetLocation();
                nearestCityDistance = map->GetPlotDistance(unit->GetLocation(), cityIt->GetLocation());
            }
            const auto placement = Unit::Placement::IsValidLocation(
                unit, nearestCityLocation, 0x10, &nearestCityLocation, INT32_MAX,
                [](const Map::Plot::Instance*, const Unit::Instance*, const Definition::Unit*) {
                    return true;
                });
            if (nearestCityLocation.IsValid() && static_cast<int>(placement) == 0) {
                Unit::Operations::MoveTo::MakeRequest(nearestCityLocation, &request);
            }
        } else if (unit->IsFortifyable()) {
            request = Unit::Operations::Fortify::MakeRequest();
        } else {
            request = Unit::Operations::SkipTurn::MakeRequest();
        }
        Unit::Operations::Manager::Edit().Add(unit, request, Unit::Operations::USE_REQUEST);
        unit->SetProcessedTurn(true);
        RemoveUnitFromTurnList(unit->GetID());
    }
}

// Linux XP2 RVA 0x219fff0
void Tactical::ExecutePillage(const AiTarget& target) {
    const Map::Instance* map = Context::Globals::GetMap();
    const Player::Units& unitList = m_pPlayer->GetUnits();
    for (::Types::Vector<TacticalUnit, ::Types::LinearAlloc::Default<1, 0>>::iterator it =
             m_UnitsForMove.begin();
         it != m_UnitsForMove.end(); ++it) {
        Unit::Instance* unit = unitList.Find(it->GetID());
        if (!unit || unit->IsDelayedDeath() || unit->IsDead() || !unit->GetLocation().IsValid())
            continue;
        if (unit->GetLocation() != target.Location) {
            if (unit->GetPlot()->GetImprovementType() != ImprovementTypes{-1} &&
                target.TargetType == TARGET_ENEMY_IMPROVEMENT) continue;
            if (unit->GetPlot()->GetCityAttributes().GetDistrictType() != DistrictTypes{-1} &&
                target.TargetType == TARGET_ENEMY_PASSIVE_DISTRICT) continue;
        }
        PlotCoord alternateLocation;
        const auto valid = Unit::Placement::IsValidLocation(
            unit->GetFormation(), target.Location, 0, &alternateLocation, INT32_MAX,
            [](const Map::Plot::Instance*, const Unit::Instance*, const Definition::Unit*) {
                return true;
            });
        if (static_cast<int>(valid) != 0) {
            if (unit->GetLocation() != target.Location)
                ExecuteMoveToPlot(it->GetID(), target.Location, true);
            if (unit->GetLocation().IsValid() && !unit->IsDelayedDeath()) {
                Unit::Operations::Manager::Edit().Add(
                    unit, Unit::Operations::Pillage::MakeRequest(), Unit::Operations::USE_REQUEST);
                Unit::Operations::Manager::Edit().Add(
                    unit, Unit::Operations::SkipTurn::MakeRequest(), Unit::Operations::USE_REQUEST);
            }
            RemoveUnitFromTurnList(unit->GetID());
            unit->SetProcessedTurn(true);
        }
        if (unit->GetLocation() == target.Location) break;
    }
}

// Linux XP2 RVA 0x21a0300
void Tactical::ExecutePlunder(const AiTarget& target) {
    const Map::Instance* map = Context::Globals::GetMap();
    const Player::Units& unitList = m_pPlayer->GetUnits();
    for (::Types::Vector<TacticalUnit, ::Types::LinearAlloc::Default<1, 0>>::iterator it =
             m_UnitsForMove.begin();
         it != m_UnitsForMove.end(); ++it) {
        Unit::Instance* unit = unitList.Find(it->GetID());
        if (!unit || unit->IsDelayedDeath() || unit->IsDead() || !unit->GetLocation().IsValid())
            continue;
        if (!unit->CanMove()) {
            if (unit->GetLocation() == target.Location) break;
            continue;
        }
        PlotCoord alternateLocation;
        const auto valid = Unit::Placement::IsValidLocation(
            unit->GetFormation(), target.Location, 0, &alternateLocation, INT32_MAX,
            [](const Map::Plot::Instance*, const Unit::Instance*, const Definition::Unit*) {
                return true;
            });
        if (static_cast<int>(valid) != 0) {
            if (unit->GetLocation() != target.Location)
                ExecuteMoveToPlot(it->GetID(), target.Location, true);
            if (unit->GetLocation().IsValid() && !unit->IsDelayedDeath()) {
                Unit::Commands::Request request = Unit::Commands::PlunderTradeRoute::MakeRequest();
                if (Unit::Commands::Manager::Edit().CanStart(unit, request, false, nullptr))
                    Unit::Commands::Manager::Edit().Start(unit, request);
            }
            RemoveUnitFromTurnList(unit->GetID());
            unit->SetProcessedTurn(true);
        }
        if (unit->GetLocation() == target.Location) break;
    }
}

} // namespace GameCore::AI

namespace GameCore::AI {

// Linux XP2 RVA 0x2196b40
void Tactical::PlotCivilianAttackMoves() {
    const int TURNS_TO_ATTACK = 2;
    Interfaces::ILogFile1* log = Context::Globals::GetLogging()->GetLogFile(AI_TACTICAL_LOGGING);
    auto it = m_pPlayer->GetTargets().begin();
    for (; it != m_pPlayer->GetTargets().end(); ++it) {
        if (it->TargetType != TARGET_CIVILIAN) continue;
        Unit::Instance* enemyCivilian = Unit::CManager::EditUnit(it->TargetId);
        if (!enemyCivilian || enemyCivilian->IsDelayedDeath()) continue;
        const int maxDamage = enemyCivilian->GetMaxDamage();
        const int enemyHP = maxDamage - enemyCivilian->GetDamage();
        (void)enemyHP;
        if (!FindUnitsInStrikingDistance(enemyCivilian->GetPlot(), TURNS_TO_ATTACK,
                                         false, false, UnitAITypes{-1})) continue;
        if (log && log->IsEnabled()) {
            log->Message("%d, %d, %s, %s, %s (%d), %s (%d), Available Units: %d",
                         Context::Globals::GetGame()->GetCurrentGameTurn(), m_pPlayer->GetID(),
                         "Attack Civilian", Targets::TargetName(TARGET_CIVILIAN),
                         Definitions::GetUnitDefinitions().At(uint(enemyCivilian->GetType()))
                             ->GetUnitType(), enemyCivilian->GetID(),
                         Definitions::GetUnitDefinitions()
                             .At(uint(m_UnitsForMove[0].GetUnitType()))->GetUnitType(),
                         m_UnitsForMove[0].GetID(), m_UnitsForMove.size());
        }
        ExecuteCivilianAttack(*it);
    }
}

// Linux XP2 RVA 0x2196d80
void Tactical::PlotAttackUnitMoves(AiTargetType targetType, bool allowPoorOdds) {
    const int TURNS_TO_ATTACK = 2;
    Interfaces::ILogFile1* log = Context::Globals::GetLogging()->GetLogFile(AI_TACTICAL_LOGGING);
    auto it = m_pPlayer->GetTargets().begin();
    for (; it != m_pPlayer->GetTargets().end(); ++it) {
        if (it->TargetType != targetType &&
            (targetType != TARGET_LOW_PRIORITY_UNIT || it->TargetType != TARGET_RELIGIOUS_UNIT))
            continue;
        if (it->TargetType == TARGET_RELIGIOUS_UNIT &&
            !m_pPlayer->GetDiplomacy().IsAtWarWith(it->TargetId.GetOwner()))
            continue;
        const Unit::Instance* enemy = Unit::CManager::GetUnit(it->TargetId);
        if (!enemy || enemy->IsDelayedDeath()) continue;
        const int enemyHP = enemy->GetMaxDamage() - enemy->GetDamage();
        (void)enemyHP;
        const Map::Plot::Instance* plot = enemy->GetPlot();
        if (!FindUnitsInStrikingDistance(plot, TURNS_TO_ATTACK, true,
                                         targetType != TARGET_HIGH_PRIORITY_UNIT,
                                         UnitAITypes{-1})) continue;

        UnitList units;
        units.reserve(m_UnitsForMove.size());
        for (const TacticalUnit& tacticalUnit : m_UnitsForMove)
            units.push_back(m_pPlayer->GetUnits().Find(tacticalUnit.GetID()));

        const Map::Instance* map = Context::Globals::GetMap();
        const PlotCoord & enemyLocation = enemy->GetLocation();
        const AiTargetType curTargetType = it->TargetType;
        CombatOrderVector orders;
        PlanCombatMoves(
            units,
            m_pPlayer->GetTargets().GetTargetList().Filter(
                [curTargetType, map, enemyLocation](const AiTarget& candidate) {
                    return candidate.TargetType == curTargetType &&
                           map->GetPlotDistance(enemyLocation, candidate.Location) < 6;
                }),
            orders, !allowPoorOdds, !allowPoorOdds);
        if (log && log->IsEnabled()) {
            for (CombatOrders & order : orders) {
                if (order.MoveIndex < 0) continue;
                const Player::Units & unitList = m_pPlayer->GetUnits();
                const Unit::Instance * attacker = unitList.Find(order.SourceUnit.GetID());
                log->Message(
                    "%d, %d, %s, %s, %s (%d), %s (%d), Expected Damage: %d, Move %d %d Attack %d %d",
                    Context::Globals::GetGame()->GetCurrentGameTurn(), m_pPlayer->GetID(), "Attack Units",
                    Targets::TargetName(targetType),
                    Definitions::GetUnitDefinitions().At(uint(enemy->GetType()))->GetUnitType(), enemy->GetID(),
                    Definitions::GetUnitDefinitions().At(uint(attacker->GetType()))->GetUnitType(), attacker->GetID(),
                    order.ExpectedDamage, order.MovePosition.x, order.MovePosition.y,
                    order.AttackPosition.x, order.AttackPosition.y);
            }
        }
        ExecuteAttack(orders);
    }
}

// Linux XP2 RVA 0x21984a0
void Tactical::PlotMoveToSafety() {
    Interfaces::ILogFile1* log = Context::Globals::GetLogging()->GetLogFile(AI_TACTICAL_LOGGING);
    m_UnitsForMove.clear();
    for (IdList::iterator it = m_CurrentTurnUnits.begin(); it != m_CurrentTurnUnits.end(); ++it) {
        Unit::Instance* unit = m_pPlayer->GetUnits().Find(*it);
        if (!unit || unit->HasProcessedTurn() || unit->IsDelayedDeath()) continue;
        const Map::Plot::Instance* plot = unit->GetPlot();
        if (!plot) continue;
        const int dangerLevel = m_pPlayer->GetInfluenceMap().GetInfluence(plot->GetIndex());
        if (dangerLevel <= 0) continue;
        if (unit->IsCombat() && !unit->IsEmbarked()) {
            const int damage = unit->GetDamage();
            const bool barbarian = unit->IsBarbarian();
            if (damage > 0) {
                if (!barbarian || unit->GetDomain() != DomainTypes{0}) {
                    if (damage * 2 < unit->GetMaxDamage()) continue;
                    const Planning::Instance* planning = unit->GetAiPlanner();
                    if (planning && planning->HasPotentialKill()) continue;
                }
            } else if (!barbarian) {
                const int melee = unit->GetCombat(false);
                const int ranged = unit->GetRangedCombat();
                const int strength = melee > ranged ? melee : ranged;
                if (dangerLevel > strength + 20) continue;
            } else {
                continue;
            }
        }
        TacticalUnit tacticalUnit;
        tacticalUnit.SetID(unit->GetID());
        tacticalUnit.SetUnitType(unit->GetType());
        tacticalUnit.SetAuxIntData(unit->GetCombat(false));
        m_UnitsForMove.push_back(tacticalUnit);
        if (log && log->IsEnabled())
            log->Message("%d, %d, %s, , , %s (%d), Current Danger: %d",
                         Context::Globals::GetGame()->GetCurrentGameTurn(), m_pPlayer->GetID(),
                         "Move to safety",
                         Definitions::GetUnitDefinitions().At(uint(unit->GetType()))->GetUnitType(),
                         unit->GetID(), dangerLevel);
    }
    ExecuteMovesToSafety();
}

} // namespace GameCore::AI


namespace GameCore::AI {

// Linux XP2 RVA 0x2195480
void Tactical::Write(Serialization::OStream& stream) const {
    uint version = 2;
    stream << version;
    stream << m_pPlayer->GetID();
    stream << m_controlId;
    stream << m_prioritizedMoves;
    stream << m_zombieType;
}

// Linux XP2 RVA 0x2195ab0
Tactical::~Tactical() {}

// Linux XP2 RVA 0x2196380
void Tactical::Uninitialize() {
    m_Initialized = false;
    m_syncArchive.SetID(UINT32_MAX);
    if (m_controlId != GameCore::INVALID_ID) {
        m_pPlayer->GetAiControlManager().DestroyController(m_controlId.get());
        m_controlId = GameCore::INVALID_ID;
    }
    if (m_pPlayer) {
        m_pPlayer->GetSignals().OnTurnActivate.Unsubscribe(m_turnActivateSignal);
        m_pPlayer->GetSignals().OnDoTurn.Unsubscribe(m_turnSignal);
        m_pPlayer->GetSignals().OnDoTurnEnd.Unsubscribe(m_turnEndSignal);
        m_pPlayer->GetSignals().OnDoTurnDeactivate.Unsubscribe(m_turnDeactivatedSignal);
    }
}

// Linux XP2 RVA 0x219c2d0
void Tactical::GatherUnitMoveList() {
    const Player::Units& kUnitList = m_pPlayer->EditUnits();
    m_UnitsForMove.clear();
    IdList::const_iterator it = m_CurrentTurnUnits.begin();
    for (; it != m_CurrentTurnUnits.end(); ++it) {
        Unit::Instance* pUnit = kUnitList.Find(*it);
        if (pUnit && !pUnit->HasProcessedTurn()) {
            TacticalUnit unit;
            unit.SetID(pUnit->GetID());
            unit.SetUnitType(pUnit->GetType());
            unit.SetAuxIntData(pUnit->GetCombat(false));
            m_UnitsForMove.push_back(unit);
        }
    }
}

// Linux XP2 RVA 0x21a09f0
void Tactical::ExecuteMoveToPlot(IDType id, PlotCoord kLocation, bool bSaveMoves) {
    Unit::Instance* pUnit = m_pPlayer->GetUnits().Find(id);
    if (!pUnit) return;

    if (kLocation == pUnit->GetLocation()) {
        if (pUnit->IsFortifyable()) {
            Unit::Operations::Manager::Edit().Add(
                pUnit, Unit::Operations::Fortify::MakeRequest(), Unit::Operations::USE_REQUEST);
        }
    } else {
        Unit::Operations::Manager::Edit().Add(
            pUnit, Unit::Operations::MoveTo::MakeRequest(kLocation.x, kLocation.y, 0x10),
            Unit::Operations::USE_REQUEST);
    }

    if (!bSaveMoves) pUnit->FinishMoves();
    if (pUnit->GetMovesRemaining() == FixedPointT<8u>(0))
        RemoveUnitFromTurnList(pUnit->GetID());
    pUnit->SetProcessedTurn(true);
}

// Linux XP2 RVA 0x219f5d0
void Tactical::ExecuteCoastalRaids() {
    const Player::Units& unitList = m_pPlayer->GetUnits();
    for (const TacticalUnit& tacUnit : m_UnitsForMove) {
        Unit::Instance* unit = unitList.Find(tacUnit.GetID());
        if (!unit || !unit->CanMove()) continue;

        if (tacUnit.GetIntermediateLocation().IsValid()) {
            Unit::Operations::Request request;
            Unit::Operations::MoveTo::MakeRequest(tacUnit.GetIntermediateLocation(), &request);
            request.pkParameters->SetModifiers(0x10);
            Unit::Operations::Manager::Edit().Add(
                unit, request, Unit::Operations::USE_REQUEST);
        }

        if (Unit::Operations::CoastalRaid::CanRaidPlot(unit, tacUnit.GetTarget())) {
            Unit::Operations::Request request;
            Unit::Operations::CoastalRaid::MakeRequest(
                tacUnit.GetTarget()->GetLocation(), &request);
            Unit::Operations::Manager::Edit().Add(
                unit, request, Unit::Operations::USE_REQUEST);
        }
    }
}

// Linux XP2 RVA 0x219fe60
void Tactical::ExecuteMovesToSafety() {
    ::Types::Vector<TacticalUnit, ::Types::LinearAlloc::Default<1, 0> >::const_iterator it;
    const InfluenceMap& influenceMap = m_pPlayer->GetInfluenceMap();
    ::Types::Vector<PlotCoord, ::Types::LinearAlloc::Default<1, 0> > usedSafetyPoints;
    usedSafetyPoints.reserve(m_UnitsForMove.size());
    for (it = m_UnitsForMove.begin(); it != m_UnitsForMove.end(); ++it) {
        if (Unit::Instance* unit = m_pPlayer->GetUnits().Find(it->GetID())) {
            if (const Map::Plot::Instance* bestPlot = influenceMap.GetSafestMovePlotFor(
                unit, unit->GetFormation()->GetMovesRemaining(), &usedSafetyPoints, false, PlotCoord(), 0)) {
                usedSafetyPoints.push_back(bestPlot->GetLocation());
                ExecuteMoveToPlot(unit->GetID(), bestPlot->GetLocation(), false);
            }
        }
    }
}

// Linux XP2 RVA 0x219fcb0
void Tactical::ExecuteMakeFormationMoves() {
    for (const TacticalUnit& tacUnit : m_UnitsForMove) {
        Unit::Instance* unit = m_pPlayer->GetUnits().Find(tacUnit.GetID());
        Unit::Instance* pairUnit = m_pPlayer->GetUnits().Find(tacUnit.GetAuxIntData());
        if (!unit || !pairUnit || unit->IsDelayedDeath() || pairUnit->IsDelayedDeath()) continue;

        Unit::Commands::Request request;
        if (unit->GetMilitaryFormation() != GameCore::MilitaryFormationTypes{0}) {
            Unit::Commands::FormArmy::MakeRequests(
                m_pPlayer->GetID(), tacUnit.GetAuxIntData(), &request);
        } else {
            Unit::Commands::FormCorps::MakeRequests(
                m_pPlayer->GetID(), tacUnit.GetAuxIntData(), &request);
        }
        if (Unit::Commands::Manager::Edit().CanStart(unit, request, false, nullptr)) {
            Unit::Commands::Manager::Edit().Start(unit, request);
            unit->SetProcessedTurn(true);
            RemoveUnitFromTurnList(unit->GetID());
        }
    }
}

// Linux XP2 RVA 0x21a0b40
PlotCoord Tactical::FindNearbyTarget(Unit::Instance* pUnit, int iRange, AiTargetType eType) {
    const Map::Instance* pMap = Context::Globals::GetMap();
    PlotCoord kBestTarget;
    const Planning::Instance* const& reachblePoints = pUnit->GetAiPlanner();
    int iBestValue = INT_MAX;
    auto it = m_pPlayer->GetTargets().begin();
    for (; it != m_pPlayer->GetTargets().end(); ++it) {
        bool bTypeMatch;
        if (eType == AiTargetType{-1}) {
            bTypeMatch = it->TargetType == TARGET_HIGH_PRIORITY_UNIT ||
                         it->TargetType == TARGET_MEDIUM_PRIORITY_UNIT ||
                         it->TargetType == TARGET_LOW_PRIORITY_UNIT;
        } else {
            bTypeMatch = it->TargetType == eType;
        }
        if (!bTypeMatch) continue;

        PlotCoord kLocation = it->Location;
        const int iDistance = pMap->GetPlotDistance(pUnit->GetLocation(), kLocation);
        if (iDistance == 0) return kLocation;
        if (iDistance >= iRange) continue;
        if (iBestValue >= 2) {
            if (reachblePoints->CanReach(kLocation, 2, false, 0, nullptr)) {
                kBestTarget = kLocation;
                iBestValue = 2;
            }
        } else if (iBestValue == 1) {
            iBestValue = 1;
            if (reachblePoints->CanReach(kLocation, 1, false, 0, nullptr))
                kBestTarget = kLocation;
        }
    }
    return kBestTarget;
}

// Linux XP2 RVA 0x2197f40
void Tactical::PlotPillageMoves(AiTargetType targetType) {
    const Map::Instance* map = Context::Globals::GetMap();
    Interfaces::ILogFile1* log = Context::Globals::GetLogging()->GetLogFile(AI_TACTICAL_LOGGING);
    m_UnitsForMove.clear();
    auto it = m_pPlayer->GetTargets().begin();
    for (; it != m_pPlayer->GetTargets().end(); ++it) {
        if (it->TargetType != targetType) continue;
        const PlotCoord& location = it->Location;
        const Map::Plot::Instance* plot = map->GetPlot(location);
        if (!FindUnitsInStrikingDistance(plot, 1, false, false, m_zombieType)) continue;
        if (log && log->IsEnabled()) {
            log->Message("%d, %d, %s, %s, %s, %s (%d), Available Units: %d",
                         Context::Globals::GetGame()->GetCurrentGameTurn(), m_pPlayer->GetID(),
                         "Pillage Improvement", Targets::TargetName(targetType), "?",
                         Definitions::GetUnitDefinitions()
                             .At(uint(m_UnitsForMove[0].GetUnitType()))->GetUnitType(),
                         m_UnitsForMove[0].GetID(), m_UnitsForMove.size());
        }
        ExecutePillage(*it);
    }
}

// Linux XP2 RVA 0x21982e0
void Tactical::PlotPromotionMoves() {
    m_UnitsForMove.clear();
    Interfaces::ILogFile1* log = Context::Globals::GetLogging()->GetLogFile(AI_TACTICAL_LOGGING);
    IdList::iterator it = m_CurrentTurnUnits.begin();
    for (; it != m_CurrentTurnUnits.end(); ++it) {
        Unit::Instance* pUnit = m_pPlayer->GetUnits().Find(*it);
        if (!pUnit || pUnit->IsDelayedDeath() || !pUnit->GetExperience().CanPromote()) continue;
        TacticalUnit tacUnit;
        tacUnit.SetID(pUnit->GetID());
        tacUnit.SetUnitType(pUnit->GetType());
        tacUnit.SetAuxIntData(pUnit->GetCombat(false));
        m_UnitsForMove.push_back(tacUnit);
        if (log && log->IsEnabled()) {
            log->Message("%d, %d, %s, , , %s (%d), ",
                         Context::Globals::GetGame()->GetCurrentGameTurn(), m_pPlayer->GetID(),
                         "Promote", Definitions::GetUnitDefinitions()
                             .At(uint(pUnit->GetType()))->GetUnitType(), pUnit->GetID());
        }
    }
    if (m_UnitsForMove.size()) ExecutePromotions();
}

// Linux XP2 RVA 0x2197a00
void Tactical::PlotHealMoves() {
    m_UnitsForMove.clear();
    Interfaces::ILogFile1* log = Context::Globals::GetLogging()->GetLogFile(AI_TACTICAL_LOGGING);
    IdList::iterator it = m_CurrentTurnUnits.begin();
    for (; it != m_CurrentTurnUnits.end(); ++it) {
        Unit::Instance* pUnit = m_pPlayer->GetUnits().Find(*it);
        if (!pUnit || pUnit->IsDelayedDeath() || pUnit->GetDamage() <= 0 || pUnit->IsEmbarked())
            continue;
        const InfluenceMap& influenceMap = m_pPlayer->GetInfluenceMap();
        const Map::Plot::Instance* plot = pUnit->GetPlot();
        if (influenceMap.GetInfluence(plot->GetIndex()) > 0) continue;
        TacticalUnit tacUnit;
        tacUnit.SetID(pUnit->GetID());
        tacUnit.SetUnitType(pUnit->GetType());
        tacUnit.SetAuxIntData(pUnit->GetCombat(false));
        m_UnitsForMove.push_back(tacUnit);
        if (log && log->IsEnabled()) {
            log->Message("%d, %d, %s, , , %s (%d), ",
                         Context::Globals::GetGame()->GetCurrentGameTurn(), m_pPlayer->GetID(),
                         "Heal", Definitions::GetUnitDefinitions()
                             .At(uint(pUnit->GetType()))->GetUnitType(), pUnit->GetID());
        }
    }
    if (m_UnitsForMove.size()) ExecuteHealMoves();
}

// Linux XP2 RVA 0x219d260
bool Tactical::MoveToEmptySpaceNearTarget(Unit::Instance* pUnit, PlotCoord kTarget, bool) {
    const Map::Instance* pMap = Context::Globals::GetMap();
    PlotCoord kBestDest;
    const Map::Plot::Instance* plot = pMap->GetPlot(kTarget);
    if (plot) {
        const int range = pUnit->GetRange() < 2 ? 1 : pUnit->GetRange();
        const Planning::Instance* unitPlanning = pUnit->GetAiPlanner();
        if (unitPlanning) {
            const uint uiLayerID = pUnit->GetLocationLayer();
            const Map::UnitContainer& mapUnits = pMap->GetUnits();
            for (const Planning::Instance::MoveInformation& movePlot : *unitPlanning) {
                if (movePlot.NumTurns != 1) continue;
                if (pMap->GetPlotDistance(plot->GetLocation(), movePlot.ReachablePosition) > range)
                    continue;
                const Map::ComponentIDFixedVector& plotUnits =
                    mapUnits.GetUnits(movePlot.ReachablePosition, uiLayerID);
                const int friendlyUnits = Unit::Placement::GetFriendlyUnitsOfTypeCount(
                    pUnit->GetFormation(), plotUnits, false);
                if (friendlyUnits != static_cast<int>(movePlot.ReachablePosition == pUnit->GetLocation()))
                    continue;
                kBestDest = movePlot.ReachablePosition;
                break;
            }
        }
    }
    if (!kBestDest.IsValid()) return false;

    ExecuteMoveToPlot(pUnit->GetID(), kBestDest, false);
    ::fprintf(stdout,
              "Chasing target at: %d, %d. Moving Unit ID: %d. Adjacent hex is: %d, %d. Distance: %d",
              kTarget.x, kTarget.y, pUnit->GetID(), kBestDest.x, kBestDest.y, 0x7fffffff);
    return true;
}

} // namespace GameCore::AI
