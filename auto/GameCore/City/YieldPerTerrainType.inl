#pragma once
#include "GameCore/City/YieldPerTerrainType.hpp"
#include "AutoVariableString.hpp"
namespace GameCore::City {
inline AutoVariableString YieldPerTerrainType::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_eTerrainType=%i, m_eYieldType=%i , m_xAmount=%i",
        m_eTerrainType, m_eYieldType, m_xAmount.AsInt());
    return text;
}
}
