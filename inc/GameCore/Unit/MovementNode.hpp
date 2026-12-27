#pragma once

#include "Libraries.hpp"

#include "GameCore/Pathfinder/ResultNode.hpp"

namespace GameCore::Unit {

struct MovementNode : public GameCore::Pathfinder::ResultNode {
    short m_iPortalSource;
    short m_iPortalDestination;
    // XP2 declaration 0x26b1660
    MovementNode();
    // XP2 declaration 0x26aec20
    void Copy(const GameCore::Pathfinder::ResultNode & kSrc);
    const GameCore::Unit::MovementNode * GetTurnDest(int) const;
};

} // namespace GameCore::Unit
