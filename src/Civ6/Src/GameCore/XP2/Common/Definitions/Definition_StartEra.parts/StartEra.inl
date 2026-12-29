#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartEra.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x29d4480
inline bool StartEra::IsObsoleteReligion() const {
    return m_ObsoleteReligion;
}

} // namespace GameCore::Definition
