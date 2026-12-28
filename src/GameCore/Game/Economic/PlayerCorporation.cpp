#include "AutoVariable/ToString.inl"
#include "AutoVariableString.hpp"
#include "GameCore/Game/Economic/PlayerCorporation.hpp"
#include "au/GameCore/Game/Economic/PlayerCorporation.cpp.h"


namespace GameCore::Game::Economic {





} // namespace GameCore::Game::Economic

// Linux XP2 RVA 0x264be20
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Game::Economic::PlayerCorporation & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

namespace GameCore::Game::Economic {

PlayerCorporation::PlayerCorporation()
    : m_ePlayer(GameCore::PlayerTypes::NO_PLAYER),
      m_eResource(GameCore::ResourceTypes::NO_RESOURCE),
      m_bDisabled(false),
      m_kLocation(),
      m_sName(String::Base<String::UTF8>::EmptyString) {}
}
#include "AutoVariable/ToString.inl"
#include "AutoVariableString.hpp"
namespace GameCore::Game::Economic {
inline AutoVariableString PlayerCorporation::toString() const {
    AutoVariableString text;
    text += "m_ePlayer: ";
    text << m_ePlayer;
    text += "m_eResource: ";
    text << m_eResource;
    text += "m_bDisabled: ";
    text << m_bDisabled;
    text += "m_kLocation: ";
    text << m_kLocation;
    text += "m_sName: ";
    text += m_sName.c_str();
    return text;
}

} // namespace GameCore::Game::Economic
