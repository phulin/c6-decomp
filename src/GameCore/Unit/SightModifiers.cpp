#include "AutoVariableString.hpp"
#include "GameCore/Unit/SightModifiers.hpp"
#include "au/GameCore/Unit/SightModifiers.cpp.h"

namespace GameCore::Unit {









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
