#pragma once
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
namespace GameCore::Unit {
inline MovementNode::MovementNode() : m_iPortalSource(-1), m_iPortalDestination(-1) {}
}
namespace GameCore::Unit {
inline void MovementNode::Copy(const Pathfinder::ResultNode& kSrc) {
    Pathfinder::ResultNode::operator=(kSrc);
}
}
