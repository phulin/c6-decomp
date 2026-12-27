#include "FixedPointT.inl"
#include "AutoVariableString.hpp"
#include "GameCore/City/FreePowerSource.hpp"
#include "au/GameCore/City/FreePowerSourceText.cpp.h"

namespace GameCore::City {

// Linux XP2 RVA 0x28c0500
AutoVariableString FreePowerSource::toString() const {
    AutoVariableString text;
    text.reserve(0x80);
    text.sprintf("m_xAmount=%d, m_eSource=%d, m_iNumUniqueSources=%d, m_kLocation=%d,%d",
        m_xAmount.AsFloat(), m_eSource, m_iNumUniqueSources, m_kLocation.x, m_kLocation.y);
    return text;
}

} // namespace GameCore::City

// Linux XP2 RVA 0x28bfaf0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::City::FreePowerSource & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
