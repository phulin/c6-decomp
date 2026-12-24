#pragma once

#include "GameCore/Player/ResourceSourceSummary.hpp"

namespace GameCore::Player {

// Linux XP2 RVA 0x2b74ac0
inline ResourceSourceSummary::ResourceSourceSummary()
    : m_eResource(ResourceTypes(-1)),
      m_iResourceAmount(0),
      m_bAnyPillaged(false) {}

} // namespace GameCore::Player
