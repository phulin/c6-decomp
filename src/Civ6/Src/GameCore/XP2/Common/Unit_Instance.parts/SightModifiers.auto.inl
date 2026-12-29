#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/SightModifiers.hpp"
namespace GameCore::Unit {
inline void SightModifiers::SetSightRange(int iSightRange) {
    m_iSightRange = iSightRange;
}
}
namespace GameCore::Unit {
inline HiddenVisibilityTypes SightModifiers::GetSeeHiddenType() const {
    return m_eCanSeeHiddenType;
}
}
namespace GameCore::Unit {
inline void SightModifiers::SetSeeHiddenType(HiddenVisibilityTypes eType) {
    m_eCanSeeHiddenType = eType;
}
}
namespace GameCore::Unit {
inline void SightModifiers::Reset() {
    m_iSightRange = 0;
    m_eCanSeeHiddenType = HiddenVisibilityTypes::NO_HIDDEN_VISIBILITY;
}
}
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
namespace GameCore::Unit {
inline AutoVariableString SightModifiers::toString() const {
    AutoVariableString text;
    text.reserve(0x40);
    text.sprintf("m_iSightRange: %i, m_eCanSeeHiddenType: %i", m_iSightRange, m_eCanSeeHiddenType);
    return text;
}
}
