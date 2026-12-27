#include "AutoVariableString.hpp"
#include "GameCore/City/HappinessModifiers.hpp"
#include "au/GameCore/City/HappinessModifiers.cpp.h"

namespace GameCore::City {

// Linux XP2 RVA 0x289cdc0
AutoVariableString HappinessModifiers::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_eHappinessType=%i, m_eGreatPersonClassType=%i, m_eYieldType=%i, iYieldAmount=%i, iGreatPersondAmount=%i",
        m_eHappinessType, m_eGreatPersonClassType, m_eYieldType, iYieldAmount,
        iGreatPersonAmount);
    return text;
}

} // namespace GameCore::City

// Linux XP2 RVA 0x28993d0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::City::HappinessModifiers & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
