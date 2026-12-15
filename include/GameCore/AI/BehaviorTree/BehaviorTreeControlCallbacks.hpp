#pragma once

#include "XP2/Types.hpp"
#include "GameCore/AI/Control/Callbacks.hpp"

namespace GameCore::AI::BehaviorTree {

class BehaviorTreeControlCallbacks : public GameCore::AI::Control::Callbacks {
public:
    BehaviorTreeControlCallbacks(GameCore::AI::BehaviorTree::BehaviorTree * tree);
    const String::Basic& GetName() const override;
private:
    GameCore::AI::BehaviorTree::BehaviorTree * m_parent;  // 0x8
};

} // namespace GameCore::AI::BehaviorTree
