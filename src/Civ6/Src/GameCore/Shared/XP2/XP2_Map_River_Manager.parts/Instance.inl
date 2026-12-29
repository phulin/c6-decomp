#pragma once

#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.h"

namespace GameCore::Map {

// Linux XP2 RVA 0x2d61470
inline int River::Instance::GetID() const {
    return m_iRiverID;
}

// Linux XP2 RVA 0x2d66ff0
inline GameCore::NamedRiverTypes River::Instance::GetType() const {
    return m_eRiver;
}

// Linux XP2 RVA 0x2d67010
inline const String::Basic & River::Instance::GetCustomName() const {
    return m_szCustomName;
}

// Linux XP2 RVA 0x2d67020
inline void River::Instance::SetType(GameCore::NamedRiverTypes eType) {
    m_eRiver = eType;
}

// Linux XP2 RVA 0x2d67000
inline GameCore::CivilizationTypes River::Instance::GetDiscoveringCiv() const {
    return static_cast<CivilizationTypes>(m_uiDiscoveringCivHash);
}

// Linux XP2 RVA 0x2d67030
inline void River::Instance::SetDiscoveringCiv(GameCore::CivilizationTypes eCiv) {
    m_uiDiscoveringCivHash = static_cast<uint>(eCiv);
}

// Linux XP2 RVA 0x2d67040
inline void River::Instance::SetCustomName(const String::Basic & kStr) {
    m_szCustomName = kStr;
}

// Linux XP2 RVA 0x2de9d00
inline bool River::Instance::IsFloodable() const {
    return m_eRiver != static_cast<NamedRiverTypes>(-1) && m_aFloodplainIndices.size() > 0;
}

} // namespace GameCore::Map
