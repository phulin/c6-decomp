#include "GameCore/Player/CultureBombTrigger.hpp"
#include "AutoVariableString.hpp"
#include "au/GameCore/Player/CultureBombTrigger.cpp.h"

namespace GameCore::Player {



// Linux XP2 RVA 0x2a81b80
AutoVariableString CultureBombTrigger::toString() const {
    AutoVariableString text;
    text.reserve(0x20);
    text.sprintf("Building: %d, District: %d, Improvement: %d, CapturesOwnedTerritory: %d",
        m_eBuilding, m_eDistrict, m_eImprovement, m_bCapturesOwnedTerritory);
    return text;
}

} // namespace GameCore::Player

// Linux XP2 RVA 0x2a7cfd0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::CultureBombTrigger & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
