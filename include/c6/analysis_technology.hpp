#pragma once

#if 0 // XP2 scaffold
// GameCore::Analysis::Technology
namespace GameCore::Analysis {
class Technology {
public:
    // XP2 declaration 0x21e39c0
    ~Technology();
private:
    using TechPath = eastl::vector<GameCore::TechTypes, eastl::allocator>;
public:
    // XP2 declaration 0x21e5240
    Technology();
    // XP2 declaration 0x21e5250
    void Initialize();
    // XP2 declaration 0x21e5520
    void FindFullResearchPath(GameCore::TechTypes target, GameCore::Analysis::Technology::TechPath & techPath) const;
    // XP2 declaration 0x21e56b0
    int ComputeScienceCost(const GameCore::Analysis::Technology::TechPath & techPath) const;
private:
    struct GraphSearchNode;
    using TechGraph = eastl::vector<GameCore::Analysis::Technology::GraphSearchNode, eastl::allocator>;
    // XP2 declaration 0x21e5260
    void BuildTechGraph();
    GameCore::Analysis::Technology::TechGraph m_vTechGraph;  // offset 0x0
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Analysis::Technology::GraphSearchNode
namespace GameCore::Analysis {
struct Technology::GraphSearchNode {
public:
    // XP2 declaration 0x21e4060
    ~GraphSearchNode();
    // XP2 declaration 0x21e6870
    GraphSearchNode(const GameCore::Analysis::Technology::GraphSearchNode &);
    // XP2 declaration 0x21e6b80
    GraphSearchNode(GameCore::Analysis::Technology::GraphSearchNode &&);
    // XP2 declaration 0x21e6bb0
    GameCore::Analysis::Technology::GraphSearchNode & operator=(const GameCore::Analysis::Technology::GraphSearchNode &);
    // XP2 declaration 0x21e6f10
    GameCore::Analysis::Technology::GraphSearchNode & operator=(GameCore::Analysis::Technology::GraphSearchNode &&);
    // XP2 declaration 0x21e5710
    GraphSearchNode();
    // XP2 declaration 0x21e5730
    GraphSearchNode(GameCore::TechTypes id);
    GameCore::TechTypes nodeID;  // offset 0x0
    GameCore::TechTypes previousNodeID;  // offset 0x4
    int distanceCost;  // offset 0x8
    eastl::vector<GameCore::TechTypes, eastl::allocator> preReqs;  // offset 0x10
};
}
#endif // XP2 scaffold
