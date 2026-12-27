#include "AutoVariableString.hpp"
#include "GameCore/Player/GreatPersonEarnedBoost.hpp"
#include "au/GameCore/Player/GreatPersonEarnedBoost.cpp.h"

namespace GameCore::Player {

// Linux XP2 RVA 0x2b14a90
AutoVariableString GreatPersonEarnedBoost::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_eGreatPersonClass=%i, m_bTechBoost=%i, m_bOtherPlayers=%i",
        m_eGreatPersonClass, m_bTechBoost, m_bOtherPlayers);
    return text;
}

} // namespace GameCore::Player

// Linux XP2 RVA 0x2b138d0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::GreatPersonEarnedBoost & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
