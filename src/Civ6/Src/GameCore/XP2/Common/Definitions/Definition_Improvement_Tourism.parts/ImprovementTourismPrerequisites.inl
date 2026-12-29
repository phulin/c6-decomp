#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_Tourism.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x28831d0
inline const Civic * Improvement_Tourism::GetPrereqCivicReference() const {
    return m_PrereqCivicReference;
}

// Linux XP2 RVA 0x28831e0
inline const Technology * Improvement_Tourism::GetPrereqTechReference() const {
    return m_PrereqTechReference;
}

} // namespace GameCore::Definition
