#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.parts/SharedData.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/ArchaeologistNodes.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeData.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitPlanning_Manager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IDList.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_ExtractArtifact.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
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
