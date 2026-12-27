#include "GameCore/AI/BehaviorTree/BehaviorTreeControlCallbacks.hpp"
#include "GameCore/AI/BehaviorTree/BehaviorTree.hpp"
#include "au/GameCore/AI/BehaviorTree/BehaviorTreeControlCallbacks.cpp.h"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26b3d50
const ::String::Basic & BehaviorTreeControlCallbacks::GetName() const {
    return m_parent->GetTreeName();
}

} // namespace GameCore::AI::BehaviorTree
