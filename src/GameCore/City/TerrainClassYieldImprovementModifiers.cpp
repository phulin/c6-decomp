#include "AutoVariableString.hpp"
#include "GameCore/City/TerrainClassYieldImprovementModifiers.hpp"
#include "au/GameCore/City/TerrainClassYieldImprovementModifiers.cpp.h"

namespace GameCore::City {

// Linux XP2 RVA 0x289cee0
AutoVariableString TerrainClassYieldImprovementModifiers::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_eImprovementType=%i, m_eYieldType=%i, m_iAmount=%i",
        m_eImprovementType, m_eYieldType, m_iAmount);
    return text;
}

} // namespace GameCore::City

// Linux XP2 RVA 0x28994c0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::City::TerrainClassYieldImprovementModifiers & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
