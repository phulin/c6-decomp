#include "GameCore/Player/BuildingFavor.hpp"
#include "AutoVariableString.hpp"
#include "au/GameCore/Player/BuildingFavor.cpp.h"

namespace GameCore::Player {



// Linux XP2 RVA 0x2a81d60
AutoVariableString BuildingFavor::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_eBuilding: %i, m_iFavorPerTurn: %i", m_eBuilding, m_iFavorPerTurn);
    return text;
}

} // namespace GameCore::Player

// Linux XP2 RVA 0x2a7d160
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::BuildingFavor & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
