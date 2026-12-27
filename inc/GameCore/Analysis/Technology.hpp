#pragma once

#include "Libraries.hpp"

#include "GameCore/TechTypes.hpp"

namespace GameCore::Analysis {

class Technology {
    struct GraphSearchNode;
    using TechPath = eastl::vector<GameCore::TechTypes, eastl::allocator>;
    using TechGraph = eastl::vector<GameCore::Analysis::Technology::GraphSearchNode, eastl::allocator>;
    struct GraphSearchNode {
        GameCore::TechTypes nodeID;
        GameCore::TechTypes previousNodeID;
        int distanceCost;
        eastl::vector<GameCore::TechTypes, eastl::allocator> preReqs;
        // XP2 declaration 0x21e5710
        GraphSearchNode();
        // XP2 declaration 0x21e5730
        GraphSearchNode(GameCore::TechTypes id);
    };
    GameCore::Analysis::Technology::TechGraph m_vTechGraph;
public:
    // XP2 declaration 0x21e5240
    Technology() = default;
    // XP2 declaration 0x21e5250
    void Initialize();
    // XP2 declaration 0x21e5520
    void FindFullResearchPath(GameCore::TechTypes target, GameCore::Analysis::Technology::TechPath & techPath) const;
    // XP2 declaration 0x21e56b0
    int ComputeScienceCost(const GameCore::Analysis::Technology::TechPath & techPath) const;
private:
    // XP2 declaration 0x21e5260
    void BuildTechGraph();
};

} // namespace GameCore::Analysis
