#pragma once

#include "XP2/Types.hpp"

namespace GameCore::Player {

class ResourceSourceSummary {
public:
    // XP2 declaration 0x2b74ac0
    ResourceSourceSummary();
    bool operator==(const ResourceSourceSummary&) const = default;
    GameCore::ResourceTypes m_eResource;  // 0x0
    int m_iResourceAmount;  // 0x4
    bool m_bAnyPillaged;  // 0x8
};

} // namespace GameCore::Player
