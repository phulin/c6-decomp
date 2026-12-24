#include "GameCore/PlotCoord.inl"
#include "GameCore/Unit/FormationAccess.inl"
#include "GameCore/AI/BehaviorTree/SharedData.inl"
#include "GameCore/AI/BehaviorTree/MoveUnitNode.hpp"
#include "GameCore/AI/BehaviorTree/BehaviorTree.hpp"
#include "GameCore/AI/BehaviorTree/NodeData.hpp"
#include "GameCore/AI/BehaviorTree/MoveUnitData.hpp"
#include "GameCore/AI/Control/Manager.hpp"
#include "GameCore/AI/InfluenceMap.hpp"
#include "GameCore/AI/Planning/Instance.hpp"
#include "GameCore/Formation/Movement.hpp"
#include "GameCore/Player/Instance.inl"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Unit/Instance.inl"
#include "GameCore/Unit/Operations/InsertMode.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/MoveTo.hpp"
#include "GameCore/Unit/Operations/Request.hpp"
#include "GameCore/Unit/Operations/SwapUnits.hpp"
#include "GameCore/IdList.hpp"

// BtMoveUnit.cpp needs equality visible when the movement checks instantiate operator!=.
template bool GameCore::TPlotCoord2<int>::operator==(const GameCore::TPlotCoord2<int>&) const;

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26d8180
ACTION_STATE MoveUnitNode::Update(NodeData & data, const GameCore::Player::Instance & owner, BehaviorTree & currentTree) {
    MoveUnitData & myData = data.MoveUnit;
    const int requiredRange = myData.Range.Get() ? *myData.Range.Get() : 0;
    GameCore::IdList myUnits;

    if (!myData.Location.Get() && myData.UnitList.Get()) {
        myData.ChosenUnit = UINT32_MAX;
        if (!myData.Release.Get() || *myData.Release.Get()) {
            if (myData.UnitList.Get()) {
                for (auto it = myData.UnitList.Get()->begin(); it != myData.UnitList.Get()->end(); ++it) {
                    GameCore::Unit::Instance * unit = owner.GetUnits().Find(it->Item);
                    if (unit) unit->SetAiController(UINT32_MAX);
                }
            }
        }
        return ACTION_STATE::BT_SUCCESS;
    }
    if (!myData.UnitList.Get()) {
        owner.GetAiControlManager().GetMyUnits(currentTree.GetControlId(), myUnits);
    } else {
        for (auto it = myData.UnitList.Get()->begin(); it != myData.UnitList.Get()->end(); ++it) {
            myUnits.push_back(it->Item);
        }
    }
    if (myUnits.size() == 0) {
        myData.ChosenUnit = UINT32_MAX;
        return ACTION_STATE::BT_SUCCESS;
    }

    const GameCore::PlotCoord goal = myData.Location.Get() ? *myData.Location.Get() : GameCore::PlotCoord();
    bool allowDanger = myData.AllowDanger.Get() ? *myData.AllowDanger.Get() : true;
    bool allowMoveToGoal = !goal.IsValid() || allowDanger || owner.GetInfluenceMap().GetInfluence(goal) == 0;

    if (myData.ChosenUnit != UINT32_MAX && myData.ChosenUnit != 0) {
        GameCore::Unit::Instance * unit = owner.GetUnits().Find(myData.ChosenUnit);
        if (!unit || unit->IsDelayedDeath()) {
            myData.ChosenUnit = UINT32_MAX;
        } else {
            const GameCore::AI::Planning::Instance * moveInfo = unit->GetAiPlanner();
            if (!moveInfo) return ACTION_STATE::BT_FAILURE;
            if (moveInfo->CanReach(goal, 1, false, requiredRange, nullptr)) {
                if (!allowMoveToGoal) myData.ChosenUnit = UINT32_MAX;
                return ACTION_STATE::BT_SUCCESS;
            }
            return ACTION_STATE::BT_RUNNING;
        }
    }

    myData.ChosenUnit = UINT32_MAX;
    GameCore::Unit::Instance * bestUnit = nullptr;
    int bestTurnsToGoal = 0;
    bool canReachAndAct = false;
    bool checkRelease = false;
    if (goal.IsValid()) {
        for (GameCore::IdList::const_iterator it = myUnits.begin(); it != myUnits.end(); ++it) {
            GameCore::Unit::Instance * testUnit = owner.GetUnits().Find(*it);
            if (testUnit && !testUnit->IsDelayedDeath()) {
                const auto * const unitPlanning = testUnit->GetAiPlanner();
                if (unitPlanning && unitPlanning->CanReach(goal, 1, false, 0, nullptr)) {
                    bestTurnsToGoal = 1;
                    checkRelease = true;
                    if (!canReachAndAct && unitPlanning->CanReach(goal, 1, true, 0, nullptr)) {
                        bestUnit = testUnit;
                        canReachAndAct = true;
                    } else if (bestUnit == nullptr || bestTurnsToGoal > 1) {
                        bestUnit = testUnit;
                    }
                } else if (allowMoveToGoal && (bestUnit == nullptr || bestTurnsToGoal > 1)) {
                    const int turnsToGoal = GameCore::Formation::Movement::TestMoveTo(testUnit->GetFormation(), goal, 0x1000);
                    if (turnsToGoal > 0 && (bestUnit == nullptr || turnsToGoal < bestTurnsToGoal)) {
                        bestUnit = testUnit;
                        bestTurnsToGoal = turnsToGoal;
                    }
                }
            }
        }
    } else {
        for (unsigned int unitId : myUnits) {
            GameCore::Unit::Instance * testUnit = owner.GetUnits().Find(unitId);
            if (testUnit && testUnit->GetAiGoal().IsValid() &&
                (!testUnit->GetAiPlanner() || !testUnit->GetAiPlanner()->CanReach(testUnit->GetAiGoal(), 1, false, 0, nullptr) ||
                 allowDanger || owner.GetInfluenceMap().GetInfluence(testUnit->GetAiGoal()) == 0)) {
                if (!testUnit->GetAiPlanner() || !testUnit->GetAiPlanner()->CanReach(testUnit->GetAiGoal(), 1, true, 0, nullptr)) {
                    return ACTION_STATE::BT_RUNNING;
                }
            }
        }
        return ACTION_STATE::BT_SUCCESS;
    }

    if (!bestUnit) return ACTION_STATE::BT_FAILURE;
    myData.ChosenUnit = bestUnit->GetID();
    if (checkRelease && canReachAndAct) {
        if (!myData.Release.Get() || *myData.Release.Get()) bestUnit->SetAiController(UINT32_MAX);
    }
    return canReachAndAct ? ACTION_STATE::BT_SUCCESS : ACTION_STATE::BT_RUNNING;
}

