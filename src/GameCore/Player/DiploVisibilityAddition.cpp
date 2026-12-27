#include "AutoVariableString.hpp"
#include "GameCore/Player/DiploVisibilityAddition.hpp"
#include "au/GameCore/Player/DiploVisibilityAddition.cpp.h"

namespace GameCore::Player {

// Linux XP2 RVA 0x2ab8c60
AutoVariableString DiploVisibilityAddition::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_iAmount=%i, m_eSource=%i, m_eSourceType=%i",
        m_iAmount, m_eSource, m_eSourceType);
    return text;
}

} // namespace GameCore::Player

// Linux XP2 RVA 0x2ab1440
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::DiploVisibilityAddition & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
