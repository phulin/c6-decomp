#pragma once
#include "GameCore/City/ImprovementValidTerrain.hpp"
#include "AutoVariableString.hpp"
namespace GameCore::City {
inline AutoVariableString ImprovementValidTerrain::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_eTerrainType=%i, m_eImprovementType=%i", m_eTerrainType, m_eImprovementType);
    return text;
}
}
