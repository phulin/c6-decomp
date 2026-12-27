#include "GameCore/AI/BehaviorTree/HasInquisitionNode.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Religion.hpp"
#include "au/GameCore/AI/BehaviorTree/HasInquisitionNode.cpp.h"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26d68e0
ACTION_STATE HasInquisitionNode::Update(NodeData &, ACTION_STATE, bool, const Player::Instance & owner, BehaviorTree &) {
    return owner.GetReligion().HasLaunchedInquisition() ? ACTION_STATE::BT_SUCCESS : ACTION_STATE::BT_FAILURE;
}

} // namespace GameCore::AI::BehaviorTree
