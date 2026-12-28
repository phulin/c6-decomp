#pragma once
#include "GameCore/City/TerrainClassYieldImprovementModifiers.hpp"
#include "AutoVariableString.hpp"
namespace GameCore::City {
inline AutoVariableString TerrainClassYieldImprovementModifiers::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_eImprovementType=%i, m_eYieldType=%i, m_iAmount=%i",
        m_eImprovementType, m_eYieldType, m_iAmount);
    return text;
}
}
