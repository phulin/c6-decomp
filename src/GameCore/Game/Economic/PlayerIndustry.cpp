#include "AutoVariable/ToString.inl"
#include "AutoVariableString.hpp"
#include "GameCore/Game/Economic/PlayerIndustry.hpp"

namespace GameCore::Game::Economic {

// Linux XP2 RVA 0x264cb80
PlayerIndustry::PlayerIndustry()
    : m_ePlayer(PlayerTypes::NO_PLAYER), m_eResource(ResourceTypes::NO_RESOURCE), m_bDisabled(false) {}

// Linux XP2 RVA 0x264d0c0
AutoVariableString PlayerIndustry::toString() const {
    AutoVariableString text;
    text += "m_ePlayer: ";
    text << m_ePlayer;
    text += "m_eResource: ";
    text << m_eResource;
    text += "m_bDisabled: ";
    text << m_bDisabled;
    return text;
}

} // namespace GameCore::Game::Economic

// Linux XP2 RVA 0x264bdd0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Game::Economic::PlayerIndustry & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
