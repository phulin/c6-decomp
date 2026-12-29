#pragma once
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
namespace GameCore {
inline AutoVariableString City::TerrainModifiers::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_eTerrainType=%i, m_eAdjacentImprovementType=%i, m_eYieldType=%i, m_eYieldType=%i, iYieldAmount=%i",
        m_eTerrainType, m_eAdjacentImprovementType, m_eYieldType, iYieldAmount);
    return text;
}
}
