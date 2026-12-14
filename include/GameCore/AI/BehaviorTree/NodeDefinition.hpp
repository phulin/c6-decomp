#pragma once

#include "GameCore/AI/BehaviorTree/SharedData.hpp"
#include "GameCore/AI/BehaviorTree/NodeData.hpp"

#include "XP2/Types.hpp"

namespace GameCore::AI::BehaviorTree {

class NodeDefinition {
public:
    template<class T>
    SharedData<T>& Get(unsigned int i);

    NODE_SHAPE NodeShape{};
    NODE_TYPE NodeType{NODE_TYPE::NT_INVALID_NODE};
    NodeData Data;
    unsigned NumSharedData{};
};

// XP2 declaration 0x26e2380
template<> SharedData<PriorityList<GameCore::UnitTypes>>& NodeDefinition::Get<PriorityList<GameCore::UnitTypes>>(unsigned int);

// XP2 declaration 0x26e2460
template<> SharedData<PriorityList<GameCore::TechTypes>>& NodeDefinition::Get<PriorityList<GameCore::TechTypes>>(unsigned int);

// XP2 declaration 0x26e2540
template<> SharedData<PriorityList<GameCore::BuildingTypes>>& NodeDefinition::Get<PriorityList<GameCore::BuildingTypes>>(unsigned int);

// XP2 declaration 0x26e2620
template<> SharedData<int>& NodeDefinition::Get<int>(unsigned int);

// XP2 declaration 0x26e2700
template<> SharedData<bool>& NodeDefinition::Get<bool>(unsigned int);

// XP2 declaration 0x26e27e0
template<> SharedData<Simulation::PlotCoord>& NodeDefinition::Get<Simulation::PlotCoord>(unsigned int);

// XP2 declaration 0x26e28c0
template<> SharedData<std::string>& NodeDefinition::Get<std::string>(unsigned int);

// XP2 declaration 0x26e29a0
template<> SharedData<PriorityList<GameCore::ImprovementTypes>>& NodeDefinition::Get<PriorityList<GameCore::ImprovementTypes>>(unsigned int);

// XP2 declaration 0x26e2a80
template<> SharedData<PriorityList<unsigned int>>& NodeDefinition::Get<PriorityList<unsigned int>>(unsigned int);

// XP2 declaration 0x26e2b60
template<> SharedData<FixedPointT<8>>& NodeDefinition::Get<FixedPointT<8>>(unsigned int);

// XP2 declaration 0x26e2c40
template<> SharedData<PriorityList<GameCore::DistrictTypes>>& NodeDefinition::Get<PriorityList<GameCore::DistrictTypes>>(unsigned int);

// XP2 declaration 0x26e2d20
template<> SharedData<PriorityList<GameCore::CivicTypes>>& NodeDefinition::Get<PriorityList<GameCore::CivicTypes>>(unsigned int);

} // namespace GameCore::AI::BehaviorTree
