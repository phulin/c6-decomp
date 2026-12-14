#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/AI/Control/Callbacks.hpp"

namespace xp2::GameCore::AI::BehaviorTree {

class BehaviorTreeControlCallbacks : public GameCore::AI::Control::Callbacks {
public:
    // XP2 declaration 0x26b3d20
    BehaviorTreeControlCallbacks(GameCore::AI::BehaviorTree::BehaviorTree * tree);
    // XP2 declaration 0x26b3d50
    virtual const String::Basic & GetName() const;
private:
    GameCore::AI::BehaviorTree::BehaviorTree * m_parent;  // 0x8
};

} // namespace xp2::GameCore::AI::BehaviorTree
