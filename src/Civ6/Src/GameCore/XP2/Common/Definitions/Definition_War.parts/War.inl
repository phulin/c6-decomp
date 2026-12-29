#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_War.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2c6db10
inline uint32 War::GetWarTypeHash() const {
    return m_WarTypeHash;
}

} // namespace GameCore::Definition
