#include "AutoVariableString.hpp"
#include "GameCore/City/BuildingYieldModifier.hpp"
#include "au/GameCore/City/BuildingYieldModifier.cpp.h"

namespace GameCore::City {

// Linux XP2 RVA 0x2863320
AutoVariableString BuildingYieldModifier::toString() const {
    AutoVariableString text;
    text.reserve(0x20);
    text.sprintf("m_eBuilding=%i, m_eYield=%i, m_iModifier=%i", m_eBuilding, m_eYield, m_iModifier);
    return text;
}

} // namespace GameCore::City

// Linux XP2 RVA 0x2868800
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::City::BuildingYieldModifier & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
