#pragma once

#include "GameCore/Definition/Civilization.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x263d690
inline uint32 Civilization::GetCivilizationTypeHash() const {
    return m_CivilizationTypeHash;
}

} // namespace GameCore::Definition
