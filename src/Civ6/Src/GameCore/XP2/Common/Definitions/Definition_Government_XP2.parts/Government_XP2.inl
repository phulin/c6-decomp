#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Government_XP2.h"

// Linux XP2 RVA 0x21d5bf0
inline int32 GameCore::Definition::Government_XP2::GetFavor() const {
    return m_Favor;
}
