#include "AutoVariableString.hpp"
#include "GameCore/Player/ProposedPromotion.hpp"
#include "au/GameCore/Player/ProposedPromotion.cpp.h"

namespace GameCore::Player {

// Linux XP2 RVA 0x2ba8730
AutoVariableString ProposedPromotion::toString() const {
    AutoVariableString text;
    text.reserve(0x200);
    text.sprintf("m_ePromotion = %i, m_iUnitID = %i", m_ePromotion, m_iUnitID);
    return text;
}

} // namespace GameCore::Player

// Linux XP2 RVA 0x2ba8840
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::ProposedPromotion & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
