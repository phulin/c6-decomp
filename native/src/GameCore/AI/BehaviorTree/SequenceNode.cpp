#include "GameCore/AI/BehaviorTree/SequenceNode.hpp"
#include "GameCore/AI/BehaviorTree/DecisionState.hpp"
#include "GameCore/AI/BehaviorTree/Manager.hpp"
#include "GameCore/AI/BehaviorTree/NodeData.hpp"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26dcc70
unsigned int SequenceNode::Next(unsigned int current, const GameCore::AI::BehaviorTree::DecisionState & decision) {
    return decision.StartAt > current ? decision.StartAt : current + 1;
}

} // namespace GameCore::AI::BehaviorTree
