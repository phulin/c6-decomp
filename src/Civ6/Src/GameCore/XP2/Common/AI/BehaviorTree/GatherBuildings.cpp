#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/GatherBuildings.h"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26e4030
const char* GatherBuildingsNode::Log(const NodeData&, ACTION_STATE, const BehaviorTree&, ::String::Basic& output) {
    return output.c_str();
}

} // namespace GameCore::AI::BehaviorTree
