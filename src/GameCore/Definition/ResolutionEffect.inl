#pragma once

#include "GameCore/Definition/ResolutionEffect.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x242c490
inline int32 ResolutionEffect::GetWhichEffect() const {
    return m_WhichEffect;
}

} // namespace GameCore::Definition
