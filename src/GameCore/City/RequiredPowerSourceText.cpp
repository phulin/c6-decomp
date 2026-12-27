#include "FixedPointT.inl"
#include "AutoVariableString.hpp"
#include "GameCore/City/RequiredPowerSource.hpp"
#include "au/GameCore/City/RequiredPowerSourceText.cpp.h"

namespace GameCore::City {

// Linux XP2 RVA 0x28c0600
AutoVariableString RequiredPowerSource::toString() const {
    AutoVariableString text;
    text.reserve(0x80);
    text.sprintf("m_xAmount=%d, m_eBuildingSource=%d, m_eProjectSource=%d",
        m_xAmount.AsFloat(), m_eBuildingSource, m_eProjectSource);
    return text;
}

} // namespace GameCore::City

// Linux XP2 RVA 0x28bfb90
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::City::RequiredPowerSource & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
