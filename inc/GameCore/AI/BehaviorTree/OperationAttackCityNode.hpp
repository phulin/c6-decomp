#pragma once

#include "Libraries.hpp"

namespace GameCore::AI::BehaviorTree { class BehaviorTree; }
namespace GameCore::AI::BehaviorTree { class Manager; }
namespace GameCore::AI::BehaviorTree { union NodeData; }
namespace GameCore::Player { class Instance; }

#include "GameCore/AI/BehaviorTree/ACTION_STATE.hpp"
#include "String/Basic.hpp"

namespace GameCore::AI::BehaviorTree {

class OperationAttackCityNode {
public:
    // XP2 declaration 0x26f4ec0
    static GameCore::AI::BehaviorTree::ACTION_STATE Update(GameCore::AI::BehaviorTree::NodeData & data, const GameCore::Player::Instance & owner, GameCore::AI::BehaviorTree::BehaviorTree & currentTree);
    // XP2 declaration 0x26f4fe0
    static const char * Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, ::String::Basic & output);
    // XP2 declaration 0x26f4ff0
    static void Execute(GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::BehaviorTree & currentTree, GameCore::AI::BehaviorTree::Manager & manager, GameCore::Player::Instance & player);
};

} // namespace GameCore::AI::BehaviorTree
