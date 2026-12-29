#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x1fe7fb0
inline uint32 Feature::GetTypeHash() const {
    return m_FeatureTypeHash;
}

} // namespace GameCore::Definition
