#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Analysis {

class Technology {
public:
    class GraphSearchNode;
    // XP2 declaration 0x21e39c0
    ~Technology();
    // XP2 declaration 0x21e5240
    Technology();
    // XP2 declaration 0x21e5250
    void Initialize();
private:
    // XP2 declaration 0x21e5260
    void BuildTechGraph();
public:
    // XP2 declaration 0x21e5520
    // DWARF: void FindFullResearchPath(GameCore::TechTypes target, GameCore::Analysis::Technology::TechPath & techPath) const;
    void FindFullResearchPath(GameCore::TechTypes target, xp2::Type<"GameCore::Analysis::Technology::TechPath"> & techPath) const;
    // XP2 declaration 0x21e56b0
    // DWARF: int ComputeScienceCost(const GameCore::Analysis::Technology::TechPath & techPath) const;
    int ComputeScienceCost(const xp2::Type<"GameCore::Analysis::Technology::TechPath"> & techPath) const;
private:
    xp2::Type<"GameCore::Analysis::Technology::TechGraph"> m_vTechGraph;  // 0x0
};

class Technology::GraphSearchNode {
public:
    // XP2 declaration 0x21e4060
    ~GraphSearchNode();
    // XP2 declaration 0x21e5710
    GraphSearchNode();
    // XP2 declaration 0x21e5730
    GraphSearchNode(GameCore::TechTypes id);
    // XP2 declaration 0x21e6870
    GraphSearchNode(const Technology::GraphSearchNode &);
    // XP2 declaration 0x21e6b80
    GraphSearchNode(Technology::GraphSearchNode &&);
    // XP2 declaration 0x21e6bb0
    Technology::GraphSearchNode & operator=(const Technology::GraphSearchNode &);
    // XP2 declaration 0x21e6f10
    Technology::GraphSearchNode & operator=(Technology::GraphSearchNode &&);
private:
    GameCore::TechTypes nodeID;  // 0x0
    GameCore::TechTypes previousNodeID;  // 0x4
    int distanceCost;  // 0x8
    xp2::Type<"eastl::vector<GameCore::TechTypes, eastl::allocator>"> preReqs;  // 0x10
};

} // namespace xp2::GameCore::Analysis
