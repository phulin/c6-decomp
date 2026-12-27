#include "AutoVariableString.hpp"
#include "GameCore/Player/HeroClaimData.hpp"
#include "au/GameCore/Player/HeroClaimData.cpp.h"

namespace GameCore::Player {



// Linux XP2 RVA 0x269df60
AutoVariableString HeroClaimData::toString() const {
    AutoVariableString text;
    text.reserve(0x200);
    text.sprintf("m_eHeroClass = %i, m_eClaimEra = %i, m_iClaimTurn = %i",
        m_eHeroClass, m_eClaimEra, m_iClaimTurn);
    return text;
}

} // namespace GameCore::Player

// Linux XP2 RVA 0x269e010
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::HeroClaimData & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
