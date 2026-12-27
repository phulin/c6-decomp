#pragma once

#include "Libraries.hpp"

namespace GameCore::AI::BehaviorTree { class BehaviorTree; }
namespace GameCore::AI::BehaviorTree { struct DecisionState; }
namespace GameCore::AI::BehaviorTree { union NodeData; }
namespace GameCore::AI::Control { class Handle; }
namespace GameCore::Player { class Instance; }

#include "GameCore/AI/BehaviorTree/ACTION_STATE.hpp"
#include "String/Basic.hpp"

namespace GameCore::AI::BehaviorTree {

class ContractManagerDecorator {
public:
    // XP2 declaration 0x26da980
    static unsigned int Next(unsigned int current, const GameCore::AI::BehaviorTree::DecisionState & decision);
    // XP2 declaration 0x26daae0
    static GameCore::AI::BehaviorTree::ACTION_STATE Update(GameCore::AI::BehaviorTree::DecisionState & decision, GameCore::AI::BehaviorTree::NodeData & data, const GameCore::Player::Instance & owner, GameCore::AI::BehaviorTree::BehaviorTree & currentTree);
    // XP2 declaration 0x26daf90
    static unsigned int ParentUpdate(GameCore::AI::BehaviorTree::ACTION_STATE & currentState, GameCore::AI::BehaviorTree::ACTION_STATE childState, unsigned int childIndex, GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::DecisionState & decision);
    // XP2 declaration 0x26daff0
    static const char * Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, ::String::Basic & output);
private:
    // XP2 declaration 0x26da990
    static bool UpdateContract(GameCore::AI::Control::Handle & contract, GameCore::AI::BehaviorTree::BehaviorTree & currentTree, bool pastLimit, bool blockChild, bool isCountdown, GameCore::AI::BehaviorTree::ACTION_STATE & currentState);
};

} // namespace GameCore::AI::BehaviorTree
