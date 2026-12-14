#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Analysis {

class Civic {
public:
    class GraphSearchNode;
    // XP2 declaration 0x21df270
    Civic();
    // XP2 declaration 0x21df280
    void Initialize();
private:
    // XP2 declaration 0x21df290
    void BuildCivicGraph();
public:
    // XP2 declaration 0x21df550
    // DWARF: void FindFullCulturePath(GameCore::CivicTypes target, GameCore::Analysis::Civic::CivicPath & civicPath) const;
    void FindFullCulturePath(GameCore::CivicTypes target, xp2::Type<"GameCore::Analysis::Civic::CivicPath"> & civicPath) const;
    // XP2 declaration 0x21df6e0
    // DWARF: int ComputeCultureCost(const GameCore::Analysis::Civic::CivicPath & civicPath) const;
    int ComputeCultureCost(const xp2::Type<"GameCore::Analysis::Civic::CivicPath"> & civicPath) const;
    // XP2 declaration 0x21e39b0
    ~Civic();
private:
    xp2::Type<"GameCore::Analysis::Civic::CivicGraph"> m_vCivicGraph;  // 0x0
};

class Civic::GraphSearchNode {
public:
    // XP2 declaration 0x21df740
    GraphSearchNode();
    // XP2 declaration 0x21df760
    GraphSearchNode(GameCore::CivicTypes id);
    // XP2 declaration 0x21e0040
    ~GraphSearchNode();
    // XP2 declaration 0x21e0720
    GraphSearchNode(const Civic::GraphSearchNode &);
    // XP2 declaration 0x21e0a30
    GraphSearchNode(Civic::GraphSearchNode &&);
    // XP2 declaration 0x21e0a60
    Civic::GraphSearchNode & operator=(const Civic::GraphSearchNode &);
    // XP2 declaration 0x21e0dc0
    Civic::GraphSearchNode & operator=(Civic::GraphSearchNode &&);
private:
    GameCore::CivicTypes nodeID;  // 0x0
    GameCore::CivicTypes previousNodeID;  // 0x4
    int distanceCost;  // 0x8
    xp2::Type<"eastl::vector<GameCore::CivicTypes, eastl::allocator>"> preReqs;  // 0x10
};

} // namespace xp2::GameCore::Analysis
