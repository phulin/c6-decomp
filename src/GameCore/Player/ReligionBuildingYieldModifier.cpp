#include "GameCore/Player/ReligionBuildingYieldModifier.hpp"
#include "AutoVariableString.hpp"
#include "au/GameCore/Player/ReligionBuildingYieldModifier.cpp.h"

namespace GameCore::Player {



// Linux XP2 RVA 0x2b62850
AutoVariableString ReligionBuildingYieldModifier::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_eYield=%i , m_iMultiplier=%i, m_bFounderOnly=%i",
        m_eYield, m_iMultiplier, m_bFounderOnly);
    return text;
}

} // namespace GameCore::Player

// Linux XP2 RVA 0x2b617e0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::ReligionBuildingYieldModifier & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
