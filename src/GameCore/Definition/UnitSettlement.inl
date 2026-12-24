#pragma once

#include "GameCore/Definition/Unit.hpp"

// Linux XP2 RVA 0x1fe5270
inline bool GameCore::Definition::Unit::IsFoundCity() const {
    return m_FoundCity;
}
