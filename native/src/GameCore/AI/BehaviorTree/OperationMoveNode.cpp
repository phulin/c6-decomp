#include "FixedPointT.inl"
#include "Types/Vector.inl"
#include "GameCore/AI/BehaviorTree/SharedData.inl"
#include "GameCore/AI/BehaviorTree/OperationMoveNode.hpp"
#include "GameCore/AI/BehaviorTree/BehaviorTree.inl"
#include "GameCore/AI/BehaviorTree/NodeData.hpp"
#include "GameCore/AI/Operation/Operation.hpp"
#include "GameCore/AI/Operation/OperationTeam.hpp"
#include "GameCore/AI/GrandStrategic.hpp"
#include "GameCore/AI/Planning/Instance.hpp"
#include "GameCore/AI/UnitProduction.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/UnitAiType.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Formation/Movement.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Map/Hexspace/Functions.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Functions.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Area/Instance.hpp"
#include "GameCore/Map/Region/Instance.hpp"
#include "GameCore/Map/UnitContainer.hpp"
#include "GameCore/Interfaces/ILogFile1.hpp"
#include "GameCore/Interfaces/ILoggingManager1.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Unit/Commands/Manager.hpp"
#include "GameCore/Unit/Commands/Paradrop.hpp"
#include "GameCore/Unit/Commands/Request.hpp"
#include "GameCore/Unit/Commands/ResultsType.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/MovementModifiers.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/MoveTo.hpp"
#include "GameCore/Unit/Operations/Request.hpp"
#include "GameCore/Unit/Placement.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "GameCore/IdList.hpp"
#include "Data/TypedVariant.hpp"
#include "Data/TypedVariantMap.hpp"
#include "HEXVec_i.hpp"

