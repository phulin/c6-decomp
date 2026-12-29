#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CivicPrereq.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2520100
inline const GameCore::Definition::Civic * CivicPrereq::GetPrereqCivicReference() const { return m_PrereqCivicReference; }

} // namespace GameCore::Definition
