#include "GameCore/Player/CityWithSources.hpp"
#include "AutoVariableString.hpp"

namespace GameCore::Player {

// Linux XP2 RVA 0x2af4de0
CityWithSources::CityWithSources()
    : m_ePlayer(PlayerTypes(-1)), m_uiID(0), m_iExpireTurn(0) {}

// Linux XP2 RVA 0x2af5400
AutoVariableString CityWithSources::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_ePlayer=%i, m_uiID=%i, m_iExpireTurn=%i", m_ePlayer, m_uiID, m_iExpireTurn);
    return text;
}

} // namespace GameCore::Player

// Linux XP2 RVA 0x2af3d90
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::CityWithSources & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