#include <algorithm>
#include <climits>

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26fa1d0
ACTION_STATE OperationMoveNode::Update(NodeData & data, const Player::Instance & owner, BehaviorTree & currentTree) {
    OperationMoveData & myData = data.OperationMove;
    myData.GoodPosition = false;
    Operation::Operation * op = currentTree.EditOperation();
    const Map::Instance * map = Context::Globals::GetMap();

    int groupingDistance = 1;
    if (myData.InterUnitDistance.Get()) groupingDistance = *myData.InterUnitDistance.Get();
    int goalDistance = 0;
    if (myData.NearestUnit.Get()) goalDistance = *myData.NearestUnit.Get();
    if (goalDistance < 0) return ACTION_STATE::BT_ERROR;

    if (myData.LeaderAiType == static_cast<UnitAITypes>(0)) {
        myData.LeaderAiType = static_cast<UnitAITypes>(-1);
        if (myData.LeaderUnitTag.Get()) {
            uint leaderHash = Utilities::MakeHash(myData.LeaderUnitTag.Get()->c_str());
            const auto & aiTypes = Definitions::GetUnitAiTypeDefinitions();
            auto aiTypeRef = std::find_if(aiTypes.begin(), aiTypes.end(),
                [leaderHash](const Definition::UnitAiType * const & aiType) {
                    return aiType->GetAiTypeHash() == leaderHash;
                });
            if (aiTypeRef != aiTypes.end())
                myData.LeaderAiType = static_cast<UnitAITypes>((*aiTypeRef)->GetCollectionIndex());
        }
    }

    if (!myData.RequestId) {
        for (auto & team : *op) myData.RequestId = team.AddUnitList();
    }
    if (!myData.VerifyRequestId) {
        for (auto & team : *op) myData.VerifyRequestId = team.AddUnitList();
    }

    const bool needsLeader = myData.LeaderAiType != static_cast<UnitAITypes>(-1);
    bool isFirstTeam = true;
    bool nonverifyingLeader = false;
    for (auto & team : *op) {
        if (team.IsReady(&owner, op->IsEmergencyOperation()) && !team.size()) continue;

        int position = 1;
        if (myData.MovePosition.Get()) position = *myData.MovePosition.Get();
        if (position < 0 || position >= 6) return ACTION_STATE::BT_ERROR;
        PlotCoord goal = team.GetOpPosition(static_cast<Operation::OPERATION_POINTS>(position));
        if (!goal.IsValid()) {
            return position == 0 ? ACTION_STATE::BT_SUCCESS : ACTION_STATE::BT_FAILURE;
        }

        const auto closer = [&](const Unit::Instance * a, const Unit::Instance * b) {
            return map->GetPlotDistance(a->GetLocation(), goal) <
                   map->GetPlotDistance(b->GetLocation(), goal);
        };
        const auto isLeader = [&](const Unit::Instance * unit) {
            return UnitProduction::HasUnitAiType(unit->GetType(), myData.LeaderAiType);
        };

        IdList nonVerifyingUnits;
        if (myData.VerifyRequestId && team.HasUnitList(static_cast<uint>(myData.VerifyRequestId))) {
            nonVerifyingUnits = team.GetUnitList(static_cast<uint>(myData.VerifyRequestId));
            if (team.GetUnitListLocation(static_cast<uint>(myData.VerifyRequestId)) != goal)
                nonVerifyingUnits.clear();
        } else {
            for (unsigned int unitId : team) nonVerifyingUnits.push_back(unitId);
        }
        if (!myData.IgnoreNewRecruits.Get() || !*myData.IgnoreNewRecruits.Get()) {
            const IdList & newUnits = team.GetNewUnits();
            nonVerifyingUnits.push_back(newUnits.begin(), static_cast<unsigned int>(newUnits.size()));
        }

        bool hasLeader = !needsLeader;
        using UnitVector = Types::Vector<const Unit::Instance *, Types::LinearAlloc::Default<1, 0>>;
        UnitVector units;
        units.reserve(team.size());
        for (unsigned int unitId : team) {
            const Unit::Instance * unit = owner.GetUnits().Find(unitId);
            if (!unit || unit->GetMovementModifiers().CanParadrop()) continue;
            auto verified = std::find(nonVerifyingUnits.begin(), nonVerifyingUnits.end(), unitId);
            if (verified != nonVerifyingUnits.end()) {
                if (!needsLeader || !UnitProduction::HasUnitAiType(unit->GetType(), myData.LeaderAiType)) continue;
                nonVerifyingUnits.erase(verified);
                nonverifyingLeader = true;
            } else {
                units.push_back(unit);
            }

            if (!needsLeader || !UnitProduction::HasUnitAiType(unit->GetType(), myData.LeaderAiType)) continue;
            if (unit->GetLocation() == goal ||
                Formation::Movement::TestMoveTo(unit->GetFormation(), goal, 0x14) != 0) {
                if (position == 0) {
                    const PlotCoord rally = team.GetOpPosition(Operation::OP_RALLY_POSITION);
                    const PlotCoord & unitLocation = unit->GetLocation();
                    const HEXVec_i unitPosition(Map::Hexspace::PlotXToX(unitLocation), unitLocation.y);
                    const HEXVec_i rallyPosition(Map::Hexspace::PlotXToX(goal), goal.y);
                    const HEXVec_i targetPosition(Map::Hexspace::PlotXToX(rally), rally.y);
                    const int projection = (unitPosition.i - rallyPosition.i) * (rallyPosition.i - targetPosition.i) +
                                           (unitPosition.j - rallyPosition.j) * (rallyPosition.j - targetPosition.j) +
                                           (unitPosition.k - rallyPosition.k) * (rallyPosition.k - targetPosition.k);
                    if (projection < 0) return ACTION_STATE::BT_SUCCESS;
                }
            } else {
                if (position != 1) return ACTION_STATE::BT_SUCCESS;
                bool hasGoodTarget = false;
                if (op->HasBackupTarget()) {
                    op->SwitchToBackupTarget();
                    goal = op->GetTargetPoint();
                    hasGoodTarget = Formation::Movement::TestMoveTo(unit->GetFormation(), goal, 0) != 0;
                }
                if (!hasGoodTarget) {
                    if (myData.LeaderAiType != static_cast<UnitAITypes>(0)) return ACTION_STATE::BT_FAILURE;
                    const Map::Plot::Instance * plot = unit->GetPlot();
                    if (!plot) return ACTION_STATE::BT_FAILURE;
                    const Map::Area::Instance * area = plot->GetArea();
                    if (!area || owner.GetGrandStrategicAI().GetBestSettleLocationInArea(goal, area->GetID()) <= 0 ||
                        Formation::Movement::TestMoveTo(unit->GetFormation(), goal, 0) == 0) return ACTION_STATE::BT_FAILURE;
                    op->SetTargetAndRallyPoints(goal, goal);
                }
            }
            hasLeader = true;
        }
        if (!currentTree.CanRecruit() && !hasLeader) return ACTION_STATE::BT_FAILURE;

        std::stable_sort(units.begin(), units.end(), closer);
        bool willReachThisTurn = false;
        if (isFirstTeam && !units.empty()) {
            myData.GoodPosition = map->GetPlotDistance(units.front()->GetLocation(), goal) <= goalDistance;
            willReachThisTurn = myData.GoodPosition;
            if (!myData.GoodPosition) {
                const Unit::Instance * unit = units.front();
                if (hasLeader) {
                    auto leader = std::find_if(units.begin(), units.end(), isLeader);
                    if (leader != units.end()) unit = *leader;
                }
                const AI::Planning::Instance * unitPlanning = unit->GetAiPlanner();
                if (unitPlanning)
                    willReachThisTurn = unitPlanning->CanReach(goal, 1, true, static_cast<uint>(goalDistance), nullptr);

                IdList deadUnits;
                for (unsigned int unitId : nonVerifyingUnits) {
                    const Unit::Instance * nonVerifyingUnit = owner.GetUnits().Find(unitId);
                    if (!nonVerifyingUnit || nonVerifyingUnit->IsDelayedDeath()) {
                        deadUnits.push_back(unitId);
                    } else if (map->GetPlotDistance(nonVerifyingUnit->GetLocation(), goal) <= goalDistance) {
                        willReachThisTurn = myData.GoodPosition = true;
                        units.push_back(nonVerifyingUnit);
                    }
                }
                nonVerifyingUnits.erase(
                    std::remove_if(nonVerifyingUnits.begin(), nonVerifyingUnits.end(), [&](unsigned int unitId) {
                        return std::find(deadUnits.begin(), deadUnits.end(), unitId) != deadUnits.end();
                    }), nonVerifyingUnits.end());
                if (myData.GoodPosition) {
                    std::stable_sort(units.begin(), units.end(), closer);
                    nonVerifyingUnits.erase(
                        std::remove_if(nonVerifyingUnits.begin(), nonVerifyingUnits.end(), [&](unsigned int unitId) {
                            return std::any_of(units.begin(), units.end(), [&](const Unit::Instance * unit) {
                                return unit->GetID() == unitId;
                            });
                        }), nonVerifyingUnits.end());
                }
            }
        } else if (!nonVerifyingUnits.empty()) {
            Types::Vector<Unit::Instance *, Types::LinearAlloc::Default<1, 0>> nonVerUnits;
            for (unsigned int unitId : nonVerifyingUnits) {
                Unit::Instance * unit = owner.GetUnits().Find(unitId);
                if (unit) nonVerUnits.push_back(unit);
            }
            if (!nonVerUnits.empty()) {
                std::stable_sort(nonVerUnits.begin(), nonVerUnits.end(), [&](const Unit::Instance * a, const Unit::Instance * b) {
                    return closer(a, b);
                });
                units.push_back(nonVerUnits.front());
                const unsigned int promotedId = nonVerUnits.front()->GetID();
                auto promoted = std::find(nonVerifyingUnits.begin(), nonVerifyingUnits.end(), promotedId);
                if (promoted != nonVerifyingUnits.end()) nonVerifyingUnits.erase(promoted);
                willReachThisTurn = myData.GoodPosition = map->GetPlotDistance(units.front()->GetLocation(), goal) <= goalDistance;
            }
        }

        if (myData.AlwaysRunning.Get() && *myData.AlwaysRunning.Get()) {
            myData.GoodPosition = false;
            return ACTION_STATE::BT_RUNNING;
        }
        if (!nonverifyingLeader && (willReachThisTurn || myData.GoodPosition) && position == 1)
            return ACTION_STATE::BT_SUCCESS;

        auto start = units.begin();
        auto connected = std::find_if_not(start, units.end(), [&](const Unit::Instance * unit) {
            return map->GetPlotDistance(unit->GetLocation(), goal) <= groupingDistance;
        });
        while (isFirstTeam && groupingDistance > 0 && start != connected) {
            const auto nearest = [&](const Unit::Instance * unit) {
                int bestDistance = -1;
                for (auto it = start; it != connected; ++it) {
                    const int distance = map->GetPlotDistance(unit->GetLocation(), (*it)->GetLocation());
                    if (bestDistance < 0 || distance < bestDistance) bestDistance = distance;
                }
                return bestDistance;
            };
            std::sort(connected, units.end(), [&](const Unit::Instance * a, const Unit::Instance * b) {
                return nearest(a) < nearest(b);
            });
            auto next = std::find_if_not(start, units.end(), [&](const Unit::Instance * unit) {
                return nearest(unit) <= groupingDistance;
            });
            start = connected;
            connected = next;
        }
        if (isFirstTeam && groupingDistance && 2 * (units.end() - connected) >=
                                                    static_cast<long>(units.size()))
            myData.GoodPosition = false;
        if (team.HasUnitList(static_cast<uint>(myData.RequestId)))
            team.GetUnitList(static_cast<uint>(myData.RequestId)).clear();
        nonverifyingLeader = false;
        if (groupingDistance > 0 && !nonVerifyingUnits.empty()) {
            auto removePt = std::remove_if(nonVerifyingUnits.begin(), nonVerifyingUnits.end(),
                [&](const unsigned int & unitId) {
                    const Unit::Instance * unit = owner.GetUnits().Find(unitId);
                    if (!unit) return true;
                    for (auto member = units.begin(); member != connected; ++member) {
                        if (map->GetPlotDistance(unit->GetLocation(), (*member)->GetLocation()) <= groupingDistance)
                            return true;
                    }
                    return false;
                });
            for (auto it = removePt; it != nonVerifyingUnits.end(); ++it) {
                Unit::Instance * unit = owner.GetUnits().Find(*it);
                if (unit && map->GetPlotDistance(unit->GetLocation(), goal) <= goalDistance) {
                    myData.GoodPosition = true;
                    break;
                }
            }
            nonVerifyingUnits.erase(removePt, nonVerifyingUnits.end());
            if (needsLeader) {
                for (unsigned int unitId : nonVerifyingUnits) {
                    Unit::Instance * unit = owner.GetUnits().Find(unitId);
                    if (unit && isLeader(unit)) nonverifyingLeader = true;
                }
            }
            if (team.HasUnitList(static_cast<uint>(myData.VerifyRequestId)))
                team.GetUnitList(static_cast<uint>(myData.VerifyRequestId)) = nonVerifyingUnits;
            if (team.HasUnitListLocation(static_cast<uint>(myData.VerifyRequestId)))
                team.GetUnitListLocation(static_cast<uint>(myData.VerifyRequestId)) = goal;
        }
        isFirstTeam = false;
    }
    return !nonverifyingLeader && myData.GoodPosition ? ACTION_STATE::BT_SUCCESS : ACTION_STATE::BT_RUNNING;
}

