#pragma once
#include "GameCore/Cache/Unit/MovementNode.hpp"
namespace GameCore::Cache::Unit {
inline MovementNode::MovementNode()
    : m_iPortalSource(-1), m_iPortalDestination(-1) {}
}
namespace GameCore::Cache::Unit {
inline void MovementNode::Copy(const GameCore::Pathfinder::ResultNode & source) {
    GameCore::Pathfinder::ResultNode::operator=(source);
}
}
