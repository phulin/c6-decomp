#include "GameCore/Unit/MovementNode.hpp"

namespace GameCore::Unit {

// Linux XP2 RVA 0x26b1660
MovementNode::MovementNode() : m_iPortalSource(-1), m_iPortalDestination(-1) {}

// Linux XP2 RVA 0x26aec20
void MovementNode::Copy(const Pathfinder::ResultNode& kSrc) {
    Pathfinder::ResultNode::operator=(kSrc);
}

} // namespace GameCore::Unit
