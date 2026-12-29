#pragma once

#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BarbarianManagement.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeData.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
namespace GameCore::AI::BehaviorTree {
inline ACTION_STATE NotifyOwnerNode::Update(NodeData &, const GameCore::Player::Instance &, BehaviorTree &) {
    return ACTION_STATE::BT_SUCCESS;
}
}
