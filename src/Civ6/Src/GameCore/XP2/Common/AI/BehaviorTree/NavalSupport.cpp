#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/NavalSupport.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/TargetList.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeData.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.h"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Converter.h"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "au/GameCore/AI/BehaviorTree/NavalChooseTargetDecorator.cpp.h"

namespace GameCore::AI {
extern AiTargetType TARGET_CIVILIAN;
extern AiTargetType TARGET_HIGH_PRIORITY_UNIT;
}

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26e9230
unsigned int NavalChooseTargetDecorator::Next(unsigned int, const GameCore::AI::BehaviorTree::DecisionState & decision) {
    return decision.StartAt;
}

// Linux XP2 RVA 0x26e9560
unsigned int NavalChooseTargetDecorator::ParentUpdate(GameCore::AI::BehaviorTree::ACTION_STATE & current, GameCore::AI::BehaviorTree::ACTION_STATE child, unsigned int, GameCore::AI::BehaviorTree::NodeData &, GameCore::AI::BehaviorTree::DecisionState & decision) {
    if (child != ACTION_STATE::BT_READY) {
        current = child;
        return decision.Jump;
    }
    return 0;
}

// Linux XP2 RVA 0x26e9240
GameCore::AI::BehaviorTree::ACTION_STATE NavalChooseTargetDecorator::Update(
    GameCore::AI::BehaviorTree::DecisionState & decision,
    GameCore::AI::BehaviorTree::NodeData & data,
    const GameCore::Player::Instance & owner,
    GameCore::AI::BehaviorTree::BehaviorTree & currentTree) {
    GameCore::AI::BehaviorTree::NavalChooseTargetData & myData = data.NavalChooseTarget;
    GameCore::AI::Operation::Operation * op = currentTree.EditOperation();
    if (!op) return ACTION_STATE::BT_ERROR;

    bool failOnNoTarget = myData.FailIfNoTarget.Get() == nullptr || *myData.FailIfNoTarget.Get();

    if (myData.ActualDomain == GameCore::DomainTypes::DOMAIN_SEA) {
        if (myData.DomainString.Get()) {
            myData.ActualDomain = GameCore::Definition::Utility::NameToDomainType(
                GameCore::Utilities::MakeHash(myData.DomainString.Get()->c_str()));
        } else {
            myData.ActualDomain = GameCore::DomainTypes::DOMAIN_LAND;
        }
    }

    const GameCore::Map::Instance * const map = GameCore::Context::Globals::GetMap();
    // Linux XP2 RVA 0x26e9e00
    auto domainFilter = [map, myData](const GameCore::AI::AiTarget & target) {
        if (target.TargetType < GameCore::AI::TARGET_CIVILIAN ||
            target.TargetType > GameCore::AI::TARGET_HIGH_PRIORITY_UNIT) {
            return false;
        }
        if (!map->GetPlot(target.Location)) return false;
        return map->GetPlot(target.Location)->IsWater() ==
            (myData.ActualDomain == GameCore::DomainTypes::DOMAIN_SEA);
    };
    GameCore::AI::TargetList goodTargets = owner.GetTargets().GetTargetList().Filter(domainFilter);

    GameCore::PlotCoord bestLocation;
    int bestDistance = 0;
    myData.FoundValidTarget = false;
    for (const GameCore::AI::AiTarget & target : goodTargets) {
        const int distance = map->GetPlotDistance(op->GetTargetPoint(), target.Location);
        if (!bestLocation.IsValid() || distance < bestDistance) {
            bestDistance = distance;
            bestLocation = target.Location;
            myData.FoundValidTarget = true;
        }
    }

    if (bestLocation.IsValid()) {
        decision.StartAt = decision.FirstChild;
        op->SetTargetAndRallyPoints(bestLocation, bestLocation);
        return ACTION_STATE::BT_SUCCESS;
    }
    decision.StartAt = decision.Jump;
    return failOnNoTarget ? ACTION_STATE::BT_FAILURE : ACTION_STATE::BT_SUCCESS;
}

} // namespace GameCore::AI::BehaviorTree

#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"

#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Homeland.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IDList.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_MoveTo.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "au/GameCore/AI/BehaviorTree/NavalPatrolNode.cpp.h"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26e9580
ACTION_STATE NavalPatrolNode::Update(NodeData &, const Player::Instance & owner,
                                    BehaviorTree & currentTree) {
    GameCore::IdList myUnits;
    owner.GetAiControlManager().GetMyUnits(currentTree.GetControlId(), myUnits);
    return myUnits.size() == 0 ? ACTION_STATE::BT_FAILURE : ACTION_STATE::BT_RUNNING;
}

// Linux XP2 RVA 0x26e9600
const char * NavalPatrolNode::Log(const NodeData &, ACTION_STATE,
                                  const BehaviorTree &, ::String::Basic & output) {
    return output.c_str();
}

