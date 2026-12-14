#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Pathfinder/PathCache.hpp"

namespace GameCore::Cache::Unit {

class MovementNode : public GameCore::Pathfinder::ResultNode {
public:
    void Copy(const GameCore::Pathfinder::ResultNode & kSrc);
    MovementNode();
    MovementNode(GameCore::Cache::Unit::MovementNode &&);
    short PortalSource() const { return m_iPortalSource; }
    short PortalDestination() const { return m_iPortalDestination; }

private:
    short m_iPortalSource;  // 0x10
    short m_iPortalDestination;  // 0x12
};

} // namespace GameCore::Cache::Unit
