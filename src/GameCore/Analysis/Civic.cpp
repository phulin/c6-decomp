#include "GameCore/Analysis/Civic.hpp"

#include "GameCore/Player/Culture.hpp"
#include "BuildGraph.hpp"

#include <climits>
#include <stdexcept>

namespace GameCore::Analysis {

const Civic::CivicGraph& Civic::Graph() const { return m_vCivicGraph; }

// Linux XP2 RVA 0x21df270
Civic::Civic() = default;

// Linux XP2 RVA 0x21df280
void Civic::Initialize() { BuildCivicGraph(); }

// Linux XP2 RVA 0x21df290
void Civic::BuildCivicGraph() {
    if (!source) throw std::logic_error("analysis needs game Culture");
    BuildGraph(m_vCivicGraph, *source, &Game::Culture::GetCivicPrerequisites, &Game::Culture::GetCivicCost);
}

// Linux XP2 RVA 0x21df550
void Civic::FindFullCulturePath(GameCore::CivicTypes target, CivicPath & civicPath) const {
    if (!source) throw std::logic_error("analysis needs game Culture");
    FindFullPath(m_vCivicGraph, target, civicPath, *source, &Game::Culture::FindCivic);
}

// Linux XP2 RVA 0x21df6e0
int Civic::ComputeCultureCost(const CivicPath & civicPath) const {
    if (!source) throw std::logic_error("analysis needs game Culture");
    unsigned total = 0;
    for (auto id : civicPath) total += source->GetCivicCost(static_cast<int>(id), true);
    return static_cast<int>(total);
}

// Linux XP2 RVA 0x21e39b0
Civic::~Civic() = default;

// Linux XP2 RVA 0x21df740
Civic::GraphSearchNode::GraphSearchNode()
    : nodeID{-1}, previousNodeID{-1}, distanceCost(INT_MAX) {}

// Linux XP2 RVA 0x21df760
Civic::GraphSearchNode::GraphSearchNode(GameCore::CivicTypes id)
    : nodeID{id}, previousNodeID{-1}, distanceCost(INT_MAX) {}

// Linux XP2 RVA 0x21e0040
Civic::GraphSearchNode::~GraphSearchNode() = default;

// Linux XP2 RVA 0x21e0720
Civic::GraphSearchNode::GraphSearchNode(const Civic::GraphSearchNode &) = default;

// Linux XP2 RVA 0x21e0a30
Civic::GraphSearchNode::GraphSearchNode(Civic::GraphSearchNode &&) = default;

// Linux XP2 RVA 0x21e0a60
Civic::GraphSearchNode & Civic::GraphSearchNode::operator=(const Civic::GraphSearchNode &) = default;

// Linux XP2 RVA 0x21e0dc0
Civic::GraphSearchNode & Civic::GraphSearchNode::operator=(Civic::GraphSearchNode &&) = default;

} // namespace GameCore::Analysis
