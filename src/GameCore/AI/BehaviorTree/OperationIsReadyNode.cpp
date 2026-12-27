#include "GameCore/AI/BehaviorTree/OperationIsReadyNode.hpp"
#include "GameCore/AI/BehaviorTree/BehaviorTree.hpp"
#include "GameCore/AI/BehaviorTree/Manager.hpp"
#include "GameCore/AI/BehaviorTree/NodeData.hpp"
#include "GameCore/AI/Operation/Operation.hpp"
#include "GameCore/Player/Instance.hpp"
#include "au/GameCore/AI/BehaviorTree/OperationIsReadyNode.cpp.h"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26fe440
GameCore::AI::BehaviorTree::ACTION_STATE OperationIsReadyNode::Update(GameCore::AI::BehaviorTree::NodeData &, GameCore::AI::BehaviorTree::ACTION_STATE, bool, const GameCore::Player::Instance &, GameCore::AI::BehaviorTree::BehaviorTree & currentTree) {
    auto* operation = currentTree.EditOperation();
    if (!operation) return ACTION_STATE::BT_ERROR;
    return operation->IsReady() ? ACTION_STATE::BT_SUCCESS : ACTION_STATE::BT_FAILURE;
}

// Linux XP2 RVA 0x26fe4b0
void OperationIsReadyNode::Execute(GameCore::AI::BehaviorTree::NodeData &, GameCore::AI::BehaviorTree::BehaviorTree & currentTree, GameCore::AI::BehaviorTree::Manager &, GameCore::Player::Instance &) {
    currentTree.GetOperation();
}

} // namespace GameCore::AI::BehaviorTree
