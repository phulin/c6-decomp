#include "GameCore/AI/BehaviorTree/SharedData.inl"
#include "GameCore/AI/BehaviorTree/MoveUnitNode.hpp"
#include "GameCore/AI/BehaviorTree/BehaviorTree.hpp"
#include "GameCore/AI/BehaviorTree/NodeData.hpp"
#include "GameCore/AI/BehaviorTree/MoveUnitData.hpp"
#include "GameCore/AI/Control/Manager.hpp"
#include "GameCore/AI/InfluenceMap.hpp"
#include "GameCore/AI/Planning/Instance.hpp"
#include "GameCore/Formation/Movement.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Operations/InsertMode.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/MoveTo.hpp"
#include "GameCore/Unit/Operations/Request.hpp"
#include "GameCore/Unit/Operations/SwapUnits.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/IdList.hpp"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26d8180
ACTION_STATE MoveUnitNode::Update(NodeData & data, const GameCore::Player::Instance & owner, BehaviorTree & currentTree) {
    MoveUnitData & myData = data.MoveUnit;
    const int requiredRange = myData.Range.Get() ? *myData.Range.Get() : 0;
    GameCore::IdList myUnits;

    bool getMyUnits = false;
    if (myData.Location.Get()) {
        if (myData.UnitList.Get()) {
            auto it = myData.UnitList.Get()->begin();
            while (it != myData.UnitList.Get()->end()) {
                myUnits.push_back(it->Item);
                ++it;
            }
        } else {
            getMyUnits = true;
        }
    } else if (myData.UnitList.Get()) {
        myData.ChosenUnit = UINT32_MAX;
        bool checkRelease = true;
        if (myData.Release.Get()) checkRelease = *myData.Release.Get();
        if (checkRelease) {
            auto it = myData.UnitList.Get()->begin();
            while (it != myData.UnitList.Get()->end()) {
                GameCore::Unit::Instance * unit = owner.GetUnits().Find(it->Item);
                if (unit) unit->SetAiController(UINT32_MAX);
                ++it;
            }
        }
    } else {
        getMyUnits = true;
    }
    if (getMyUnits) {
        owner.GetAiControlManager().GetMyUnits(currentTree.GetControlId(), myUnits);
    }
    if (myUnits.size() == 0) {
        myData.ChosenUnit = UINT32_MAX;
        return ACTION_STATE::BT_SUCCESS;
    }

    const GameCore::PlotCoord goal = myData.Location.Get() ? *myData.Location.Get() : GameCore::PlotCoord();
    bool allowDanger = true;
    if (myData.AllowDanger.Get()) allowDanger = *myData.AllowDanger.Get();
    bool allowMoveToGoal = true;
    if (goal.IsValid() && !allowDanger) {
        allowMoveToGoal = owner.GetInfluenceMap().GetInfluence(goal) == 0;
    }

    if (myData.ChosenUnit != UINT32_MAX && myData.ChosenUnit != 0) {
        GameCore::Unit::Instance * unit = owner.GetUnits().Find(myData.ChosenUnit);
        if (unit && !unit->IsDelayedDeath()) {
            const GameCore::AI::Planning::Instance * moveInfo = unit->GetAiPlanner();
            if (!moveInfo) return ACTION_STATE::BT_FAILURE;
            if (!moveInfo->CanReach(goal, 1, false, requiredRange, nullptr)) return ACTION_STATE::BT_RUNNING;
            if (!allowMoveToGoal) myData.ChosenUnit = UINT32_MAX;
            return ACTION_STATE::BT_SUCCESS;
        }
    }

    myData.ChosenUnit = UINT32_MAX;
    if (!goal.IsValid()) {
        for (unsigned int unitId : myUnits) {
            GameCore::Unit::Instance * testUnit = owner.GetUnits().Find(unitId);
            if (!testUnit || !testUnit->GetAiGoal().IsValid()) continue;
            const GameCore::AI::Planning::Instance * unitPlanning = testUnit->GetAiPlanner();
            if (unitPlanning && unitPlanning->CanReach(testUnit->GetAiGoal(), 1, false, 0, nullptr) &&
                !allowDanger && owner.GetInfluenceMap().GetInfluence(testUnit->GetAiGoal())) continue;
            if (!unitPlanning || !unitPlanning->CanReach(testUnit->GetAiGoal(), 1, true, 0, nullptr)) return ACTION_STATE::BT_RUNNING;
        }
        return ACTION_STATE::BT_SUCCESS;
    }

    GameCore::Unit::Instance * bestUnit = nullptr;
    int bestTurnsToGoal = 0;
    bool canReachAndAct = false;
    for (unsigned int unitId : myUnits) {
        GameCore::Unit::Instance * testUnit = owner.GetUnits().Find(unitId);
        if (!testUnit || testUnit->IsDelayedDeath()) continue;
        if (testUnit->GetAiPlanner() &&
            testUnit->GetAiPlanner()->CanReach(goal, 1, false, 0, nullptr)) {
            if (!canReachAndAct && testUnit->GetAiPlanner() &&
                testUnit->GetAiPlanner()->CanReach(goal, 1, true, 0, nullptr)) {
                bestUnit = testUnit;
                canReachAndAct = true;
            } else if (!bestUnit) {
                bestUnit = testUnit;
            }
            bestTurnsToGoal = 1;
        } else if (allowMoveToGoal && (!bestUnit || bestTurnsToGoal > 1)) {
            const int turnsToGoal = GameCore::Formation::Movement::TestMoveTo(testUnit->GetFormation(), goal, 0x1000);
            if (turnsToGoal > 0 && (!bestUnit || turnsToGoal < bestTurnsToGoal)) {
                bestUnit = testUnit;
                bestTurnsToGoal = turnsToGoal;
            }
        }
    }

    if (!bestUnit) return ACTION_STATE::BT_FAILURE;
    myData.ChosenUnit = bestUnit->GetID();
    if (!canReachAndAct) return ACTION_STATE::BT_RUNNING;
    if (!allowDanger) bestUnit->SetAiController(UINT32_MAX);
    return ACTION_STATE::BT_SUCCESS;
}

