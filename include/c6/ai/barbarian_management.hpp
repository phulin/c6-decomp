#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::BarbarianRaidingScoreNode
namespace GameCore::AI::BehaviorTree {
class BarbarianRaidingScoreNode {
public:
    // XP2 declaration 0x26b2e20
    static GameCore::AI::BehaviorTree::ACTION_STATE Update(GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE currentState, bool runFromDeferred, const GameCore::Player::Instance & owner, GameCore::AI::BehaviorTree::BehaviorTree & currentTree);
    // XP2 declaration 0x26b2f70
    static const char * Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::BarbarianRecruitNode
namespace GameCore::AI::BehaviorTree {
class BarbarianRecruitNode {
public:
    // XP2 declaration 0x26b2ac0
    static GameCore::AI::BehaviorTree::ACTION_STATE Update(GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE currentState, bool runFromDeferred, const GameCore::Player::Instance & owner, GameCore::AI::BehaviorTree::BehaviorTree & currentTree);
    // XP2 declaration 0x26b2dc0
    static const char * Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::BarbarianRecruiter
namespace GameCore::AI::BehaviorTree {
class BarbarianRecruiter : public GameCore::AI::Control::UnitEvaluator {
public:
    // XP2 declaration 0x26b34e0
    ~BarbarianRecruiter();
    // XP2 declaration 0x26b3460
    BarbarianRecruiter(int tribe, uint melee, uint ranged, uint siege, uint support, GameCore::Definition::BarbarianAttackForceReference def);
    // XP2 declaration 0x26b2420
    virtual bool ChooseUnitsFrom(Types::Vector<GameCore::Unit::Instance *, Types::LinearAlloc::Default<1, 0> > & availableUnits);  // virtual slot 0
    // No separate body
    int Melee() const;
    // No separate body
    int Ranged() const;
    // No separate body
    int Siege() const;
    // No separate body
    int Support() const;
private:
    using TagList = Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> >;
public:
    // XP2 declaration 0x26b34d0
    const GameCore::AI::BehaviorTree::BarbarianRecruiter::TagList & GetNeededUnitTags();
private:
    int m_tribe;  // offset 0x8
    uint m_melee;  // offset 0xc
    uint m_ranged;  // offset 0x10
    uint m_siege;  // offset 0x14
    uint m_support;  // offset 0x18
    GameCore::Definition::BarbarianAttackForceReference m_attackDef;  // offset 0x20
    GameCore::AI::BehaviorTree::BarbarianRecruiter::TagList m_neededTags;  // offset 0x28
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::BarbarianSpawnRateNode
namespace GameCore::AI::BehaviorTree {
class BarbarianSpawnRateNode {
public:
    // XP2 declaration 0x26b3020
    static GameCore::AI::BehaviorTree::ACTION_STATE Update(GameCore::AI::BehaviorTree::NodeData & data, const GameCore::Player::Instance & owner, GameCore::AI::BehaviorTree::BehaviorTree & currentTree);
    // XP2 declaration 0x26b3040
    static const char * Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output);
    // XP2 declaration 0x26b30c0
    static void Execute(GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::BehaviorTree & currentTree, GameCore::AI::BehaviorTree::Manager & manager, GameCore::Player::Instance & player);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::NotifyOwnerNode
namespace GameCore::AI::BehaviorTree {
class NotifyOwnerNode {
public:
    // XP2 declaration 0x26b23b0
    static GameCore::AI::BehaviorTree::ACTION_STATE Update(GameCore::AI::BehaviorTree::NodeData & data, const GameCore::Player::Instance & owner, GameCore::AI::BehaviorTree::BehaviorTree & currentTree);
    // XP2 declaration 0x26b23c0
    static const char * Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output);
    // XP2 declaration 0x26b23d0
    static void Execute(GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::BehaviorTree & currentTree, GameCore::AI::BehaviorTree::Manager & manager, GameCore::Player::Instance & player);
};
}
#endif // XP2 scaffold
