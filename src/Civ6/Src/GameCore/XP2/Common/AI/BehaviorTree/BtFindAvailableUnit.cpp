#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.parts/SharedData.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BtFindAvailableUnit.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeData.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IDList.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "au/GameCore/AI/BehaviorTree/HasGreatPersonNode.cpp.h"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26d6c70
ACTION_STATE HasGreatPersonNode::Update(NodeData & data, ACTION_STATE, bool, const Player::Instance & owner,
                                        BehaviorTree & currentTree) {
    HasGreatPersonData & myData = data.HasGreatPerson;
    if (myData.GreatPersonClass == GreatPersonClassTypes(0)) {
        myData.GreatPersonClass = myData.GreatPerson.Get() && !myData.GreatPerson.Get()->IsEmpty()
            ? GreatPersonClassTypes(Definitions::GetGreatPersonClassDefinitions().Find(
                  Utilities::MakeHash(myData.GreatPerson.Get()->c_str()))->GetCollectionIndex())
            : GreatPersonClassTypes(-1);
    }

    IdList myUnits;
    owner.GetAiControlManager().GetMyUnits(currentTree.GetControlId(), myUnits);
    for (unsigned int unitId : myUnits) {
        const Unit::Instance * const & unit = owner.GetUnits().Find(unitId);
        if (unit && !unit->IsDelayedDeath()) {
            if (unit->GetGreatPerson().GetClass() == myData.GreatPersonClass ||
                (myData.GreatPersonClass == GreatPersonClassTypes(-1) &&
                 unit->GetGreatPerson().GetClass() != GreatPersonClassTypes(-1)))
                return ACTION_STATE::BT_SUCCESS;
        }
    }
    return ACTION_STATE::BT_FAILURE;
}

} // namespace GameCore::AI::BehaviorTree

#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "au/GameCore/AI/BehaviorTree/HasInquisitionNode.cpp.h"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26d68e0
ACTION_STATE HasInquisitionNode::Update(NodeData &, ACTION_STATE, bool, const Player::Instance & owner, BehaviorTree &) {
    return owner.GetReligion().HasLaunchedInquisition() ? ACTION_STATE::BT_SUCCESS : ACTION_STATE::BT_FAILURE;
}

} // namespace GameCore::AI::BehaviorTree

#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Requirement_Results.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/Instance.inl"
#include "au/GameCore/AI/BehaviorTree/HasValidTargetNode.cpp.h"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26d61f0
ACTION_STATE HasValidTargetNode::Update(NodeData &, ACTION_STATE, bool, const Player::Instance & owner, BehaviorTree & currentTree) {
    IdList myUnits;
    owner.GetAiControlManager().GetMyUnits(currentTree.GetControlId(), myUnits);
    for (unsigned int unitId : myUnits) {
        Unit::Instance * unit = owner.GetUnits().Find(unitId);
        if (unit && unit->GetAiGoal().IsValid() && unit->GetGreatPerson().IsGreatPerson()) {
            Requirements::Results results;
            if (!unit->GetGreatPerson().CanActivate(unit->GetAiGoal(), results)) unit->SetAiController(UINT32_MAX);
        }
    }
    return ACTION_STATE::BT_SUCCESS;
}

} // namespace GameCore::AI::BehaviorTree

#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.parts/SharedData.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/NodeDataStructs.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "au/GameCore/AI/BehaviorTree/IsAtWarNode.cpp.h"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26d6350
ACTION_STATE IsAtWarNode::Update(NodeData & data, ACTION_STATE, bool,
                                 const GameCore::Player::Instance & owner,
                                 BehaviorTree & currentTree) {
    IsAtWarData & myData = data.IsAtWar;

    int minNumberNeeded = myData.MinimumNeeded.Get() != nullptr ? *myData.MinimumNeeded.Get() : 1;
    bool includeBarbarians = myData.IncludeBarbarians.Get() != nullptr && *myData.IncludeBarbarians.Get();
    bool withOpTarget = myData.WithOperationTarget.Get() != nullptr && *myData.WithOperationTarget.Get();

    // XP2 checks the SkipMinors binding, then reads WithOperationTarget.
    bool skipMinors = myData.SkipMinors.Get() != nullptr && *myData.WithOperationTarget.Get();

    const GameCore::AI::Operation::Operation * const operation = currentTree.GetOperation();
    if (withOpTarget && operation == nullptr) return ACTION_STATE::BT_ERROR;

    GameCore::PlayerTypes neededPlayer = withOpTarget
        ? operation->GetEnemyPlayer() : GameCore::PlayerTypes::NO_PLAYER;

    myData.CurrentWars = 0;
    if (skipMinors && operation &&
        !GameCore::Player::Manager::GetInstance().IsMajor(operation->GetEnemyPlayer()))
        return ACTION_STATE::BT_SUCCESS;

    for (GameCore::PlayerTypes i : GameCore::Player::Manager::GetInstance().GetAliveIDs()) {
        if (i != owner.GetID() &&
            (!GameCore::Player::Manager::GetInstance().IsBarbarian(i) || includeBarbarians) &&
            owner.IsAtWarWith(i)) {
            if (i == neededPlayer) withOpTarget = false;
            if (!withOpTarget && ++myData.CurrentWars >= minNumberNeeded)
                return ACTION_STATE::BT_SUCCESS;
        }
    }

    return ACTION_STATE::BT_FAILURE;
}

} // namespace GameCore::AI::BehaviorTree

#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.parts/SharedData.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.h"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "au/GameCore/AI/BehaviorTree/IsNearFalloutNode.cpp.h"

#include <functional>

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26d6580
ACTION_STATE IsNearFalloutNode::Update(NodeData & data, ACTION_STATE, bool, const Player::Instance & owner,
                                       BehaviorTree & currentTree) {
    const IsNearFalloutData & myData = data.IsNearFallout;
    const int range = myData.Range.Get() ? *myData.Range.Get() : 1;
    const Game::Fallout::Manager & fallout = Game::Fallout::Manager::Get();
    Operation::Operation * op = currentTree.EditOperation();
    if (!op) return ACTION_STATE::BT_FAILURE;

    bool isNearFallout = false;
    const Map::Instance & map = Map::GetInstance();
    for (Operation::OperationTeam & team : *op) {
        for (const unsigned int & unitId : team) {
            const Unit::Instance * unit = owner.GetUnits().Find(unitId);
            if (unit && !unit->IsDelayedDeath()) {
                map.IterateNeighbors(unit->GetPlot(), range,
                    // Linux XP2 RVA 0x26d7130
                    [&isNearFallout, &team, &fallout, unitId](const Map::Plot::Instance * plot) {
                        if (fallout.HasFallout(plot->GetIndex())) {
                            isNearFallout = true;
                            team.AddEndangeredUnit(unitId);
                        }
                    });
            }
        }
    }
    return isNearFallout ? ACTION_STATE::BT_SUCCESS : ACTION_STATE::BT_FAILURE;
}

} // namespace GameCore::AI::BehaviorTree
