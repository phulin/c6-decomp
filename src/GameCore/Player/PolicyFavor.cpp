#include "GameCore/Player/PolicyFavor.hpp"
#include "AutoVariableString.hpp"

namespace GameCore::Player {

// Linux XP2 RVA 0x2a81880
PolicyFavor::PolicyFavor()
    : m_ePolicy(PolicyTypes(-1)), m_iFavorPerTurn(0) {}

// Linux XP2 RVA 0x2a81d00
AutoVariableString PolicyFavor::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_ePolicy: %i, m_iFavorPerTurn: %i", m_ePolicy, m_iFavorPerTurn);
    return text;
}

} // namespace GameCore::Player

// Linux XP2 RVA 0x2a7d110
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::PolicyFavor & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
