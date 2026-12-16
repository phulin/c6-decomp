#include "GameCore/Analysis/Technology.hpp"

#include "GameCore/Player/Techs.hpp"
#include "BuildGraph.hpp"

#include <climits>
#include <stdexcept>

namespace GameCore::Analysis {

const Technology::TechGraph& Technology::Graph() const { return m_vTechGraph; }

// Linux XP2 RVA 0x21e39c0
Technology::~Technology() = default;

// Linux XP2 RVA 0x21e5240
Technology::Technology() = default;

// Linux XP2 RVA 0x21e5250
void Technology::Initialize() { BuildTechGraph(); }

// Linux XP2 RVA 0x21e5260
void Technology::BuildTechGraph() {
    if (!source) throw std::logic_error("analysis needs game Techs");
    BuildGraph(m_vTechGraph, *source, &Game::Techs::GetTechPrerequisites, &Game::Techs::GetTechCost);
}

// Linux XP2 RVA 0x21e5520
void Technology::FindFullResearchPath(GameCore::TechTypes target, TechPath & techPath) const {
    if (!source) throw std::logic_error("analysis needs game Techs");
    FindFullPath(m_vTechGraph, target, techPath, *source, &Game::Techs::FindTechnology);
}

// Linux XP2 RVA 0x21e56b0
int Technology::ComputeScienceCost(const TechPath & techPath) const {
    if (!source) throw std::logic_error("analysis needs game Techs");
    unsigned total = 0;
    for (auto id : techPath) total += source->GetTechCost(static_cast<int>(id), true);
    return static_cast<int>(total);
}

// Linux XP2 RVA 0x21e4060
Technology::GraphSearchNode::~GraphSearchNode() = default;

// Linux XP2 RVA 0x21e5710
Technology::GraphSearchNode::GraphSearchNode()
    : nodeID{-1}, previousNodeID{-1}, distanceCost(INT_MAX) {}

// Linux XP2 RVA 0x21e5730
Technology::GraphSearchNode::GraphSearchNode(GameCore::TechTypes id)
    : nodeID{id}, previousNodeID{-1}, distanceCost(INT_MAX) {}

// Linux XP2 RVA 0x21e6870
Technology::GraphSearchNode::GraphSearchNode(const Technology::GraphSearchNode &) = default;

// Linux XP2 RVA 0x21e6b80
Technology::GraphSearchNode::GraphSearchNode(Technology::GraphSearchNode &&) = default;

// Linux XP2 RVA 0x21e6bb0
Technology::GraphSearchNode & Technology::GraphSearchNode::operator=(const Technology::GraphSearchNode &) = default;

// Linux XP2 RVA 0x21e6f10
Technology::GraphSearchNode & Technology::GraphSearchNode::operator=(Technology::GraphSearchNode &&) = default;

} // namespace GameCore::Analysis
