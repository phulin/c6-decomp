#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x1fe2550
inline const Technology * District::GetPrereqTechReference() const { return m_PrereqTechReference; }

// Linux XP2 RVA 0x1fe2570
inline const Civic * District::GetPrereqCivicReference() const { return m_PrereqCivicReference; }

} // namespace GameCore::Definition
