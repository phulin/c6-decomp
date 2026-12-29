#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.parts/SharedData.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BtFindAvailableUnit.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeData.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IDList.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_LaunchInquisition.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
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

#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_ActivateGreatPerson.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Request.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_FoundReligion.h"
#include "au/GameCore/AI/BehaviorTree/UseGreatPersonNode.cpp.h"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26d6e50
ACTION_STATE UseGreatPersonNode::Update(NodeData & data, const Player::Instance &, BehaviorTree &) {
    data.UseGreatPerson.GreatPersonClass = GreatPersonClassTypes(-1);
    return ACTION_STATE::BT_SUCCESS;
}

// Linux XP2 RVA 0x26d6e60
void UseGreatPersonNode::Execute(NodeData & data, BehaviorTree & currentTree, Manager &, Player::Instance & player) {
    if (player.IsHuman()) return;

    IdList myUnits;
    player.GetAiControlManager().GetMyUnits(currentTree.GetControlId(), myUnits);
    for (unsigned int unitId : myUnits) {
        Unit::Instance * const & unit = player.GetUnits().Find(unitId);
        if (unit && !unit->IsDelayedDeath() && unit->IsGreatPerson()) {
            data.UseGreatPerson.GreatPersonClass = unit->GetGreatPerson().GetClass();

            Unit::Commands::Request request = Unit::Commands::ActivateGreatPerson::MakeRequest();
            Unit::Operations::Request religionRequest = Unit::Operations::FoundReligion::MakeRequest();
            if (Unit::Commands::Manager::Edit().CanStart(unit, request, false, nullptr)) {
                Unit::Commands::Manager::Edit().Start(unit, request);
            } else if (Unit::Operations::Manager::Get().CanStart(unit, religionRequest, nullptr, false, nullptr)) {
                Unit::Operations::Manager::Edit().Add(unit, religionRequest, Unit::Operations::USE_REQUEST);
            }
        }
    }
}

} // namespace GameCore::AI::BehaviorTree
