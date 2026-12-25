#include "GameCore/Player/TourismIntoFavor.hpp"
#include "AutoVariableString.hpp"

namespace GameCore::Player {

// Linux XP2 RVA 0x2a81760
TourismIntoFavor::TourismIntoFavor()
    : m_iTourism(0), m_iFavor(0) {}

// Linux XP2 RVA 0x2a81c40
AutoVariableString TourismIntoFavor::toString() const {
    AutoVariableString text;
    text.reserve(0x20);
    text.sprintf("m_iTourism: %d, m_iFavor: %d", m_iTourism, m_iFavor);
    return text;
}

} // namespace GameCore::Player

// Linux XP2 RVA 0x2a7d070
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::TourismIntoFavor & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
