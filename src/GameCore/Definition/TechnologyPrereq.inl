#pragma once

#include "GameCore/Definition/TechnologyPrereq.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x252ad50
inline const GameCore::Definition::Technology * TechnologyPrereq::GetPrereqTechReference() const { return m_PrereqTechReference; }

} // namespace GameCore::Definition
