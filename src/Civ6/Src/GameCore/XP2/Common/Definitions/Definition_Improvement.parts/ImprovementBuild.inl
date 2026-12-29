#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x1fe2620
inline const GameCore::Definition::Technology * Improvement::GetPrereqTechReference() const { return m_PrereqTechReference; }

// Linux XP2 RVA 0x1fe2630
inline const GameCore::Definition::Civic * Improvement::GetPrereqCivicReference() const { return m_PrereqCivicReference; }

// Linux XP2 RVA 0x21d5ea0
inline const Improvement_ValidBuildUnitReferenceCollection & Improvement::GetValidBuildUnits() const {
    return m_ValidBuildUnits;
}

// Linux XP2 RVA 0x21d5ef0
inline int32 Improvement::GetTilesRequired() const {
    return m_TilesRequired;
}

// Linux XP2 RVA 0x26b11a0
inline int32 Improvement::GetAirSlots() const {
    return m_AirSlots;
}

} // namespace GameCore::Definition