// Linux XP2 RVA 0x26d8880
void MoveUnitNode::Execute(NodeData & data, BehaviorTree & currentTree, Manager &, GameCore::Player::Instance & player) {
    MoveUnitData & myData = data.MoveUnit;
    const bool allowDanger = myData.AllowDanger.Get() ? *myData.AllowDanger.Get() : true;
    const int requiredRange = myData.Range.Get() ? *myData.Range.Get() : 0;
    int flags = 0x1000;
    if (!allowDanger) flags |= 0xa;

    if (player.IsHuman()) return;
    if (myData.ChosenUnit != UINT32_MAX) {
        GameCore::Unit::Instance * unit = player.GetUnits().Find(myData.ChosenUnit);
        if (unit && !unit->IsDelayedDeath() && myData.Location.Get()) {
            GameCore::PlotCoord goal = *myData.Location.Get();
            if (unit->GetAiPlanner()) unit->GetAiPlanner()->CanReach(goal, 1, false, requiredRange, &goal);
            unit->SetProcessedTurn(true);
            if ((allowDanger || player.GetInfluenceMap().GetInfluence(goal) == 0) && unit->GetLocation() != goal) {
                GameCore::Unit::Operations::Manager::Edit().Add(unit,
                    GameCore::Unit::Operations::SwapUnits::MakeRequest(goal.x, goal.y, flags),
                    GameCore::Unit::Operations::USE_REQUEST);
                GameCore::Unit::Operations::Manager::Edit().Add(unit,
                    GameCore::Unit::Operations::MoveTo::MakeRequest(goal.x, goal.y, flags),
                    GameCore::Unit::Operations::USE_REQUEST);
            }
        }
    } else {
        GameCore::IdList myUnits;
        player.GetAiControlManager().GetMyUnits(currentTree.GetControlId(), myUnits);
        for (unsigned int unitId : myUnits) {
            GameCore::Unit::Instance * unit = player.GetUnits().Find(unitId);
            if (unit && unit->GetAiGoal().IsValid() && unit->GetLocation() != unit->GetAiGoal()) {
                unit->SetProcessedTurn(true);
                GameCore::PlotCoord goal = unit->GetAiGoal();
                if (unit->GetLocation() != goal) {
                    if (allowDanger || player.GetInfluenceMap().GetInfluence(goal) == 0 ||
                        (unit->GetAiPlanner() && unit->GetAiPlanner()->CanReach(goal, 1, true, 0, nullptr))) {
                        GameCore::Unit::Operations::Manager::Edit().Add(unit,
                            GameCore::Unit::Operations::SwapUnits::MakeRequest(goal.x, goal.y, flags),
                            GameCore::Unit::Operations::USE_REQUEST);
                        GameCore::Unit::Operations::Manager::Edit().Add(unit,
                            GameCore::Unit::Operations::MoveTo::MakeRequest(goal.x, goal.y, flags),
                            GameCore::Unit::Operations::USE_REQUEST);
                    }
                }
            }
        }
    }
}

} // namespace GameCore::AI::BehaviorTree
