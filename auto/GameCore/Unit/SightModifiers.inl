#pragma once
#include "GameCore/Unit/SightModifiers.hpp"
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
