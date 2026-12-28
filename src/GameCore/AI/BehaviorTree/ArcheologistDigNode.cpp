#include "GameCore/Player/Instance.inl"
#include "Types/Vector.inl"
#include "GameCore/AI/BehaviorTree/SharedData.inl"
#include "GameCore/AI/BehaviorTree/ArcheologistDigNode.hpp"
#include "GameCore/AI/BehaviorTree/BehaviorTree.hpp"
#include "GameCore/AI/BehaviorTree/NodeData.hpp"
#include "GameCore/AI/Control/Manager.hpp"
#include "GameCore/AI/Planning/Instance.hpp"
#include "GameCore/IdList.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/PlotCoordOperations.inl"
#include "GameCore/Unit/Archaeology.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Operations/ExtractArtifact.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/Request.hpp"
#include "au/GameCore/AI/BehaviorTree/ArcheologistDigNode.cpp.h"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26b1a50
ACTION_STATE ArcheologistDigNode::Update(NodeData & data, const Player::Instance & owner, BehaviorTree & currentTree) {
    ArcheologistDigData & myData = data.ArchaeologistDig;
    IdList myUnits;
    owner.GetAiControlManager().GetMyUnits(currentTree.GetControlId(), myUnits);
    if (myUnits.size() == 0 || !myData.GoalPlot.Get() || !myData.GoalPlot.Get()->IsValid())
        return ACTION_STATE::BT_FAILURE;

    PlotCoord goal = *myData.GoalPlot.Get();
    myData.ChosenUnit = UINT32_MAX;
    bool isOnWay = false;
    for (auto it = myUnits.begin(); it != myUnits.end(); ++it) {
        const Unit::Instance * unit = owner.GetUnits().Find(*it);
        if (!unit || unit->GetArchaeology().GetHomeCityID() == UINT32_MAX) continue;
        if (unit->GetLocation() == goal ||
            (unit->GetAiPlanner() && unit->GetAiPlanner()->CanReach(goal, 1, true, 0, nullptr))) {
            myData.ChosenUnit = unit->GetID();
            break;
        }
        if (unit->GetAiPlanner() && unit->GetAiPlanner()->CanReach(goal, 1, false, 0, nullptr)) isOnWay = true;
    }
    if (myData.ChosenUnit != UINT32_MAX) return ACTION_STATE::BT_SUCCESS;
    if (isOnWay) return ACTION_STATE::BT_RUNNING;
    return ACTION_STATE::BT_FAILURE;
}

// Linux XP2 RVA 0x26b1cc0
void ArcheologistDigNode::Execute(NodeData & data, BehaviorTree &, Manager &, Player::Instance & player) {
    const ArcheologistDigData & myData = data.ArchaeologistDig;
    PlotCoord goal = *myData.GoalPlot.Get();
    if (myData.ChosenUnit == UINT32_MAX || !goal.IsValid()) return;
    Unit::Instance * unit = player.GetUnits().Find(myData.ChosenUnit);
    if (unit && !unit->IsDelayedDeath()) {
        Unit::Operations::Request request;
        request.eOperation = Unit::Operations::ExtractArtifact::GetOperationType();
        Unit::Operations::Manager::Edit().Add(unit, request, Unit::Operations::USE_REQUEST);
    }
}

} // namespace GameCore::AI::BehaviorTree