// Linux XP2 RVA 0x26d8880
void MoveUnitNode::Execute(NodeData & data, BehaviorTree & currentTree, Manager &, GameCore::Player::Instance & player) {
    MoveUnitData & myData = data.MoveUnit;
    const bool allowDanger = !myData.AllowDanger.Get() || *myData.AllowDanger.Get();
    const int requiredRange = myData.Range.Get() ? *myData.Range.Get() : 0;
    const int flags = allowDanger ? 0x1000 : 0x100a;

    if (player.IsHuman()) return;
    if (myData.ChosenUnit != UINT32_MAX) {
        GameCore::Unit::Instance * unit = player.GetUnits().Find(myData.ChosenUnit);
        if (!unit || unit->IsDelayedDeath() || !myData.Location.Get()) return;
        GameCore::PlotCoord goal = *myData.Location.Get();
        if (unit->GetAiPlanner()) unit->GetAiPlanner()->CanReach(goal, 1, false, requiredRange, &goal);
        unit->SetProcessedTurn(true);
        if (!allowDanger && player.GetInfluenceMap().GetInfluence(goal)) return;
        if (unit->GetLocation() != goal) {
            GameCore::Unit::Operations::Manager::Edit().Add(unit,
                GameCore::Unit::Operations::SwapUnits::MakeRequest(goal.x, goal.y, flags),
                GameCore::Unit::Operations::USE_REQUEST);
            GameCore::Unit::Operations::Manager::Edit().Add(unit,
                GameCore::Unit::Operations::MoveTo::MakeRequest(goal.x, goal.y, flags),
                GameCore::Unit::Operations::USE_REQUEST);
        }
        return;
    }

    GameCore::IdList myUnits;
    player.GetAiControlManager().GetMyUnits(currentTree.GetControlId(), myUnits);
    for (unsigned int unitId : myUnits) {
        GameCore::Unit::Instance * unit = player.GetUnits().Find(unitId);
        if (!unit || !unit->GetAiGoal().IsValid()) continue;
        if (unit->GetLocation() != unit->GetAiGoal()) {
            unit->SetProcessedTurn(true);
            const GameCore::PlotCoord goal = unit->GetAiGoal();
            if (unit->GetLocation() != goal) {
                if (!allowDanger && player.GetInfluenceMap().GetInfluence(goal)) {
                    if (!unit->GetAiPlanner()) continue;
                    if (!unit->GetAiPlanner()->CanReach(goal, 1, true, 0, nullptr)) continue;
                }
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

} // namespace GameCore::AI::BehaviorTree
