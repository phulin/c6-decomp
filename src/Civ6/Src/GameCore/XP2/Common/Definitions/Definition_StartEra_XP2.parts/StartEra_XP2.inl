#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartEra_XP2.h"

// Linux XP2 RVA 0x2b2c3b0
inline int32 GameCore::Definition::StartEra_XP2::GetDiploVP() const {
    return m_DiploVP;
}
