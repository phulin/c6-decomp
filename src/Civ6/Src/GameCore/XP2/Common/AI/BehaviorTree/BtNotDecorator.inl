#pragma once

#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BtNotDecorator.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeData.h"
namespace GameCore::AI::BehaviorTree {
inline unsigned int HasPlayerAbilityDecorator::Next(unsigned int, const GameCore::AI::BehaviorTree::DecisionState & decision) {
    return decision.StartAt;
}
}
