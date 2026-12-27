#pragma once

#include "Libraries.hpp"

#include "GameCore/AI/BehaviorTree/BEHAVIOR_TREE_PRIORITY.hpp"

namespace GameCore::AI::BehaviorTree {

template<class T>
struct BehaviorTreePriority {
    T Item;
    int NumTurns;
    GameCore::AI::BehaviorTree::BEHAVIOR_TREE_PRIORITY Priority;
    // XP2 declaration 0x26ca320
    // XP2 declaration 0x26caa60
    // XP2 declaration 0x26cb1a0
    // XP2 declaration 0x26cbc20
    // XP2 declaration 0x26cc360
    // XP2 declaration 0x26ccc60
    // XP2 declaration 0x26cd3a0
    BehaviorTreePriority();
    // XP2 declaration 0x26d14c0
    // XP2 declaration 0x26d1520
    // XP2 declaration 0x26d1750
    // XP2 declaration 0x26d44f0
    // XP2 declaration 0x26d4fd0
    // XP2 declaration 0x26d7250
    // XP2 declaration 0x26d7580
    BehaviorTreePriority(T item, int turns, GameCore::AI::BehaviorTree::BEHAVIOR_TREE_PRIORITY priority);
    // XP2 declaration 0x26d2220
    // XP2 declaration 0x26d2d90
    bool operator<(const BehaviorTreePriority & other) const;
};

} // namespace GameCore::AI::BehaviorTree
