#include "AutoVariableString.hpp"
#include "GameCore/Unit/SightModifiers.hpp"

namespace GameCore::Unit {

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

// Linux XP2 RVA 0x2c2cb60
AutoVariableString SightModifiers::toString() const {
    AutoVariableString text;
    text.reserve(0x40);
    text.sprintf("m_iSightRange: %i, m_eCanSeeHiddenType: %i", m_iSightRange, m_eCanSeeHiddenType);
    return text;
}

} // namespace GameCore::Unit

// Linux XP2 RVA 0x2c29cb0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Unit::SightModifiers & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
