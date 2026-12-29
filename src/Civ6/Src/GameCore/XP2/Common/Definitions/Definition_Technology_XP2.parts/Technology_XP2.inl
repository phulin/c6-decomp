#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology_XP2.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2a2e730
inline bool Technology_XP2::IsRandomPrereqs() const {
    return m_RandomPrereqs;
}

} // namespace GameCore::Definition
