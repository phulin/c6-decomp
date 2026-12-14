#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Pathfinder/ResultNode.hpp"

namespace xp2::GameCore::Unit {

class MovementNode : public GameCore::Pathfinder::ResultNode {
public:
    // XP2 declaration 0x26b1700
    MovementNode(GameCore::Unit::MovementNode &&);
private:
    short m_iPortalSource;  // 0x10
    short m_iPortalDestination;  // 0x12
};

} // namespace xp2::GameCore::Unit
