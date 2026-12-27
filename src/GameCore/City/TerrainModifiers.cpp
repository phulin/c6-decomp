#include "AutoVariableString.hpp"
#include "GameCore/City/TerrainModifiers.hpp"
#include "au/GameCore/City/TerrainModifiers.cpp.h"

// Linux XP2 RVA 0x2899420
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::City::TerrainModifiers & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

namespace GameCore {

// Linux XP2 RVA 0x289ce20
AutoVariableString City::TerrainModifiers::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_eTerrainType=%i, m_eAdjacentImprovementType=%i, m_eYieldType=%i, m_eYieldType=%i, iYieldAmount=%i",
        m_eTerrainType, m_eAdjacentImprovementType, m_eYieldType, iYieldAmount);
    return text;
}

} // namespace GameCore
