#include "AutoVariableString.hpp"
#include "GameCore/Player/DiploActionPrereqOverride.hpp"
#include "au/GameCore/Player/DiploActionPrereqOverride.cpp.h"

namespace GameCore::Player {

// Linux XP2 RVA 0x2ab8ec0
AutoVariableString DiploActionPrereqOverride::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_eWarType=%i, m_eCivicType=%i, m_eTechType=%i",
        m_eDiploAction, m_eCivicType, m_eTechType);
    return text;
}

} // namespace GameCore::Player

// Linux XP2 RVA 0x2ab1620
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::DiploActionPrereqOverride & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
