#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x1fe29a0
inline bool Building::IsRequiresPlacement() const {
    return m_RequiresPlacement;
}

// Linux XP2 RVA 0x1fe2aa0
inline const District * Building::GetPrereqDistrictReference() const { return m_PrereqDistrictReference; }

} // namespace GameCore::Definition
