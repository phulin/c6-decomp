#include "GameCore/Unit/SightModifiers.hpp"

namespace GameCore::Unit {

// Linux XP2 RVA 0x20e1c00
int SightModifiers::GetSightRange() const {
    return m_iSightRange;
}

// Linux XP2 RVA 0x2c2c100
void SightModifiers::SetSightRange(int iSightRange) {
    m_iSightRange = iSightRange;
}

// Linux XP2 RVA 0x2c2c550
HiddenVisibilityTypes SightModifiers::GetSeeHiddenType() const {
    return m_eCanSeeHiddenType;
}

// Linux XP2 RVA 0x2c2c560
void SightModifiers::SetSeeHiddenType(HiddenVisibilityTypes eType) {
    m_eCanSeeHiddenType = eType;
}

// Linux XP2 RVA 0x2c2c0a0
void SightModifiers::Reset() {
    m_iSightRange = 0;
    m_eCanSeeHiddenType = HiddenVisibilityTypes::NO_HIDDEN_VISIBILITY;
}

} // namespace GameCore::Unit
