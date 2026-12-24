#pragma once

#include "GameCore/Definition/Feature.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x26d1570
inline const Technology * Feature::GetRemoveTechReference() const {
    return m_RemoveTechReference;
}

} // namespace GameCore::Definition
