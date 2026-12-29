#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic_XP2.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x297af70
inline bool Civic_XP2::IsRandomPrereqs() const {
    return m_RandomPrereqs;
}

} // namespace GameCore::Definition
