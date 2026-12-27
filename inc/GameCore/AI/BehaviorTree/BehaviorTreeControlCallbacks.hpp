#pragma once

#include "Libraries.hpp"

namespace GameCore::AI::BehaviorTree { class BehaviorTree; }

#include "GameCore/AI/Control/Callbacks.hpp"
#include "String/Basic.hpp"

namespace GameCore::AI::BehaviorTree {

class BehaviorTreeControlCallbacks : public GameCore::AI::Control::Callbacks {
    GameCore::AI::BehaviorTree::BehaviorTree * m_parent;
public:
    // XP2 declaration 0x26b3d20
    BehaviorTreeControlCallbacks(GameCore::AI::BehaviorTree::BehaviorTree * tree);
    // XP2 declaration 0x26b3d50
    virtual const ::String::Basic & GetName() const;
};

} // namespace GameCore::AI::BehaviorTree
