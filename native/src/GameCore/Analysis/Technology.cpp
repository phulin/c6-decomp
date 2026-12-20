#include "GameCore/Analysis/Technology.hpp"
#include "GameCore/Player/Techs.hpp"

namespace GameCore::Analysis {

// Linux XP2 RVA 0x21e5250
void Technology::Initialize() { BuildTechGraph(); }

// Linux XP2 RVA 0x21e5710
Technology::GraphSearchNode::GraphSearchNode()
    : nodeID{-1}, previousNodeID{-1}, distanceCost(INT_MAX) {}

// Linux XP2 RVA 0x21e5730
Technology::GraphSearchNode::GraphSearchNode(GameCore::TechTypes id)
    : nodeID{id}, previousNodeID{-1}, distanceCost(INT_MAX) {}

} // namespace GameCore::Analysis

namespace GameCore::Analysis {

// Linux XP2 RVA 0x21e5240
Technology::Technology() = default;

} // namespace GameCore::Analysis
