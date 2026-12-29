#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_WMD.h"

// Linux XP2 RVA 0x28e0de0
inline bool GameCore::Definition::WMD::IsAffectPopulation() const {
    return m_AffectPopulation;
}

// Linux XP2 RVA 0x28e0df0
inline bool GameCore::Definition::WMD::IsAffectBuildings() const {
    return m_AffectBuildings;
}

// Linux XP2 RVA 0x28e0e00
inline bool GameCore::Definition::WMD::IsAffectImprovements() const {
    return m_AffectImprovements;
}

// Linux XP2 RVA 0x28e0e10
inline bool GameCore::Definition::WMD::IsAffectRoutes() const {
    return m_AffectRoutes;
}

// Linux XP2 RVA 0x28e0e20
inline bool GameCore::Definition::WMD::IsAffectUnits() const {
    return m_AffectUnits;
}

// Linux XP2 RVA 0x28e0e90
inline int32 GameCore::Definition::WMD::GetFalloutDuration() const {
    return m_FalloutDuration;
}
