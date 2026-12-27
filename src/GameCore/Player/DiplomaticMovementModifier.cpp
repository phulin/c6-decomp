#include "AutoVariableString.hpp"
#include "GameCore/Player/DiplomaticMovementModifier.hpp"
#include "au/GameCore/Player/DiplomaticMovementModifier.cpp.h"

namespace GameCore::Player {

// Linux XP2 RVA 0x2ab8e00
AutoVariableString DiplomaticMovementModifier::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_eSource=%i, m_iTurnsActive=%i, m_iExtraMoves=%i",
        m_eSource, m_iTurnsActive, m_iExtraMoves);
    return text;
}

} // namespace GameCore::Player

// Linux XP2 RVA 0x2ab1580
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::DiplomaticMovementModifier & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
