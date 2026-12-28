#pragma once
#include "GameCore/City/DynamicAdjacencyBonus.hpp"
#include "AutoVariableString.hpp"
namespace GameCore::City {
inline AutoVariableString DynamicAdjacencyBonus::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_eDistrict=%i, m_eTerrainType=%i, m_eFeatureType=%i , m_bAdjacentDistrict=%i, m_eYield=%i , m_iTilesRequired=%i , m_iAmount=%i",
        m_eDistrict, m_eTerrainType, m_eFeatureType, m_bAdjacentDistrict, m_eYield,
        m_iTilesRequired, m_iAmount);
    return text;
}
}
