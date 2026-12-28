#pragma once
#include "GameCore/AI/BehaviorTree/GatherBuildingsNode.hpp"
#include "GameCore/AI/BehaviorTree/ACTION_STATE.hpp"
#include "GameCore/AI/BehaviorTree/BehaviorTree.hpp"
#include "GameCore/AI/BehaviorTree/NodeData.hpp"
#include "String/Basic.hpp"
namespace GameCore::AI::BehaviorTree {
inline const char* GatherBuildingsNode::Log(const NodeData&, ACTION_STATE, const BehaviorTree&, ::String::Basic& output) {
    return output.c_str();
}
}
