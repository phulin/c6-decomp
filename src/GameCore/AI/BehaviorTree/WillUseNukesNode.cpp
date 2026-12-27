#include "GameCore/AI/BehaviorTree/WillUseNukesNode.hpp"
#include "GameCore/AI/BehaviorTree/BehaviorTree.hpp"
#include "GameCore/AI/Diplomatic.hpp"
#include "GameCore/AI/Operation/Operation.hpp"
#include "GameCore/Player/Instance.hpp"
#include "au/GameCore/AI/BehaviorTree/WillUseNukesNode.cpp.h"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26f0ab0
ACTION_STATE WillUseNukesNode::Update(NodeData &, ACTION_STATE, bool, const Player::Instance & owner,
                                      BehaviorTree & currentTree) {
    const Operation::Operation * op = currentTree.GetOperation();
    if (!op) return ACTION_STATE::BT_FAILURE;
    const PlayerTypes enemy = op->GetEnemyPlayer();
    if (enemy != PlayerTypes::NO_PLAYER && owner.GetDiplomaticAI().WillUseNukesAgainst(enemy))
        return ACTION_STATE::BT_SUCCESS;
    return ACTION_STATE::BT_FAILURE;
}

} // namespace GameCore::AI::BehaviorTree