// Linux XP2 RVA 0x26e9610
void NavalPatrolNode::Execute(NodeData &, BehaviorTree & currentTree, Manager &,
                              Player::Instance & player) {
    GameCore::IdList myUnits;
    player.GetAiControlManager().GetMyUnits(currentTree.GetControlId(), myUnits);

    for (unsigned int & unitId : myUnits) {
        GameCore::Unit::Instance * unit = player.GetUnits().Find(unitId);
        ::Types::Vector<GameCore::PlotCoord, ::Types::LinearAlloc::Default<1, 0> > usedLocations;
        if (!unit || unit->IsDelayedDeath() || !unit->GetLocation().IsValid()) continue;
        if (!(unit->GetMovesRemaining() > FixedPoint(0))) continue;

        GameCore::PlotCoord moveLocation = GameCore::AI::Homeland::FindExplorationPoint(
            unit, 0, player, usedLocations, true, nullptr);
        unit->SetProcessedTurn(true);
        if (moveLocation.IsValid()) {
            GameCore::Unit::Operations::Manager::Edit().Add(
                unit, GameCore::Unit::Operations::MoveTo::MakeRequest(
                          moveLocation.x, moveLocation.y, 0),
                GameCore::Unit::Operations::USE_REQUEST);
        }
    }
}

} // namespace GameCore::AI::BehaviorTree

#include "Civ6/Src/GameCore/XP2/Common/AI/UnitPlanning_Manager.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Tactical.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/TargetList.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitPlanning_Manager.h"
#include "au/GameCore/AI/BehaviorTree/NavalPillageNode.cpp.h"

namespace GameCore::AI {
extern AiTargetType TARGET_ENEMY_COMBAT_DISTRICT;
extern AiTargetType TARGET_LOW_PRIORITY_UNIT;
extern AiTargetType TARGET_HIGH_PRIORITY_UNIT;
}

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26e9810
ACTION_STATE NavalPillageNode::Update(NodeData &, const GameCore::Player::Instance & owner, BehaviorTree & currentTree) {
    GameCore::IdList myUnits;
    owner.GetAiControlManager().GetMyUnits(currentTree.GetControlId(), myUnits);
    return myUnits.size() == 0 ? ACTION_STATE::BT_FAILURE : ACTION_STATE::BT_RUNNING;
}

// Linux XP2 RVA 0x26e98a0
void NavalPillageNode::Execute(NodeData &, BehaviorTree & currentTree, Manager &, GameCore::Player::Instance & player) {
    GameCore::IdList myUnits;
    player.GetAiControlManager().GetMyUnits(currentTree.GetControlId(), myUnits);

    ::Types::Vector<const GameCore::Unit::Instance *, ::Types::LinearAlloc::Default<1, 0>> unitList;
    for (unsigned int & unitId : myUnits) {
        GameCore::Unit::Instance * unit = player.GetUnits().Find(unitId);
        if (unit && !unit->IsDelayedDeath() && unit->CanMove()) {
            unitList.push_back(unit);
        }
    }

    GameCore::AI::CombatOrderVector combatOrders;
    for (const GameCore::Unit::Instance *& unit : unitList) {
        if (!unit) continue;
        if (unit->IsDelayedDeath()) continue;
        if (!unit->CanMove()) continue;
        if (!unit->GetAiPlanner()) continue;

        bool hasAttacked = false;
        for (const GameCore::AI::Planning::Instance::TargetInformation & target :
             unit->GetAiPlanner()->GetPotentialTargets()) {
            if (target.TargetType != GameCore::AI::TARGET_ENEMY_COMBAT_DISTRICT ||
                target.NumAttackPositions <= 0) {
                continue;
            }

            hasAttacked = true;
            GameCore::AI::TargetList targets;
            targets = player.GetTargets().GetTargetList().Filter(
                [target](const GameCore::AI::AiTarget & candidate) {
                    return candidate.TargetId == target.TargetId;
                });
            player.GetTacticalAI().PlanCombatMoves(unitList, targets, combatOrders, false, true);
            player.GetTacticalAI().ExecuteAttack(combatOrders);
            break;
        }

        if (!hasAttacked && unit->GetRange() > 0) {
            for (const GameCore::AI::Planning::Instance::TargetInformation & target :
                 unit->GetAiPlanner()->GetPotentialTargets()) {
                if (target.TargetType < GameCore::AI::TARGET_LOW_PRIORITY_UNIT ||
                    target.TargetType > GameCore::AI::TARGET_HIGH_PRIORITY_UNIT) {
                    continue;
                }

                GameCore::AI::TargetList targets;
                targets = player.GetTargets().GetTargetList().Filter(
                    [target](const GameCore::AI::AiTarget & candidate) {
                        return candidate.TargetId == target.TargetId;
                    });
                player.GetTacticalAI().PlanCombatMoves(unitList, targets, combatOrders, false, true);
                player.GetTacticalAI().ExecuteAttack(combatOrders);
                break;
            }
        }
    }
}

} // namespace GameCore::AI::BehaviorTree
