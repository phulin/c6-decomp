#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x297aa30
inline uint32 GreatWork::GetGreatWorkTypeHash() const {
    return m_GreatWorkTypeHash;
}

} // namespace GameCore::Definition
