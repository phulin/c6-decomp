#pragma once
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/GatherBuildings.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeData.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeData.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
namespace GameCore::AI::BehaviorTree {
inline const char* GatherBuildingsNode::Log(const NodeData&, ACTION_STATE, const BehaviorTree&, ::String::Basic& output) {
    return output.c_str();
}
}
