#pragma once

#if 0 // XP2 scaffold
// GameCore::Analysis::Civic
namespace GameCore::Analysis {
class Civic {
public:
    // XP2 declaration 0x21e39b0
    ~Civic();
private:
    using CivicPath = eastl::vector<GameCore::CivicTypes, eastl::allocator>;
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
    struct GraphSearchNode;
    using CivicGraph = eastl::vector<GameCore::Analysis::Civic::GraphSearchNode, eastl::allocator>;
    // XP2 declaration 0x21df290
    void BuildCivicGraph();
    GameCore::Analysis::Civic::CivicGraph m_vCivicGraph;  // offset 0x0
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Analysis::Civic::GraphSearchNode
namespace GameCore::Analysis {
struct Civic::GraphSearchNode {
public:
    // XP2 declaration 0x21e0040
    ~GraphSearchNode();
    // XP2 declaration 0x21e0720
    GraphSearchNode(const GameCore::Analysis::Civic::GraphSearchNode &);
    // XP2 declaration 0x21e0a30
    GraphSearchNode(GameCore::Analysis::Civic::GraphSearchNode &&);
    // XP2 declaration 0x21e0a60
    GameCore::Analysis::Civic::GraphSearchNode & operator=(const GameCore::Analysis::Civic::GraphSearchNode &);
    // XP2 declaration 0x21e0dc0
    GameCore::Analysis::Civic::GraphSearchNode & operator=(GameCore::Analysis::Civic::GraphSearchNode &&);
    // XP2 declaration 0x21df740
    GraphSearchNode();
    // XP2 declaration 0x21df760
    GraphSearchNode(GameCore::CivicTypes id);
    GameCore::CivicTypes nodeID;  // offset 0x0
    GameCore::CivicTypes previousNodeID;  // offset 0x4
    int distanceCost;  // offset 0x8
    eastl::vector<GameCore::CivicTypes, eastl::allocator> preReqs;  // offset 0x10
};
}
#endif // XP2 scaffold
