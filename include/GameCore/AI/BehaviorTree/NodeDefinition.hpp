#pragma once

#include "GameCore/AI/BehaviorTree/SharedData.hpp"
#include "GameCore/AI/BehaviorTree/NodeData.hpp"

#include "XP2/Types.hpp"

namespace GameCore::AI::BehaviorTree {

class NodeDefinition {
public:
    template<class T>
    SharedData<T>& Get(unsigned int i);

    // Metadata for the factory's scan of the active NodeData alternative.
    struct Slot {
        DataTypes kind = DataTypes::NUM_TREE_DATA_TYPES;
        int type = -1;
        unsigned index = UINT32_MAX;
    };
    std::array<Slot, 9> sharedSlots() const;
    void validateSharedTypes() const;

    NODE_SHAPE NodeShape{};
    NODE_TYPE NodeType{NODE_TYPE::NT_INVALID_NODE};
    NodeData Data;
    unsigned NumSharedData{};
};

} // namespace GameCore::AI::BehaviorTree
