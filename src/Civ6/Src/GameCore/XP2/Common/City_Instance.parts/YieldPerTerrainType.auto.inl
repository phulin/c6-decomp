#pragma once
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
namespace GameCore::City {
inline AutoVariableString YieldPerTerrainType::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_eTerrainType=%i, m_eYieldType=%i , m_xAmount=%i",
        m_eTerrainType, m_eYieldType, m_xAmount.AsInt());
    return text;
}
}
