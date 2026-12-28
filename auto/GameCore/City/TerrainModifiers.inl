#pragma once
#include "GameCore/City/TerrainModifiers.hpp"
#include "AutoVariableString.hpp"
namespace GameCore {
inline AutoVariableString City::TerrainModifiers::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_eTerrainType=%i, m_eAdjacentImprovementType=%i, m_eYieldType=%i, m_eYieldType=%i, iYieldAmount=%i",
        m_eTerrainType, m_eAdjacentImprovementType, m_eYieldType, iYieldAmount);
    return text;
}
}
