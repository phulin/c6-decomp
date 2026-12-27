#pragma once

#include "Libraries.hpp"

namespace GameCore::AI::BehaviorTree { class BehaviorTree; }
namespace GameCore::AI::BehaviorTree { union NodeData; }
namespace GameCore::Player { class Instance; }

#include "GameCore/AI/BehaviorTree/ACTION_STATE.hpp"
#include "String/Basic.hpp"

namespace GameCore::AI::BehaviorTree {

class CanAlphaStrikeCityNode {
public:
    // XP2 declaration 0x26f4bc0
    static GameCore::AI::BehaviorTree::ACTION_STATE Update(GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE currentState, bool runFromDeferred, const GameCore::Player::Instance & owner, GameCore::AI::BehaviorTree::BehaviorTree & currentTree);
    // XP2 declaration 0x26f4ea0
    static const char * Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, ::String::Basic & output);
};

} // namespace GameCore::AI::BehaviorTree
