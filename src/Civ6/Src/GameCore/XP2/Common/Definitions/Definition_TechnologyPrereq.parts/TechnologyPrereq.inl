#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TechnologyPrereq.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x252ad50
inline const GameCore::Definition::Technology * TechnologyPrereq::GetPrereqTechReference() const { return m_PrereqTechReference; }

} // namespace GameCore::Definition
