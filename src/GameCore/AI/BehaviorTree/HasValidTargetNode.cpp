#include "Types/Vector.inl"
#include "GameCore/AI/BehaviorTree/HasValidTargetNode.hpp"
#include "GameCore/AI/BehaviorTree/BehaviorTree.hpp"
#include "GameCore/AI/Control/Manager.hpp"
#include "GameCore/IdList.hpp"
#include "GameCore/Player/Instance.inl"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Requirements/Results.hpp"
#include "GameCore/Unit/GreatPerson.hpp"
#include "GameCore/Unit/Instance.inl"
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
