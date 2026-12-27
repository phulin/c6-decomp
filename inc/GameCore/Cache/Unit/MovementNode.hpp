#pragma once

#include "Libraries.hpp"

#include "GameCore/Pathfinder/ResultNode.hpp"

namespace GameCore::Cache::Unit {

struct MovementNode : public GameCore::Pathfinder::ResultNode {
    short m_iPortalSource;
    short m_iPortalDestination;
    // XP2 declaration 0x2807cc0
    MovementNode();
    // XP2 declaration 0x2805f10
    void Copy(const GameCore::Pathfinder::ResultNode & kSrc);
    const GameCore::Cache::Unit::MovementNode * GetTurnDest(int) const;
};

} // namespace GameCore::Cache::Unit
