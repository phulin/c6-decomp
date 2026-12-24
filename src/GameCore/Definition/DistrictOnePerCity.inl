#pragma once

#include "GameCore/Definition/District.hpp"

// Linux XP2 RVA 0x1fe24f0
inline bool GameCore::Definition::District::IsOnePerCity() const {
    return m_OnePerCity;
}
