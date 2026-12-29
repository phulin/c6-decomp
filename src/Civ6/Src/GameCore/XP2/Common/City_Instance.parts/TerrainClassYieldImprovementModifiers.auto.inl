#pragma once
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
namespace GameCore::City {
inline AutoVariableString TerrainClassYieldImprovementModifiers::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_eImprovementType=%i, m_eYieldType=%i, m_iAmount=%i",
        m_eImprovementType, m_eYieldType, m_iAmount);
    return text;
}
}
