#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Analysis {

class Civic {
    struct GraphSearchNode;
public:
    using CivicPath = eastl::vector<GameCore::CivicTypes, eastl::allocator>;
private:
    using CivicGraph = eastl::vector<GameCore::Analysis::Civic::GraphSearchNode, eastl::allocator>;
    struct GraphSearchNode {
        GameCore::CivicTypes nodeID;
        GameCore::CivicTypes previousNodeID;
        int distanceCost;
        eastl::vector<GameCore::CivicTypes, eastl::allocator> preReqs;
        // XP2 declaration 0x21df740
        GraphSearchNode();
        // XP2 declaration 0x21df760
        GraphSearchNode(GameCore::CivicTypes id);
    };
    GameCore::Analysis::Civic::CivicGraph m_vCivicGraph;
public:
    // XP2 declaration 0x21df270
    Civic();
    // XP2 declaration 0x21df280
    void Initialize();
    // XP2 declaration 0x21df550
    void FindFullCulturePath(GameCore::CivicTypes target, GameCore::Analysis::Civic::CivicPath & civicPath) const;
    // XP2 declaration 0x21df6e0
    int ComputeCultureCost(const GameCore::Analysis::Civic::CivicPath & civicPath) const;
private:
    // XP2 declaration 0x21df290
    void BuildCivicGraph();
};

} // namespace GameCore::Analysis
