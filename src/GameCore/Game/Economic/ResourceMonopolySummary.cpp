#include "AutoVariableString.hpp"
#include "GameCore/Game/Economic/ResourceMonopolySummary.hpp"

namespace GameCore::Game::Economic {

// Linux XP2 RVA 0x264f800
ResourceMonopolySummary::ResourceMonopolySummary()
    : m_ePlayer(PlayerTypes::NO_PLAYER), m_iResourceAmount(0) {}

// Linux XP2 RVA 0x264d060
AutoVariableString ResourceMonopolySummary::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_ePlayer=%i, m_iResourceAmount=%i", m_ePlayer, m_iResourceAmount);
    return text;
}

} // namespace GameCore::Game::Economic

// Linux XP2 RVA 0x264bd80
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Game::Economic::ResourceMonopolySummary & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
