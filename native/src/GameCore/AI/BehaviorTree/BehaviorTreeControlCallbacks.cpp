#include "GameCore/AI/BehaviorTree/BehaviorTreeControlCallbacks.hpp"
#include "GameCore/AI/BehaviorTree/BehaviorTree.hpp"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26b3d20
BehaviorTreeControlCallbacks::BehaviorTreeControlCallbacks(GameCore::AI::BehaviorTree::BehaviorTree * tree)
    : m_parent(tree) {

}

// Linux XP2 RVA 0x26b3d50
const ::String::Basic & BehaviorTreeControlCallbacks::GetName() const {
    return m_parent->GetTreeName();
}

} // namespace GameCore::AI::BehaviorTree
