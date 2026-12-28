#pragma once
#include "GameCore/AI/BehaviorTree/NotifyOwnerNode.hpp"
#include "GameCore/AI/BehaviorTree/BehaviorTree.hpp"
#include "GameCore/AI/BehaviorTree/NodeData.hpp"
#include "GameCore/Player/Instance.hpp"
namespace GameCore::AI::BehaviorTree {
inline ACTION_STATE NotifyOwnerNode::Update(NodeData &, const GameCore::Player::Instance &, BehaviorTree &) {
    return ACTION_STATE::BT_SUCCESS;
}
}
