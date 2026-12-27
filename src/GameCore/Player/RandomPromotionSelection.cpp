#include "AutoVariableString.hpp"
#include "GameCore/Player/RandomPromotionSelection.hpp"
#include "au/GameCore/Player/RandomPromotionSelection.cpp.h"

namespace GameCore::Player {

// Linux XP2 RVA 0x2ba86d0
AutoVariableString RandomPromotionSelection::toString() const {
    AutoVariableString text;
    text.reserve(0x200);
    text.sprintf("m_ePromotion = %i, m_iTimesSelected = %i", m_ePromotion, m_iTimesSelected);
    return text;
}

} // namespace GameCore::Player

// Linux XP2 RVA 0x2ba87f0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::RandomPromotionSelection & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
