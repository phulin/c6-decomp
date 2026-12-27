#include "AutoVariableString.hpp"
#include "GameCore/City/ImprovementValidTerrain.hpp"
#include "au/GameCore/City/ImprovementValidTerrain.cpp.h"

namespace GameCore::City {

// Linux XP2 RVA 0x289ce80
AutoVariableString ImprovementValidTerrain::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_eTerrainType=%i, m_eImprovementType=%i", m_eTerrainType, m_eImprovementType);
    return text;
}

} // namespace GameCore::City

// Linux XP2 RVA 0x2899470
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::City::ImprovementValidTerrain & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
