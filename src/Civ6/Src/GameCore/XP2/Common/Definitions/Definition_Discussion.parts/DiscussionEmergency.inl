#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Discussion.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2038dd0
inline const GameCore::Definition::EmergencyAlliance * Discussion::GetEmergencyReference() const { return m_EmergencyReference; }

} // namespace GameCore::Definition
