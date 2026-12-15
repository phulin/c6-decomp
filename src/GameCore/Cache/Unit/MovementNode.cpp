#include "GameCore/Cache/Unit/MovementNode.hpp"

namespace GameCore::Cache::Unit {

// Linux XP2 RVA 0x2805f10
void MovementNode::Copy(const GameCore::Pathfinder::ResultNode& source) {
    GameCore::Pathfinder::ResultNode::operator=(source);
}

// Linux XP2 RVA 0x2807cc0
MovementNode::MovementNode() : m_iPortalSource(-1), m_iPortalDestination(-1) {}

// Linux XP2 RVA 0x2807d60
MovementNode::MovementNode(MovementNode&&) = default;

short MovementNode::PortalSource() const { return m_iPortalSource; }

short MovementNode::PortalDestination() const { return m_iPortalDestination; }

} // namespace GameCore::Cache::Unit