// Linux XP2 RVA 0x26fbae0
void OperationMoveNode::Execute(NodeData & data, BehaviorTree & currentTree, Manager &, Player::Instance & player) {
    OperationMoveData & myData = data.OperationMove;
    Operation::OPERATION_POINTS movePoint = static_cast<Operation::OPERATION_POINTS>(0);
    if (myData.MovePosition.Get()) movePoint = static_cast<Operation::OPERATION_POINTS>(*myData.MovePosition.Get());
    const Operation::Operation * op = currentTree.GetOperation();
    const Map::Instance * map = Context::Globals::GetMap();

    for (const auto & team : *op) {
        for (unsigned int unitId : team) {
            Unit::Instance * unit = player.GetUnits().Find(unitId);
            if (unit && unit->HasPendingOperations()) Unit::Operations::Manager::Edit().Clear(unit);
        }
    }
    if (op->IsReady() && myData.GoodPosition && myData.LeaderAiType == static_cast<UnitAITypes>(-1)) return;
    if (player.IsHuman()) return;

    const bool weaker = op->GetCombatStrength() < op->GetTargetStrength();
    int groupingDistance = 1;
    if (myData.InterUnitDistance.Get()) groupingDistance = *myData.InterUnitDistance.Get();
    for (const auto & team : *op) {
        const PlotCoord & point = team.GetOpPosition(movePoint);
        if (!point.IsValid()) continue;
        Interfaces::ILogFile1 * log = Context::Globals::GetLogging()->GetLogFile(0x52137a3f);

        IdList nonMovingUnits;
        if (myData.RequestId)
            nonMovingUnits = team.GetUnitList(static_cast<uint>(myData.RequestId));
        using UnitVector = Types::Vector<Unit::Instance *, Types::LinearAlloc::Default<1, 0>>;
        UnitVector mobileUnits;
        for (unsigned int unitId : team) {
            Unit::Instance * unit = player.GetUnits().Find(unitId);
            if (!unit || unit->IsDelayedDeath() || unit->GetMovesRemaining() == FixedPoint(0)) continue;
            if (std::find(nonMovingUnits.begin(), nonMovingUnits.end(), unitId) != nonMovingUnits.end()) {
                unit->FinishMoves();
                unit->SetProcessedTurn(true);
                if (log) {
                    const int gameTurn = Context::Globals::GetGame()->GetCurrentGameTurn();
                    const PlayerTypes ownerId = player.GetID();
                    const char * operationName = op->GetOpDef().OpName.c_str();
                    const auto & unitDefinitions = Definitions::GetUnitDefinitions();
                    const auto * unitDefinition = unitDefinitions.At(static_cast<unsigned int>(unit->GetType()));
                    const char * unitType = unitDefinition->GetUnitType();
                    log->Message("%d, %d, %s, Operation Move Nonmoving unit, %s, %d:%d",
                                 gameTurn, ownerId, operationName, unitType,
                                 unit->GetLocation().x, unit->GetLocation().y);
                }
            } else {
                mobileUnits.push_back(unit);
            }
        }
        std::stable_sort(mobileUnits.begin(), mobileUnits.end(), [&](const Unit::Instance * a, const Unit::Instance * b) {
            return map->GetPlotDistance(a->GetLocation(), point) < map->GetPlotDistance(b->GetLocation(), point);
        });
        for (Unit::Instance * unit : mobileUnits) {
            const AI::Planning::Instance * unitPlanning = unit->GetAiPlanner();
            const int mapWidth = map->GetGridWidth();
            const int mapHeight = map->GetGridHeight();
            const bool wrapX = map->IsWrapX();
            const bool wrapY = map->IsWrapY();
            const int goalX = Map::CoordRange(point.x, mapWidth, wrapX);
            const int goalY = Map::CoordRange(point.y, mapHeight, wrapY);
            PlotCoord goalPos = goalX >= 0 && goalY < mapHeight && goalX < mapWidth && goalY >= 0
                ? PlotCoord(goalX, goalY) : PlotCoord();
            int flags = 0x1001;
            if (myData.CanExplore.Get() && *myData.CanExplore.Get() && !player.IsBarbarian()) flags = 0x1000;
            if (Context::Globals::GetParameters()->PLOT_WATER_DAMAGE_BASE() > 0) flags |= 0x80;
            if (unit->IsDelayedDeath()) continue;

            const Formation::Instance * formation = unit->GetFormation();
            const uint unitCount = formation->GetUnitCount();
            const Map::ComponentIDFixedVector & plotUnits = map->GetUnits().GetUnits(
                point, unit->GetLocationLayer());
            if ((weaker && (!unit->GetCombat(false) || formation->IncludesUnitOfClass(static_cast<FormationClassTypes>(2)))) ||
                (!unit->GetCombat(false) && unitCount == 1)) flags |= 8;
            if (unit->GetDomain() == static_cast<DomainTypes>(2) &&
                !formation->IncludesUnitOfClass(static_cast<FormationClassTypes>(3))) flags |= 0x8000;
            int range = std::min(groupingDistance,
                unitCount > 1 || (unitCount <= 1 &&
                    UnitProduction::HasUnitAiType(unit->GetType(), myData.LeaderAiType))
                    ? 0 : unit->GetRange());
            if (unit->GetLocation() != goalPos &&
                (!Unit::Placement::IsValidLocation(unit, goalPos, 0x40, nullptr, INT_MAX, {}) ||
                 Unit::Placement::HasVisibleEnemyUnit(player.GetID(), plotUnits) ||
                 Unit::Placement::GetFriendlyUnitsOfTypeCount(formation, plotUnits, false))) {
                range = std::max(range, 1);
            } else if (groupingDistance > 0 && myData.LeaderAiType != static_cast<UnitAITypes>(-1) &&
                       unitCount == 1 &&
                       !UnitProduction::HasUnitAiType(unit->GetType(), myData.LeaderAiType)) {
                range = std::max(range, 1);
            }

            const PlotCoord originalGoalPos = goalPos;
            const bool hasGoodTarget = unitPlanning &&
                unitPlanning->CanReach(point, 2, false, static_cast<uint>(range), &goalPos);
            if (range > 0) {
                if (!hasGoodTarget || !map->GetPlot(point)->GetRegion() || !map->GetPlot(goalPos)->GetRegion() ||
                    map->GetPlot(point)->GetRegion()->GetID() != map->GetPlot(goalPos)->GetRegion()->GetID()) {
                    goalPos = originalGoalPos;
                    int closestValidDistance = -1;
                    bool hasGoalInRegion = false;
                    const IDType goalRegion = map->GetPlot(point)->GetRegion() ?
                        map->GetPlot(point)->GetRegion()->GetID() : static_cast<IDType>(-1);
                    map->IterateNeighbors(point, static_cast<uint>(range),
                                          [&closestValidDistance, &hasGoalInRegion, &map, &goalPos,
                                           goalRegion, unit](const Map::Plot::Instance * candidate) {
                        const Map::Region::Instance * candidateRegion = candidate->GetRegion();
                        const uint candidateRegionId = candidateRegion ? candidateRegion->GetID() : UINT32_MAX;
                        const bool candidateInRegion = candidateRegionId != UINT32_MAX && candidateRegionId == goalRegion;
                        const int distance = map->GetPlotDistance(unit->GetLocation(), candidate->GetLocation());
                        if (closestValidDistance != -1 &&
                            (candidateInRegion == hasGoalInRegion ? distance >= closestValidDistance : !candidateInRegion)) return;
                        if (unit->GetPlot() != candidate) {
                            const Map::ComponentIDFixedVector & candidateUnits =
                                map->GetUnits().GetUnits(candidate->GetLocation(), unit->GetLocationLayer());
                            for (const Player::ComponentID & other : candidateUnits) {
                                if (other.GetPlayer() == unit->GetOwner() &&
                                    !unit->GetFormation()->CanAddUnit(other.GetID())) return;
                            }
                        }
                        if (!Unit::Placement::IsValidLocation(unit, candidate->GetLocation(), 0, nullptr, INT_MAX, {})) return;
                        closestValidDistance = distance;
                        goalPos = candidate->GetLocation();
                        hasGoalInRegion = candidateInRegion;
                    });
                    if (!goalPos.IsValid()) {
                        goalPos = point;
                        flags |= 0x10;
                    }
                }
            }

            unit->SetProcessedTurn(true);
            if (unit->GetMovementModifiers().CanParadrop() && unitCount == 1 && unitPlanning &&
                !unitPlanning->CanReach(point, 2, false, static_cast<uint>(range), nullptr)) {
                Unit::Commands::Request paradropRequest;
                PlotCoord startPosition;
                Unit::Commands::Paradrop::MakeRequests(startPosition, &paradropRequest);
                Unit::Commands::ResultsType results;
                if (Unit::Commands::Manager::Edit().CanStart(unit, paradropRequest, false, &results)) {
                    const uint targetArrayId = 0x7341ab55;
                    const int * const & targetPlots = results.GetVariant(targetArrayId).GetAs<int>();
                    int numTargetPlots = results.GetVariant(targetArrayId).GetElementCount();
                    const Map::Plot::Instance * targetPlot = map->GetPlot(goalPos);
                    int goalIndex = targetPlot ? targetPlot->GetIndex() : -1;
                    int bestRange = -1;
                    int bestPlot = -1;
                    for (int i = 0; i < numTargetPlots; ++i) {
                        const int & currentTarget = targetPlots[i];
                        int distToGoal = map->GetPlotDistance(goalIndex, currentTarget);
                        if (bestRange < 0 || distToGoal < bestRange) {
                            bestPlot = currentTarget;
                            bestRange = distToGoal;
                        }
                    }
                    if (bestPlot >= 0) {
                        const Map::Plot::Instance * plot = map->GetPlot(bestPlot);
                        Unit::Commands::Paradrop::MakeRequests(plot->GetLocation(), &paradropRequest);
                        Unit::Commands::Manager::Edit().Execute(unit, paradropRequest);
                    }
                }
            } else {
                Unit::Operations::Manager::Edit().Add(
                    unit, Unit::Operations::MoveTo::MakeRequest(goalPos.x, goalPos.y, flags),
                    Unit::Operations::USE_REQUEST);
            }
        }
    }
}

} // namespace GameCore::AI::BehaviorTree
