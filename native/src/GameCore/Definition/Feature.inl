#pragma once

#include "GameCore/Definition/Feature.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2194af0
inline bool Feature::IsNaturalWonder() const {
    return m_NaturalWonder;
}

} // namespace GameCore::Definition
