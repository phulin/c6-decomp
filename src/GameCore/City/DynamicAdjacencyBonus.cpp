#include "AutoVariableString.hpp"
#include "GameCore/City/DynamicAdjacencyBonus.hpp"
#include "au/GameCore/City/DynamicAdjacencyBonus.cpp.h"

namespace GameCore::City {

// Linux XP2 RVA 0x289ccd0
AutoVariableString DynamicAdjacencyBonus::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_eDistrict=%i, m_eTerrainType=%i, m_eFeatureType=%i , m_bAdjacentDistrict=%i, m_eYield=%i , m_iTilesRequired=%i , m_iAmount=%i",
        m_eDistrict, m_eTerrainType, m_eFeatureType, m_bAdjacentDistrict, m_eYield,
        m_iTilesRequired, m_iAmount);
    return text;
}

} // namespace GameCore::City

// Linux XP2 RVA 0x2899330
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::City::DynamicAdjacencyBonus & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
