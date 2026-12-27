#include "AutoVariableString.hpp"
#include "GameCore/Player/AdditionalPillaging.hpp"
#include "au/GameCore/Player/AdditionalPillaging.cpp.h"

namespace GameCore::Player {

// Linux XP2 RVA 0x2b35af0
AutoVariableString AdditionalPillaging::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_ePlunderType: %i, m_eImprovementType: %i, m_eDistrictType: %i, m_iAmount: %i",
        m_ePlunderType, m_eImprovementType, m_eDistrictType, m_iAmount);
    return text;
}

} // namespace GameCore::Player

// Linux XP2 RVA 0x2b32ed0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::AdditionalPillaging & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
