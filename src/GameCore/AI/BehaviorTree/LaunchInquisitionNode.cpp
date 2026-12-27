#include "Types/Vector.inl"
#include "GameCore/AI/BehaviorTree/SharedData.inl"
#include "GameCore/AI/BehaviorTree/LaunchInquisitionNode.hpp"
#include "GameCore/AI/BehaviorTree/BehaviorTree.hpp"
#include "GameCore/AI/BehaviorTree/IdPriorityList.hpp"
#include "GameCore/AI/BehaviorTree/NodeData.hpp"
#include "GameCore/AI/Control/Manager.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/IdList.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Operations/LaunchInquisition.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/Request.hpp"
#include "au/GameCore/AI/BehaviorTree/LaunchInquisitionNode.cpp.h"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26d6930
ACTION_STATE LaunchInquisitionNode::Update(NodeData & data, const Player::Instance & owner, BehaviorTree & currentTree) {
    LaunchInquisitionData & myData = data.LaunchInquisition;
    IdList myUnits;
    if (myData.Units.Get()) {
        myUnits.reserve(myData.Units.Get()->size());
        for (const auto & unit : *myData.Units.Get()) myUnits.push_back(unit.Item);
    } else {
        owner.GetAiControlManager().GetMyUnits(currentTree.GetControlId(), myUnits);
    }

    for (const unsigned int & unitId : myUnits) {
        const Unit::Instance * unit = owner.GetUnits().Find(unitId);
        if (unit && !unit->IsDelayedDeath() && unit->GetDefinition()->IsLaunchInquisition())
            return unit->CanMove() ? ACTION_STATE::BT_SUCCESS : ACTION_STATE::BT_RUNNING;
    }
    return ACTION_STATE::BT_FAILURE;
}

// Linux XP2 RVA 0x26d6ab0
void LaunchInquisitionNode::Execute(NodeData & data, BehaviorTree & currentTree, Manager &, Player::Instance & player) {
    if (player.IsHuman()) return;

    LaunchInquisitionData & myData = data.LaunchInquisition;
    IdList myUnits;
    if (myData.Units.Get()) {
        myUnits.reserve(myData.Units.Get()->size());
        for (const auto & unit : *myData.Units.Get()) myUnits.push_back(unit.Item);
    } else {
        player.GetAiControlManager().GetMyUnits(currentTree.GetControlId(), myUnits);
    }

    for (const unsigned int & unitId : myUnits) {
        Unit::Instance * unit = player.GetUnits().Find(unitId);
        if (unit && !unit->IsDelayedDeath() && unit->CanMove()) {
            Unit::Operations::Request request;
            request.eOperation = Unit::Operations::LaunchInquisition::GetOperationType();
            Unit::Operations::Manager::Edit().Add(unit, request, Unit::Operations::USE_REQUEST);
            break;
        }
    }
}

} // namespace GameCore::AI::BehaviorTree
