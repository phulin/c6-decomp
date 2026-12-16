#pragma once

#include "XP2/Types.hpp"

#include <EASTL/vector.h>

namespace GameCore::Analysis {

class Technology {
public:
    class GraphSearchNode;
    using TechGraph = eastl::vector<GraphSearchNode>;
    using TechPath = eastl::vector<GameCore::TechTypes>;

    ~Technology();
    Technology();
    void Initialize();
    [[nodiscard]] const TechGraph& Graph() const;
private:
    void BuildTechGraph();
public:
    // XP2 declaration 0x21e5520
    // DWARF: void FindFullResearchPath(GameCore::TechTypes target, GameCore::Analysis::Technology::TechPath & techPath) const;
    void FindFullResearchPath(GameCore::TechTypes target, TechPath & techPath) const;
    // XP2 declaration 0x21e56b0
    // DWARF: int ComputeScienceCost(const GameCore::Analysis::Technology::TechPath & techPath) const;
    int ComputeScienceCost(const TechPath & techPath) const;
private:
    TechGraph m_vTechGraph;  // 0x0
    friend class Manager;
    const Game::Techs* source = nullptr;
};

class Technology::GraphSearchNode {
public:
    ~GraphSearchNode();
    GraphSearchNode();
    GraphSearchNode(GameCore::TechTypes id);
    GraphSearchNode(const Technology::GraphSearchNode &);
    GraphSearchNode(Technology::GraphSearchNode &&);
    Technology::GraphSearchNode & operator=(const Technology::GraphSearchNode &);
    Technology::GraphSearchNode & operator=(Technology::GraphSearchNode &&);
    GameCore::TechTypes nodeID;  // 0x0
    GameCore::TechTypes previousNodeID;  // 0x4
    int distanceCost;  // 0x8
    eastl::vector<GameCore::TechTypes> preReqs;  // 0x10
};

} // namespace GameCore::Analysis
