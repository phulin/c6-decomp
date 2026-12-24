#pragma once

#include "GameCore/Definition/Feature.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x1fe7fb0
inline uint32 Feature::GetTypeHash() const {
    return m_FeatureTypeHash;
}

} // namespace GameCore::Definition
