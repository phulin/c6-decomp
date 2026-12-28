#include "ASL/StdLib/Sort.inl"
#include "GameCore/Player/Instance.inl"
#include "GameCore/TPlotCoord2.inl"
#include "GameCore/Map/Plot/GeographyAccess.inl"
#include "GameCore/Map/Region/Instance.inl"
#include "GameCore/PlotCoordOperations.inl"
#include "GameCore/Unit/FormationAccess.inl"
#include "GameCore/Unit/Instance.inl"
#include "GameCore/Map/IInstance.inl"
#include "FixedPointT.inl"
#include "Types/VectorEraseRange.inl"
#include "GameCore/AI/BehaviorTree/SharedData.inl"
#include "GameCore/AI/BehaviorTree/OperationMoveNode.hpp"
#include "GameCore/AI/BehaviorTree/BehaviorTree.inl"
#include "GameCore/AI/BehaviorTree/NodeData.hpp"
#include "GameCore/AI/Operation/Operation.hpp"
#include "GameCore/AI/Operation/OperationTeamMovement.inl"
#include "GameCore/AI/GrandStrategic.hpp"
#include "GameCore/AI/Planning/Instance.hpp"
#include "GameCore/AI/UnitProduction.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Context/Parameters.inl"
#include "GameCore/Definition/UnitAiType.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Formation/Movement.hpp"
#include "GameCore/Game/WaterDamageParameters.inl"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Map/Hexspace/Functions.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/CoordRange.inl"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Area/Instance.hpp"
#include "GameCore/Map/Region/Instance.hpp"
#include "GameCore/Map/UnitContainer.hpp"
#include "GameCore/Interfaces/ILogFile1.hpp"
#include "GameCore/Interfaces/ILoggingManager1.hpp"
#include "GameCore/Player/ComponentID.inl"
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
#include "HEXVec_i.inl"
#include "HEXVecConstructors.inl"

#include <algorithm>
#include <climits>
#include "GameCore/PlotCoordDefault.inl"
#include "GameCore/PlotCoordXY.inl"
#include "au/GameCore/AI/BehaviorTree/OperationMoveNode.cpp.h"

