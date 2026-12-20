#include "GameCore/Analysis/Civic.hpp"
#include "GameCore/Player/Culture.hpp"

namespace GameCore::Analysis {

// Linux XP2 RVA 0x21df280
void Civic::Initialize() { BuildCivicGraph(); }

// Linux XP2 RVA 0x21df740
Civic::GraphSearchNode::GraphSearchNode()
    : nodeID{-1}, previousNodeID{-1}, distanceCost(INT_MAX) {}

// Linux XP2 RVA 0x21df760
Civic::GraphSearchNode::GraphSearchNode(GameCore::CivicTypes id)
    : nodeID{id}, previousNodeID{-1}, distanceCost(INT_MAX) {}

} // namespace GameCore::Analysis

namespace GameCore::Analysis {

// Linux XP2 RVA 0x21df270
Civic::Civic() = default;

} // namespace GameCore::Analysis
