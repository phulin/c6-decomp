#pragma once

#include "xp2/types.hpp"
#include "c6/skip_turn/path_cache.hpp"

namespace GameCore::Cache::Unit {

class MovementNode : public GameCore::Pathfinder::ResultNode {
public:
    // XP2 declaration 0x2805f10
    void Copy(const GameCore::Pathfinder::ResultNode & kSrc);
    // XP2 declaration 0x2807cc0
    MovementNode();
    // XP2 declaration 0x2807d60
    MovementNode(GameCore::Cache::Unit::MovementNode &&);
private:
    short m_iPortalSource;  // 0x10
    short m_iPortalDestination;  // 0x12
};

} // namespace GameCore::Cache::Unit
