#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_GreatWork.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2058fe0
inline int32 Building_GreatWork::GetNumSlots() const {
    return m_NumSlots;
}

// Linux XP2 RVA 0x2058ff0
inline uint32 Building_GreatWork::GetGreatWorkSlotTypeHash() const {
    return m_GreatWorkSlotTypeHash;
}

// Linux XP2 RVA 0x2059000
inline bool Building_GreatWork::IsThemingUniquePerson() const {
    return m_ThemingUniquePerson;
}

// Linux XP2 RVA 0x2059010
inline bool Building_GreatWork::IsThemingSameEras() const {
    return m_ThemingSameEras;
}

// Linux XP2 RVA 0x2059020
inline int32 Building_GreatWork::GetNonUniquePersonYield() const {
    return m_NonUniquePersonYield;
}

// Linux XP2 RVA 0x2059030
inline int32 Building_GreatWork::GetNonUniquePersonTourism() const {
    return m_NonUniquePersonTourism;
}

// Linux XP2 RVA 0x2059040
inline int32 Building_GreatWork::GetThemingYieldMultiplier() const {
    return m_ThemingYieldMultiplier;
}

// Linux XP2 RVA 0x2059050
inline int32 Building_GreatWork::GetThemingTourismMultiplier() const {
    return m_ThemingTourismMultiplier;
}

// Linux XP2 RVA 0x2869cc0
inline bool Building_GreatWork::IsThemingUniqueCivs() const {
    return m_ThemingUniqueCivs;
}

// Linux XP2 RVA 0x2869cd0
inline bool Building_GreatWork::IsThemingSameObjectType() const {
    return m_ThemingSameObjectType;
}

} // namespace GameCore::Definition
