#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ResolutionEffect.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x242c490
inline int32 ResolutionEffect::GetWhichEffect() const {
    return m_WhichEffect;
}

} // namespace GameCore::Definition
