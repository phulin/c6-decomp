#pragma once

#include "GameCore/Definition/Discussion.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2038dd0
inline const GameCore::Definition::EmergencyAlliance * Discussion::GetEmergencyReference() const { return m_EmergencyReference; }

} // namespace GameCore::Definition
