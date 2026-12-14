#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Player {

class ResourceSourceSummary {
public:
    // XP2 declaration 0x2b74ac0
    ResourceSourceSummary();
private:
    GameCore::ResourceTypes m_eResource;  // 0x0
    int m_iResourceAmount;  // 0x4
    bool m_bAnyPillaged;  // 0x8
};

} // namespace xp2::GameCore::Player
