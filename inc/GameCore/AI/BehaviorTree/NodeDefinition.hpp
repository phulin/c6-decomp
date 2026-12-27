#pragma once

#include "Libraries.hpp"

#include "GameCore/AI/BehaviorTree/NODE_SHAPE.hpp"
#include "GameCore/AI/BehaviorTree/NODE_TYPE.hpp"
#include "GameCore/AI/BehaviorTree/NodeData.hpp"
#include "GameCore/AI/BehaviorTree/SharedData.hpp"
#include "uint.hpp"

namespace GameCore::AI::BehaviorTree {

struct NodeDefinition {
    GameCore::AI::BehaviorTree::NODE_SHAPE NodeShape;
    GameCore::AI::BehaviorTree::NODE_TYPE NodeType;
    GameCore::AI::BehaviorTree::NodeData Data;
    uint NumSharedData;
    // XP2 declaration 0x26e2380
    // XP2 declaration 0x26e2460
    // XP2 declaration 0x26e2540
    // XP2 declaration 0x26e2620
    // XP2 declaration 0x26e2700
    // XP2 declaration 0x26e27e0
    // XP2 declaration 0x26e28c0
    // XP2 declaration 0x26e29a0
    // XP2 declaration 0x26e2a80
    // XP2 declaration 0x26e2b60
    // XP2 declaration 0x26e2c40
    // XP2 declaration 0x26e2d20
    template<class MethodT0>
    GameCore::AI::BehaviorTree::SharedData<MethodT0> & Get(unsigned int i);
};

} // namespace GameCore::AI::BehaviorTree
