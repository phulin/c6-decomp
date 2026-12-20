#include "GameCore/AI/BehaviorTree/NavalChooseTargetDecorator.hpp"
#include "GameCore/AI/BehaviorTree/BehaviorTree.hpp"
#include "GameCore/AI/BehaviorTree/DecisionState.hpp"
#include "GameCore/AI/BehaviorTree/Manager.hpp"
#include "GameCore/AI/BehaviorTree/NodeData.hpp"
#include "GameCore/AI/Operation/Operation.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Player/Instance.hpp"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26e9230
unsigned int NavalChooseTargetDecorator::Next(unsigned int, const GameCore::AI::BehaviorTree::DecisionState & decision) {
    return decision.StartAt;
}

// Linux XP2 RVA 0x26e9560
unsigned int NavalChooseTargetDecorator::ParentUpdate(GameCore::AI::BehaviorTree::ACTION_STATE & current, GameCore::AI::BehaviorTree::ACTION_STATE child, unsigned int, GameCore::AI::BehaviorTree::NodeData &, GameCore::AI::BehaviorTree::DecisionState & decision) {
    if (child == ACTION_STATE::BT_READY) return 0;
    current = child;
    return decision.Jump;
}

} // namespace GameCore::AI::BehaviorTree
