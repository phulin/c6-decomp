#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Boost.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x1fccd20
inline const Technology * Boost::GetBoostingTechReference() const {
    return m_BoostingTechReference;
}

// Linux XP2 RVA 0x1fccb90
inline const BoostName * Boost::GetBoostReference() const {
    return m_BoostReference;
}

// Linux XP2 RVA 0x1fccc50
inline const Building * Boost::GetBuildingReference() const {
    return m_BuildingReference;
}

// Linux XP2 RVA 0x1fccdc0
inline const Civic * Boost::GetCivicReference() const {
    return m_CivicReference;
}

// Linux XP2 RVA 0x1fccce0
inline const District * Boost::GetDistrictReference() const {
    return m_DistrictReference;
}

// Linux XP2 RVA 0x1fccd00
inline const Improvement * Boost::GetImprovementReference() const {
    return m_ImprovementReference;
}

// Linux XP2 RVA 0x1fccd40
inline const Technology * Boost::GetTechnologyReference() const {
    return m_TechnologyReference;
}

// Linux XP2 RVA 0x1fccca0
inline const Unit * Boost::GetUnit1Reference() const {
    return m_Unit1Reference;
}

// Linux XP2 RVA 0x1fcccc0
inline const Unit * Boost::GetUnit2Reference() const {
    return m_Unit2Reference;
}

} // namespace GameCore::Definition
