#pragma once

#include "GameCore/Definition/Improvement.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x26d4490
inline bool Improvement::IsCanBuildOutsideTerritory() const {
    return m_CanBuildOutsideTerritory;
}

} // namespace GameCore::Definition
