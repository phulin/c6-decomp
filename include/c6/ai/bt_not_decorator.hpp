#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::ContractManagerDecorator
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
    static const char * Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output);
private:
    // XP2 declaration 0x26da990
    static bool UpdateContract(GameCore::AI::Control::Handle & contract, GameCore::AI::BehaviorTree::BehaviorTree & currentTree, bool pastLimit, bool blockChild, bool isCountdown, GameCore::AI::BehaviorTree::ACTION_STATE & currentState);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::DifficultyDecorator
namespace GameCore::AI::BehaviorTree {
class DifficultyDecorator {
public:
    // XP2 declaration 0x26da320
    static unsigned int Next(unsigned int current, const GameCore::AI::BehaviorTree::DecisionState & decision);
    // XP2 declaration 0x26da330
    static GameCore::AI::BehaviorTree::ACTION_STATE Update(GameCore::AI::BehaviorTree::DecisionState & decision, GameCore::AI::BehaviorTree::NodeData & data, const GameCore::Player::Instance & owner, GameCore::AI::BehaviorTree::BehaviorTree & currentTree);
    // XP2 declaration 0x26da4c0
    static unsigned int ParentUpdate(GameCore::AI::BehaviorTree::ACTION_STATE & currentState, GameCore::AI::BehaviorTree::ACTION_STATE childState, unsigned int childIndex, GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::DecisionState & decision);
    // XP2 declaration 0x26da4d0
    static const char * Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::HasPlayerAbilityDecorator
namespace GameCore::AI::BehaviorTree {
class HasPlayerAbilityDecorator {
public:
    // XP2 declaration 0x26da560
    static unsigned int Next(unsigned int current, const GameCore::AI::BehaviorTree::DecisionState & decision);
    // XP2 declaration 0x26da570
    static GameCore::AI::BehaviorTree::ACTION_STATE Update(GameCore::AI::BehaviorTree::DecisionState & decision, GameCore::AI::BehaviorTree::NodeData & data, const GameCore::Player::Instance & owner, GameCore::AI::BehaviorTree::BehaviorTree & currentTree);
    // XP2 declaration 0x26da630
    static unsigned int ParentUpdate(GameCore::AI::BehaviorTree::ACTION_STATE & currentState, GameCore::AI::BehaviorTree::ACTION_STATE childState, unsigned int childIndex, GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::DecisionState & decision);
    // XP2 declaration 0x26da640
    static const char * Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::IntervalDecorator
namespace GameCore::AI::BehaviorTree {
class IntervalDecorator {
public:
    // XP2 declaration 0x26da700
    static unsigned int Next(unsigned int current, const GameCore::AI::BehaviorTree::DecisionState & decision);
    // XP2 declaration 0x26da710
    static GameCore::AI::BehaviorTree::ACTION_STATE Update(GameCore::AI::BehaviorTree::DecisionState & decision, GameCore::AI::BehaviorTree::NodeData & data, const GameCore::Player::Instance & owner, GameCore::AI::BehaviorTree::BehaviorTree & currentTree);
    // XP2 declaration 0x26da780
    static unsigned int ParentUpdate(GameCore::AI::BehaviorTree::ACTION_STATE & currentState, GameCore::AI::BehaviorTree::ACTION_STATE childState, unsigned int childIndex, GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::DecisionState & decision);
    // XP2 declaration 0x26da7c0
    static const char * Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::NotNode
namespace GameCore::AI::BehaviorTree {
class NotNode {
public:
    // XP2 declaration 0x26da2f0
    static GameCore::AI::BehaviorTree::ACTION_STATE Update(GameCore::AI::BehaviorTree::DecisionState & decision, GameCore::AI::BehaviorTree::NodeData & data, const GameCore::Player::Instance & owner, GameCore::AI::BehaviorTree::BehaviorTree & currentTree);
    // XP2 declaration 0x26da300
    static unsigned int ParentUpdate(GameCore::AI::BehaviorTree::ACTION_STATE & currentState, GameCore::AI::BehaviorTree::ACTION_STATE childState, unsigned int childIndex, GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::DecisionState & decision);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::TurnLimitDecorator
namespace GameCore::AI::BehaviorTree {
class TurnLimitDecorator {
public:
    // XP2 declaration 0x26da800
    static GameCore::AI::BehaviorTree::ACTION_STATE Update(GameCore::AI::BehaviorTree::DecisionState & decision, GameCore::AI::BehaviorTree::NodeData & data, const GameCore::Player::Instance & owner, GameCore::AI::BehaviorTree::BehaviorTree & currentTree);
    // XP2 declaration 0x26da840
    static unsigned int ParentUpdate(GameCore::AI::BehaviorTree::ACTION_STATE & currentState, GameCore::AI::BehaviorTree::ACTION_STATE childState, unsigned int childIndex, GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::DecisionState & decision);
    // XP2 declaration 0x26da920
    static const char * Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output);
};
}
#endif // XP2 scaffold
