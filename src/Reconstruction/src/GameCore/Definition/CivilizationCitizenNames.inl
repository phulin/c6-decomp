#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CivilizationCitizenName.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x29b3640
inline const CivilizationCitizenNameReferenceCollection & Civilization::GetCitizenNameCollection() const {
    return m_CitizenNameCollection;
}

// Linux XP2 RVA 0x2b557c0
inline bool CivilizationCitizenName::IsFemale() const {
    return m_Female;
}

// Linux XP2 RVA 0x2b557d0
inline bool CivilizationCitizenName::IsModern() const {
    return m_Modern;
}

} // namespace GameCore::Definition
