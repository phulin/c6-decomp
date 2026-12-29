#pragma once
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Manager.h"
namespace GameCore::Cache::Unit {
inline MovementNode::MovementNode()
    : m_iPortalSource(-1), m_iPortalDestination(-1) {}
}
namespace GameCore::Cache::Unit {
inline void MovementNode::Copy(const GameCore::Pathfinder::ResultNode & source) {
    GameCore::Pathfinder::ResultNode::operator=(source);
}
}
