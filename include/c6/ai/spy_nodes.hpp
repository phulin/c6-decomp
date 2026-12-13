#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::SpyAtCityEvaluator
namespace GameCore::AI::BehaviorTree {
class SpyAtCityEvaluator : public GameCore::AI::Control::UnitEvaluator {
public:
    // XP2 declaration 0x2704900
    SpyAtCityEvaluator(const GameCore::PlotCoord & destination);
    // XP2 declaration 0x2704a50
    virtual bool ChooseUnitsFrom(Types::Vector<GameCore::Unit::Instance *, Types::LinearAlloc::Default<1, 0> > & availableUnits);  // virtual slot 0
private:
    GameCore::PlotCoord m_destination;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::SpyChooseMissionNode
namespace GameCore::AI::BehaviorTree {
class SpyChooseMissionNode {
public:
    // XP2 declaration 0x2704610
    static GameCore::AI::BehaviorTree::ACTION_STATE Update(GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE currentState, bool runFromDeferred, const GameCore::Player::Instance & owner, GameCore::AI::BehaviorTree::BehaviorTree & currentTree);
    // XP2 declaration 0x2704880
    static const char * Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::SpyDoOperationNode
namespace GameCore::AI::BehaviorTree {
class SpyDoOperationNode {
public:
    // XP2 declaration 0x2703e30
    static GameCore::AI::BehaviorTree::ACTION_STATE Update(GameCore::AI::BehaviorTree::NodeData & data, const GameCore::Player::Instance & owner, GameCore::AI::BehaviorTree::BehaviorTree & currentTree);
    // XP2 declaration 0x2704240
    static const char * Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output);
    // XP2 declaration 0x27042a0
    static void Execute(GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::BehaviorTree & currentTree, GameCore::AI::BehaviorTree::Manager & manager, GameCore::Player::Instance & player);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::SpyMoveToCityNode
namespace GameCore::AI::BehaviorTree {
class SpyMoveToCityNode {
public:
    // XP2 declaration 0x2703440
    static GameCore::AI::BehaviorTree::ACTION_STATE Update(GameCore::AI::BehaviorTree::NodeData & data, const GameCore::Player::Instance & owner, GameCore::AI::BehaviorTree::BehaviorTree & currentTree);
    // XP2 declaration 0x2703860
    static const char * Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output);
    // XP2 declaration 0x27038d0
    static void Execute(GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::BehaviorTree & currentTree, GameCore::AI::BehaviorTree::Manager & manager, GameCore::Player::Instance & player);
};
}
#endif // XP2 scaffold