// The equality operation is visible when XP2 instantiates inequality.
template bool GameCore::TPlotCoord2<int>::operator==(const GameCore::TPlotCoord2<int>&) const;

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26fa1d0
ACTION_STATE OperationMoveNode::Update(NodeData & data, const Player::Instance & owner, BehaviorTree & currentTree) {
    OperationMoveData & myData = data.OperationMove;
    myData.GoodPosition = false;
    Operation::Operation * op = currentTree.EditOperation();
    const Map::Instance * map = Context::Globals::GetMap();

    int groupingDistance = myData.InterUnitDistance.Get() ? *myData.InterUnitDistance.Get() : 1;
    int goalDistance = myData.NearestUnit.Get() ? *myData.NearestUnit.Get() : 0;
    if (goalDistance < 0) return ACTION_STATE::BT_ERROR;

    if (myData.LeaderAiType == static_cast<UnitAITypes>(0)) {
        myData.LeaderAiType = static_cast<UnitAITypes>(-1);
        if (myData.LeaderUnitTag.Get()) {
            uint leaderHash = myData.LeaderUnitTag.Get()
                ? Utilities::MakeHash(myData.LeaderUnitTag.Get()->c_str()) : static_cast<uint>(-1);
            const auto & aiTypes = Definitions::GetUnitAiTypeDefinitions();
            auto aiTypeRef = std::find_if(aiTypes.begin(), aiTypes.end(),
                [&leaderHash](const Definition::UnitAiType * const & aiType) {
                    return aiType->GetAiTypeHash() == leaderHash;
                });
            if (aiTypeRef != aiTypes.end())
                myData.LeaderAiType = static_cast<UnitAITypes>((*aiTypeRef)->GetCollectionIndex());
        }
    }

    bool nonverifyingLeader = false;
    if (!myData.VerifyRequestId) {
        for (auto & team : *op) myData.VerifyRequestId = team.AddUnitList();
    }
    if (!myData.RequestId) {
        for (auto & team : *op) myData.RequestId = team.AddUnitList();
    }

    bool isFirstTeam = true;
    for (auto & team : *op) {
        if (team.IsReady(&owner, op->IsEmergencyOperation()) && !team.size()) continue;

        // XP2 assumes that a supplied position indexes the operation points for this team.
        PlotCoord goal = team.GetOpPosition(myData.MovePosition.Get()
            ? static_cast<Operation::OPERATION_POINTS>(*myData.MovePosition.Get()) : Operation::OP_TARGET_POSITION);
        if (!goal.IsValid()) {
            return myData.MovePosition.Get() && *myData.MovePosition.Get() == Operation::OP_RALLY_POSITION
                ? ACTION_STATE::BT_SUCCESS : ACTION_STATE::BT_FAILURE;
        }

        IdList nonVerifyingUnits;
        if (myData.VerifyRequestId && team.HasUnitList(static_cast<uint>(myData.VerifyRequestId))) {
            nonVerifyingUnits = team.GetUnitList(static_cast<uint>(myData.VerifyRequestId));
            if (team.GetUnitListLocation(static_cast<uint>(myData.VerifyRequestId)) != goal)
                nonVerifyingUnits.clear();
        } else {
            for (unsigned int unitId : team) nonVerifyingUnits.push_back(unitId);
        }
        if (!myData.IgnoreNewRecruits.Get() || !*myData.IgnoreNewRecruits.Get()) {
            nonVerifyingUnits.push_back(team.GetNewUnits().data(), static_cast<unsigned int>(team.GetNewUnits().size()));
        }

        bool hasLeader = myData.LeaderAiType == UnitAITypes::NO_UNIT_AI;
        using UnitVector = ::Types::Vector<const Unit::Instance *, ::Types::LinearAlloc::Default<1, 0>>;
        UnitVector units;
        units.reserve(team.size());
        for (unsigned int unitId : team) {
            const Unit::Instance * unit = owner.GetUnits().Find(unitId);
            if (unit && !unit->GetMovementModifiers().CanParadrop()) {
                if (std::find(nonVerifyingUnits.begin(), nonVerifyingUnits.end(), unitId) != nonVerifyingUnits.end()) {
                    if (myData.LeaderAiType != UnitAITypes::NO_UNIT_AI &&
                        UnitProduction::HasUnitAiType(unit->GetType(), myData.LeaderAiType)) {
                        nonVerifyingUnits.erase(
                            std::remove(nonVerifyingUnits.begin(), nonVerifyingUnits.end(), unit->GetID()),
                            nonVerifyingUnits.end());
                        nonverifyingLeader = true;
                    }
                } else {
                    units.push_back(unit);
                }

                if (myData.LeaderAiType != UnitAITypes::NO_UNIT_AI &&
                    UnitProduction::HasUnitAiType(unit->GetType(), myData.LeaderAiType)) {
                    if (unit->GetLocation() != goal &&
                        Formation::Movement::TestMoveTo(unit->GetFormation(), goal, 0x14) == 0) {
                        if (myData.MovePosition.Get() && *myData.MovePosition.Get() != Operation::OP_TARGET_POSITION)
                            return ACTION_STATE::BT_SUCCESS;
                        bool hasGoodTarget = false;
                        if (op->HasBackupTarget()) {
                            op->SwitchToBackupTarget();
                            goal = op->GetTargetPoint();
                            hasGoodTarget = Formation::Movement::TestMoveTo(unit->GetFormation(), goal, 0) != 0;
                        }
                        if (!hasGoodTarget && myData.LeaderAiType == UnitAITypes::UNITAI_SETTLE && unit->GetPlot()) {
                            // XP2 expects the settler plot to have an area.
                            int currentArea = unit->GetPlot()->GetArea()->GetID();
                            if (owner.GetGrandStrategicAI().GetBestSettleLocationInArea(goal, currentArea) > 0 &&
                                Formation::Movement::TestMoveTo(unit->GetFormation(), goal, 0) != 0) {
                                op->SetTargetAndRallyPoints(goal, goal);
                                hasGoodTarget = true;
                            }
                        }
                        if (!hasGoodTarget) return ACTION_STATE::BT_FAILURE;
                    } else if (myData.MovePosition.Get() && *myData.MovePosition.Get() == Operation::OP_RALLY_POSITION) {
                        const PlotCoord targetPos = team.GetOpPosition(Operation::OP_TARGET_POSITION);
                        const HEXVec_i unitPosHex(Map::Hexspace::PlotXToX(unit->GetLocation()), unit->GetLocation().y);
                        const HEXVec_i goalPosHex(Map::Hexspace::PlotXToX(goal), goal.y);
                        const HEXVec_i targetPosHex(Map::Hexspace::PlotXToX(targetPos), targetPos.y);
                        if ((unitPosHex - goalPosHex).dot(goalPosHex - targetPosHex) < 0)
                            return ACTION_STATE::BT_SUCCESS;
                    }
                    hasLeader = true;
                }
            }
        }
        if (!currentTree.CanRecruit() && !hasLeader) return ACTION_STATE::BT_FAILURE;

        std::stable_sort(units.begin(), units.end(),
            [&map, &goal](const Unit::Instance * a, const Unit::Instance * b) {
                return map->GetPlotDistance(a->GetLocation(), goal) <
                       map->GetPlotDistance(b->GetLocation(), goal);
            });
        bool willReachThisTurn = false;
        if (units.size() && isFirstTeam) {
            myData.GoodPosition = map->GetPlotDistance(units[0]->GetLocation(), goal) <= goalDistance;
            willReachThisTurn = myData.GoodPosition;
            if (!myData.GoodPosition) {
                const Unit::Instance * unit = units[0];
                if (hasLeader) {
                    auto leader = std::find_if(units.begin(), units.end(), [&myData](const Unit::Instance * unit) {
                        return UnitProduction::HasUnitAiType(unit->GetType(), myData.LeaderAiType);
                    });
                    if (leader != units.end()) unit = *leader;
                }
                if (unit->GetAiPlanner() &&
                    unit->GetAiPlanner()->CanReach(goal, 1, true, static_cast<uint>(goalDistance), nullptr)) {
                    willReachThisTurn = true;
                }
            }
            if (!myData.GoodPosition && nonVerifyingUnits.size()) {
                IdList deadUnits;
                for (const unsigned int & unitId : nonVerifyingUnits) {
                    Unit::Instance * const nonVerifyingUnit = owner.GetUnits().Find(unitId);
                    if (!nonVerifyingUnit || nonVerifyingUnit->IsDelayedDeath()) {
                        deadUnits.push_back(unitId);
                    } else if (map->GetPlotDistance(nonVerifyingUnit->GetLocation(), goal) <= goalDistance) {
                        willReachThisTurn = myData.GoodPosition = true;
                        units.push_back(nonVerifyingUnit);
                    }
                }
                auto removePt = std::remove_if(nonVerifyingUnits.begin(), nonVerifyingUnits.end(),
                    [&](unsigned int unitId) {
                        return std::find(deadUnits.begin(), deadUnits.end(), unitId) != deadUnits.end();
                    });
                nonVerifyingUnits.erase(removePt, nonVerifyingUnits.end());
                if (myData.GoodPosition) {
                    std::stable_sort(units.begin(), units.end(),
                        [&map, &goal](const Unit::Instance * a, const Unit::Instance * b) {
                            return map->GetPlotDistance(a->GetLocation(), goal) <
                                   map->GetPlotDistance(b->GetLocation(), goal);
                        });
                    auto removePt = std::remove_if(nonVerifyingUnits.begin(), nonVerifyingUnits.end(),
                        [&](unsigned int unitId) {
                            return std::find_if(units.begin(), units.end(), [unitId](const Unit::Instance * unit) {
                                return unit->GetID() == unitId;
                            }) != units.end();
                        });
                    nonVerifyingUnits.erase(removePt, nonVerifyingUnits.end());
                }
            }
        } else if (nonVerifyingUnits.size()) {
            ::Types::Vector<Unit::Instance *, ::Types::LinearAlloc::Default<1, 0>> nonVerUnits;
            for (auto it = nonVerifyingUnits.begin(); it != nonVerifyingUnits.end(); ++it) {
                Unit::Instance * unit = owner.GetUnits().Find(*it);
                if (unit) nonVerUnits.push_back(unit);
            }
            if (nonVerUnits.size()) {
                std::stable_sort(nonVerUnits.begin(), nonVerUnits.end(),
                    [&map, &goal](const Unit::Instance * a, const Unit::Instance * b) {
                        return map->GetPlotDistance(a->GetLocation(), goal) <
                               map->GetPlotDistance(b->GetLocation(), goal);
                    });
                units.push_back(*nonVerUnits.begin());
                IDType promotedId = (*nonVerUnits.begin())->GetID();
                nonVerifyingUnits.erase(std::find_if(nonVerifyingUnits.begin(), nonVerifyingUnits.end(),
                    [promotedId](unsigned int id) { return id == promotedId; }));
                willReachThisTurn = myData.GoodPosition = map->GetPlotDistance(units[0]->GetLocation(), goal) <= goalDistance;
            }
        }

        if (myData.AlwaysRunning.Get() && *myData.AlwaysRunning.Get()) {
            myData.GoodPosition = false;
            return ACTION_STATE::BT_RUNNING;
        }
        if (!nonverifyingLeader && (willReachThisTurn || myData.GoodPosition) &&
            (!myData.MovePosition.Get() || *myData.MovePosition.Get() == Operation::OP_TARGET_POSITION))
            return ACTION_STATE::BT_SUCCESS;

        auto start = units.begin();
        auto connected = std::find_if_not(units.begin(), units.end(), [groupingDistance, goal, &map](const Unit::Instance * unit) {
            return map->GetPlotDistance(unit->GetLocation(), goal) <= groupingDistance;
        });
        const auto coherenceSort = [&start, &connected, &map](const Unit::Instance * a, const Unit::Instance * b) {
            int bestA = -1;
            for (auto it = start; it != connected; ++it) {
                const int distance = map->GetPlotDistance(a->GetLocation(), (*it)->GetLocation());
                if (bestA < 0 || distance <= bestA) bestA = distance;
            }
            int bestB = -1;
            for (auto it = start; it != connected; ++it) {
                const int distance = map->GetPlotDistance(b->GetLocation(), (*it)->GetLocation());
                if (bestB < 0 || distance <= bestB) bestB = distance;
            }
            return bestA < bestB;
        };
        const auto inFlock = [&start, &connected, &groupingDistance, &map](const Unit::Instance * unit) {
            for (auto it = start; it != connected; ++it) {
                if (map->GetPlotDistance(unit->GetLocation(), (*it)->GetLocation()) <= groupingDistance)
                    return true;
            }
            return false;
        };
        if (isFirstTeam && groupingDistance > 0) {
            while (start != connected) {
                const auto endIndex = std::distance(start, connected);
                ASL::StdLib::Sort::sort(connected, units.end(), coherenceSort);
                connected = start + endIndex;
                auto next = std::find_if_not(start, units.end(), inFlock);
                start = connected;
                connected = next;
            }
        }
        const uint numOutsideFlock = static_cast<uint>(std::distance(connected, units.end()));
        myData.GoodPosition &= !isFirstTeam || !groupingDistance || 2 * numOutsideFlock < units.size();
        if (team.HasUnitList(static_cast<uint>(myData.RequestId)))
            team.GetUnitList(static_cast<uint>(myData.RequestId)).clear();
        nonverifyingLeader = false;
        if (groupingDistance > 0 && nonVerifyingUnits.size()) {
            start = units.begin();
            auto nonVerifyingSort =
                [&start, &connected, &groupingDistance, &map, &owner](const unsigned int & unitId) {
                    const Unit::Instance * unit = owner.GetUnits().Find(unitId);
                    if (!unit) return true;
                    for (auto member = start; member != connected; ++member) {
                        if (*member && map->GetPlotDistance(unit->GetLocation(), (*member)->GetLocation()) <= groupingDistance)
                            return true;
                    }
                    return false;
                };
            auto removePt = std::remove_if(nonVerifyingUnits.begin(), nonVerifyingUnits.end(), nonVerifyingSort);
            for (auto it = removePt; it != nonVerifyingUnits.end(); ++it) {
                Unit::Instance * unit = owner.GetUnits().Find(*it);
                if (unit && map->GetPlotDistance(unit->GetLocation(), goal) <= goalDistance) {
                    myData.GoodPosition = true;
                    break;
                }
            }
            nonVerifyingUnits.erase(removePt, nonVerifyingUnits.end());
            if (myData.LeaderAiType != UnitAITypes::NO_UNIT_AI) {
                for (unsigned int & unitId : nonVerifyingUnits) {
                    Unit::Instance * unit = owner.GetUnits().Find(unitId);
                    if (unit && UnitProduction::HasUnitAiType(unit->GetType(), myData.LeaderAiType))
                        nonverifyingLeader = true;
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
    Operation::OPERATION_POINTS movePoint = myData.MovePosition.Get()
        ? static_cast<Operation::OPERATION_POINTS>(*myData.MovePosition.Get()) : Operation::OP_RALLY_POSITION;
    const Map::Instance * map = Context::Globals::GetMap();
    const Operation::Operation * op = currentTree.GetOperation();

    for (const auto & team : *op) {
        for (unsigned int unitId : team) {
            Unit::Instance * unit = player.GetUnits().Find(unitId);
            if (unit && unit->HasPendingOperations()) Unit::Operations::Manager::Edit().Clear(unit);
        }
    }
    if ((op->IsReady() && myData.GoodPosition && myData.LeaderAiType == UnitAITypes::NO_UNIT_AI) ||
        player.IsHuman()) return;

    const bool moveThroughDanger = op->GetCombatStrength() >= op->GetTargetStrength();
    int groupingDistance = myData.InterUnitDistance.Get() ? *myData.InterUnitDistance.Get() : 1;
    for (const auto & team : *op) {
        const PlotCoord & point = team.GetOpPosition(movePoint);
        if (!point.IsValid()) continue;
        Interfaces::ILogFile1 * log = Context::Globals::GetLogging()->GetLogFile(0x52137a3f);

        IdList nonMovingUnits;
        if (myData.RequestId)
            nonMovingUnits = team.GetUnitList(static_cast<uint>(myData.RequestId));
        using UnitVector = ::Types::Vector<Unit::Instance *, ::Types::LinearAlloc::Default<1, 0>>;
        UnitVector mobileUnits;
        for (unsigned int unitId : team) {
            Unit::Instance * unit = player.GetUnits().Find(unitId);
            if (!unit || unit->IsDelayedDeath() || unit->GetMovesRemaining() == FixedPoint(0)) continue;
            if (std::find(nonMovingUnits.begin(), nonMovingUnits.end(), unitId) != nonMovingUnits.end()) {
                unit->FinishMoves();
                unit->SetProcessedTurn(true);
                if (!log) continue;
                log->Message("%d, %d, %s, Operation Move Nonmoving unit, %s, %d:%d",
                             Context::Globals::GetGame()->GetCurrentGameTurn(), player.GetID(),
                             op->GetOpDef().OpName.c_str(),
                             Definitions::GetUnitDefinitions().At(static_cast<unsigned int>(unit->GetType()))->GetUnitType(),
                             unit->GetLocation().x, unit->GetLocation().y);
            } else {
                mobileUnits.push_back(unit);
            }
        }
        std::stable_sort(mobileUnits.begin(), mobileUnits.end(), [&](const Unit::Instance * a, const Unit::Instance * b) {
            return map->GetPlotDistance(a->GetLocation(), point) < map->GetPlotDistance(b->GetLocation(), point);
        });
        for (Unit::Instance * unit : mobileUnits) {
            const AI::Planning::Instance * unitPlanning = unit->GetAiPlanner();
            const int pointX = point.x;
            const int pointY = point.y;
            const int mapWidth = map->GetGridWidth();
            const int mapHeight = map->GetGridHeight();
            const bool wrapX = map->IsWrapX();
            const bool wrapY = map->IsWrapY();
            const int goalX = Map::CoordRange(pointX, mapWidth, wrapX);
            const int goalY = Map::CoordRange(pointY, mapHeight, wrapY);
            PlotCoord goalPos = goalX >= 0 && goalY < mapHeight && goalX < mapWidth && goalY >= 0
                ? PlotCoord(goalX, goalY) : PlotCoord();
            int flags = 0x1000;
            if (!myData.CanExplore.Get() || !*myData.CanExplore.Get() || player.IsBarbarian())
                flags |= 1;
            if (Context::Globals::GetParameters()->PLOT_WATER_DAMAGE_BASE() > 0) flags |= 0x80;
            if (unit != nullptr && !unit->IsDelayedDeath()) {
                const Map::ComponentIDFixedVector & plotUnits = map->GetUnits().GetUnits(
                    point, unit->GetLocationLayer());
                if (!moveThroughDanger && (!unit->GetCombat(false) ||
                    unit->GetFormation()->IncludesUnitOfClass(FormationClassTypes::FORMATION_CLASS_CIVILIAN)))
                    flags |= 8;
                else if (!unit->GetCombat(false) && unit->GetFormation()->GetUnitCount() == 1) flags |= 8;
                if (unit->GetDomain() == DomainTypes::DOMAIN_LAND &&
                    !unit->GetFormation()->IncludesUnitOfClass(FormationClassTypes::FORMATION_CLASS_NAVAL)) flags |= 0x8000;
                int range = unit->GetFormation()->GetUnitCount() > 1 ||
                    UnitProduction::HasUnitAiType(unit->GetType(), myData.LeaderAiType) ? 0 : unit->GetRange();
                range = std::min(range, groupingDistance);
                if (unit->GetLocation() != goalPos &&
                    (!Unit::Placement::IsValidLocation(unit, goalPos, 0x40, nullptr, INT_MAX, {}) ||
                     Unit::Placement::HasVisibleEnemyUnit(player.GetID(), plotUnits) ||
                     Unit::Placement::GetFriendlyUnitsOfTypeCount(unit->GetFormation(), plotUnits, false))) {
                    range = std::max(range, 1);
                } else if (groupingDistance > 0 && myData.LeaderAiType != static_cast<UnitAITypes>(-1) &&
                           unit->GetFormation()->GetUnitCount() == 1 &&
                           !UnitProduction::HasUnitAiType(unit->GetType(), myData.LeaderAiType)) {
                    range = std::max(range, 1);
                }

                const PlotCoord originalGoalPos = goalPos;
                if (!unitPlanning || !unitPlanning->CanReach(point, 2, false, static_cast<uint>(range), &goalPos) ||
                    (map->GetPlot(goalPos)->GetRegion() && map->GetPlot(point)->GetRegion() &&
                     map->GetPlot(goalPos)->GetRegion()->GetID() != map->GetPlot(point)->GetRegion()->GetID())) {
                    if (range > 0) {
                        goalPos = originalGoalPos;
                        int closestValidDistance = -1;
                        const IDType goalRegion = map->GetPlot(goalPos)->GetRegion() ?
                            map->GetPlot(goalPos)->GetRegion()->GetID() : static_cast<IDType>(-1);
                        bool hasGoalInRegion = false;
                        // Linux XP2 RVA 0x2702910
                        const auto validLocationFcn = [&closestValidDistance, &hasGoalInRegion, &map, &goalPos,
                                                   goalRegion, unit](const Map::Plot::Instance * candidate) {
                            const bool candidateInRegion =
                                candidate->GetRegion() && candidate->GetRegion()->GetID() == goalRegion;
                            if (closestValidDistance != -1 &&
                                !(candidateInRegion == hasGoalInRegion &&
                                  map->GetPlotDistance(unit->GetLocation(), candidate->GetLocation()) < closestValidDistance) &&
                                !(candidateInRegion && !hasGoalInRegion)) return;
                            if (unit->GetPlot() != candidate) {
                                const Map::ComponentIDFixedVector & candidateUnits =
                                    map->GetUnits().GetUnits(candidate->GetLocation(), unit->GetLocationLayer());
                                for (Player::ComponentID other : candidateUnits) {
                                    if (other.GetPlayer() == unit->GetOwner() &&
                                    !unit->GetFormation()->CanAddUnit(other.GetID())) return;
                                }
                            }
                            if (!Unit::Placement::IsValidLocation(unit, candidate->GetLocation(), 0, nullptr, INT_MAX, {})) return;
                            closestValidDistance = map->GetPlotDistance(unit->GetLocation(), candidate->GetLocation());
                            goalPos = candidate->GetLocation();
                            hasGoalInRegion = candidateInRegion;
                        };
                        map->IterateNeighbors(goalPos, static_cast<uint>(range), validLocationFcn);
                        if (!goalPos.IsValid()) {
                            goalPos = point;
                            flags |= 0x10;
                        }
                    }
                }

                const PlotCoord startPosition = unit->GetLocation();
                unit->SetProcessedTurn(true);
                if (unit->GetMovementModifiers().CanParadrop() && unit->GetFormation()->GetUnitCount() == 1 && unitPlanning &&
                    !unitPlanning->CanReach(point, 2, false, static_cast<uint>(range), nullptr)) {
                    Unit::Commands::Request paradropRequest;
                    Unit::Commands::ResultsType results;
                    Unit::Commands::Paradrop::MakeRequests(PlotCoord(), &paradropRequest);
                    if (Unit::Commands::Manager::Edit().CanStart(unit, paradropRequest, false, &results)) {
                        const uint targetArrayId = 0x7341ab55;
                        const int * const & targetPlots = results.GetVariant(targetArrayId).GetAs<int>();
                        int numTargetPlots = results.GetVariant(targetArrayId).GetElementCount();
                        int goalIndex = map->GetPlot(goalPos) ? map->GetPlot(goalPos)->GetIndex() : -1;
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
                            PlotCoord setLocation = map->GetPlot(bestPlot)->GetLocation();
                            Unit::Commands::Paradrop::MakeRequests(setLocation, &paradropRequest);
                            Unit::Commands::Manager::Edit().Execute(unit, paradropRequest);
                        }
                    }
                } else {
                    Unit::Operations::Manager::Edit().Add(
                        unit, Unit::Operations::MoveTo::MakeRequest(goalPos.x, goalPos.y, flags),
                        Unit::Operations::USE_REQUEST);
                }
                if (log) {
                    log->Message("%d, %d, %s, Operation Move, %s, %d:%d, %d:%d, %d:%d",
                                 Context::Globals::GetGame()->GetCurrentGameTurn(), player.GetID(),
                                 op->GetOpDef().OpName.c_str(),
                                 Definitions::GetUnitDefinitions().At(static_cast<unsigned int>(unit->GetType()))->GetUnitType(),
                                 startPosition.x, startPosition.y, goalPos.x, goalPos.y,
                                 unit->GetLocation().x, unit->GetLocation().y);
                }
            }
        }
    }
}

} // namespace GameCore::AI::BehaviorTree
