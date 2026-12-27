#include "GameCore/Player/ComponentIDAccess.inl"
#include "FixedPointT.inl"
#include "AutoVariableString.hpp"
#include "GameCore/City/GeneratedPowerSource.hpp"
#include "au/GameCore/City/GeneratedPowerSourceText.cpp.h"

namespace GameCore::City {

// Linux XP2 RVA 0x28c0660
AutoVariableString GeneratedPowerSource::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_xAmount=%d, m_eSource=%d, m_xSourceConsumed=%d, m_kToCity.GetPlayer()=%d, m_kToCity.GetID()=%d, m_kLocation=%d,%d",
        m_xAmount.AsFloat(), m_eSource, m_xSourceConsumed.AsFloat(), m_kToCity.GetPlayer(),
        m_kToCity.GetID(), m_kLocation.x, m_kLocation.y);
    return text;
}

} // namespace GameCore::City

// Linux XP2 RVA 0x28bfbe0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::City::GeneratedPowerSource & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
