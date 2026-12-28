#pragma once
#include "GameCore/City/BuildingYieldModifier.hpp"
#include "AutoVariableString.hpp"
namespace GameCore::City {
inline AutoVariableString BuildingYieldModifier::toString() const {
    AutoVariableString text;
    text.reserve(0x20);
    text.sprintf("m_eBuilding=%i, m_eYield=%i, m_iModifier=%i", m_eBuilding, m_eYield, m_iModifier);
    return text;
}
}
