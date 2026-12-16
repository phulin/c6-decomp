#pragma once

#include "XP2/Types.hpp"

#include <EASTL/vector.h>

namespace GameCore::Analysis {

class Civic {
public:
    using CivicPath = eastl::vector<GameCore::CivicTypes>;
    class GraphSearchNode;
    using CivicGraph = eastl::vector<GraphSearchNode>;

    Civic();
    void Initialize();
    [[nodiscard]] const CivicGraph& Graph() const;
private:
    void BuildCivicGraph();
public:
    // XP2 declaration 0x21df550
    // DWARF: void FindFullCulturePath(GameCore::CivicTypes target, GameCore::Analysis::Civic::CivicPath & civicPath) const;
    void FindFullCulturePath(GameCore::CivicTypes target, CivicPath & civicPath) const;
    // XP2 declaration 0x21df6e0
    // DWARF: int ComputeCultureCost(const GameCore::Analysis::Civic::CivicPath & civicPath) const;
    int ComputeCultureCost(const CivicPath & civicPath) const;
    ~Civic();
private:
    CivicGraph m_vCivicGraph;  // 0x0
    friend class Manager;
    const Game::Culture* source = nullptr;
};

class Civic::GraphSearchNode {
public:
    GraphSearchNode();
    GraphSearchNode(GameCore::CivicTypes id);
    ~GraphSearchNode();
    GraphSearchNode(const Civic::GraphSearchNode &);
    GraphSearchNode(Civic::GraphSearchNode &&);
    Civic::GraphSearchNode & operator=(const Civic::GraphSearchNode &);
    Civic::GraphSearchNode & operator=(Civic::GraphSearchNode &&);
    GameCore::CivicTypes nodeID;  // 0x0
    GameCore::CivicTypes previousNodeID;  // 0x4
    int distanceCost;  // 0x8
    eastl::vector<GameCore::CivicTypes> preReqs;  // 0x10
};

} // namespace GameCore::Analysis
