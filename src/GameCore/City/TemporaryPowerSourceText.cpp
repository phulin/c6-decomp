#include "GameCore/Player/ComponentIDAccess.inl"
#include "FixedPointT.inl"
#include "AutoVariableString.hpp"
#include "GameCore/City/TemporaryPowerSource.hpp"
#include "au/GameCore/City/TemporaryPowerSourceText.cpp.h"

namespace GameCore::City {

// Linux XP2 RVA 0x28c0570
AutoVariableString TemporaryPowerSource::toString() const {
    AutoVariableString text;
    text.reserve(0x80);
    text.sprintf("m_xAmount=%d, m_eSource=%d, m_kFromCity.GetPlayer()=%d, m_kFromCity.GetID()=%d",
        m_xAmount.AsFloat(), m_eSource, m_kFromCity.GetPlayer(), m_kFromCity.GetID());
    return text;
}

} // namespace GameCore::City

// Linux XP2 RVA 0x28bfb40
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::City::TemporaryPowerSource & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
