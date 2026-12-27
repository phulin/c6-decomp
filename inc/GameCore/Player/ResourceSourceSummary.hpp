#pragma once

#include "Libraries.hpp"

#include "GameCore/ResourceTypes.hpp"

namespace GameCore::Player {

struct ResourceSourceSummary {
    GameCore::ResourceTypes m_eResource;
    int m_iResourceAmount;
    bool m_bAnyPillaged;
    // XP2 declaration 0x2b74ac0
    ResourceSourceSummary();
};

} // namespace GameCore::Player
