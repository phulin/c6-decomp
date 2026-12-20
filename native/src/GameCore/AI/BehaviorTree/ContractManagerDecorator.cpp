#include "GameCore/AI/BehaviorTree/ContractManagerDecorator.hpp"
#include "GameCore/AI/BehaviorTree/BehaviorTree.hpp"
#include "GameCore/AI/BehaviorTree/DecisionState.hpp"
#include "GameCore/AI/BehaviorTree/NodeData.hpp"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/Control/Handle.hpp"
#include "GameCore/Player/Instance.hpp"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26da980
unsigned int ContractManagerDecorator::Next(unsigned int, const GameCore::AI::BehaviorTree::DecisionState & decision) {
    return decision.StartAt;
}

// Linux XP2 RVA 0x26daf90
unsigned int ContractManagerDecorator::ParentUpdate(GameCore::AI::BehaviorTree::ACTION_STATE & current, GameCore::AI::BehaviorTree::ACTION_STATE child, unsigned int, GameCore::AI::BehaviorTree::NodeData &, GameCore::AI::BehaviorTree::DecisionState & decision) {
    if (current == ACTION_STATE::BT_READY) current = child;
    current = std::max(current, child);
    return current == ACTION_STATE::BT_READY ? 0 : decision.Jump;
}

} // namespace GameCore::AI::BehaviorTree
