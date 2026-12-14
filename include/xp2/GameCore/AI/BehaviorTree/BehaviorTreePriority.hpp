#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::AI::BehaviorTree {

template<> class BehaviorTreePriority<xp2::Type<"GameCore::BuildingTypes">> {
public:
    // XP2 declaration 0x26cb1a0
    BehaviorTreePriority();
    // XP2 declaration 0x26d7580
    BehaviorTreePriority(GameCore::BuildingTypes item, int turns, GameCore::AI::BehaviorTree::BEHAVIOR_TREE_PRIORITY priority);
private:
    GameCore::BuildingTypes Item;  // 0x0
    int NumTurns;  // 0x4
    GameCore::AI::BehaviorTree::BEHAVIOR_TREE_PRIORITY Priority;  // 0x8
};

template<> class BehaviorTreePriority<xp2::Type<"GameCore::CivicTypes">> {
public:
    // XP2 declaration 0x26cd3a0
    BehaviorTreePriority();
    // XP2 declaration 0x26d1520
    BehaviorTreePriority(GameCore::CivicTypes item, int turns, GameCore::AI::BehaviorTree::BEHAVIOR_TREE_PRIORITY priority);
    // XP2 declaration 0x26d2d90
    // DWARF: bool operator<(const GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes> & other) const;
    bool operator<(const BehaviorTreePriority<xp2::Type<"GameCore::CivicTypes">> & other) const;
private:
    GameCore::CivicTypes Item;  // 0x0
    int NumTurns;  // 0x4
    GameCore::AI::BehaviorTree::BEHAVIOR_TREE_PRIORITY Priority;  // 0x8
};

template<> class BehaviorTreePriority<xp2::Type<"GameCore::DistrictTypes">> {
public:
    // XP2 declaration 0x26ccc60
    BehaviorTreePriority();
    // XP2 declaration 0x26d4fd0
    BehaviorTreePriority(GameCore::DistrictTypes item, int turns, GameCore::AI::BehaviorTree::BEHAVIOR_TREE_PRIORITY priority);
private:
    GameCore::DistrictTypes Item;  // 0x0
    int NumTurns;  // 0x4
    GameCore::AI::BehaviorTree::BEHAVIOR_TREE_PRIORITY Priority;  // 0x8
};

template<> class BehaviorTreePriority<xp2::Type<"GameCore::ImprovementTypes">> {
public:
    // XP2 declaration 0x26cbc20
    BehaviorTreePriority();
    // XP2 declaration 0x26d44f0
    BehaviorTreePriority(GameCore::ImprovementTypes item, int turns, GameCore::AI::BehaviorTree::BEHAVIOR_TREE_PRIORITY priority);
private:
    GameCore::ImprovementTypes Item;  // 0x0
    int NumTurns;  // 0x4
    GameCore::AI::BehaviorTree::BEHAVIOR_TREE_PRIORITY Priority;  // 0x8
};

template<> class BehaviorTreePriority<xp2::Type<"GameCore::TechTypes">> {
public:
    // XP2 declaration 0x26caa60
    BehaviorTreePriority();
    // XP2 declaration 0x26d14c0
    BehaviorTreePriority(GameCore::TechTypes item, int turns, GameCore::AI::BehaviorTree::BEHAVIOR_TREE_PRIORITY priority);
    // XP2 declaration 0x26d2220
    // DWARF: bool operator<(const GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes> & other) const;
    bool operator<(const BehaviorTreePriority<xp2::Type<"GameCore::TechTypes">> & other) const;
private:
    GameCore::TechTypes Item;  // 0x0
    int NumTurns;  // 0x4
    GameCore::AI::BehaviorTree::BEHAVIOR_TREE_PRIORITY Priority;  // 0x8
};

template<> class BehaviorTreePriority<xp2::Type<"GameCore::UnitTypes">> {
public:
    // XP2 declaration 0x26ca320
    BehaviorTreePriority();
    // XP2 declaration 0x26d7250
    BehaviorTreePriority(GameCore::UnitTypes item, int turns, GameCore::AI::BehaviorTree::BEHAVIOR_TREE_PRIORITY priority);
private:
    GameCore::UnitTypes Item;  // 0x0
    int NumTurns;  // 0x4
    GameCore::AI::BehaviorTree::BEHAVIOR_TREE_PRIORITY Priority;  // 0x8
};

template<> class BehaviorTreePriority<xp2::Type<"unsigned int">> {
public:
    // XP2 declaration 0x26cc360
    BehaviorTreePriority();
    // XP2 declaration 0x26d1750
    BehaviorTreePriority(unsigned int item, int turns, GameCore::AI::BehaviorTree::BEHAVIOR_TREE_PRIORITY priority);
private:
    unsigned int Item;  // 0x0
    int NumTurns;  // 0x4
    GameCore::AI::BehaviorTree::BEHAVIOR_TREE_PRIORITY Priority;  // 0x8
};

} // namespace xp2::GameCore::AI::BehaviorTree
