#pragma once

#include "GameCore/Definition/Religion.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x217a4e0
inline bool Religion::IsRequiresCustomName() const {
    return m_RequiresCustomName;
}

} // namespace GameCore::Definition
