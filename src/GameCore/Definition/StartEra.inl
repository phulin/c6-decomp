#pragma once

#include "GameCore/Definition/StartEra.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x29d4480
inline bool StartEra::IsObsoleteReligion() const {
    return m_ObsoleteReligion;
}

} // namespace GameCore::Definition
