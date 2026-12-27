#include "AutoVariableString.hpp"
#include "GameCore/Player/BasePromotion.hpp"
#include "au/GameCore/Player/BasePromotion.cpp.h"

namespace GameCore::Player {

// Linux XP2 RVA 0x2ba8790
AutoVariableString BasePromotion::toString() const {
    AutoVariableString text;
    text.reserve(0x200);
    text.sprintf("m_eUnit = %i, m_ePromotion = %i, m_iCount = %i", m_eUnit, m_ePromotion, m_iCount);
    return text;
}

} // namespace GameCore::Player

// Linux XP2 RVA 0x2ba8890
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::BasePromotion & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
