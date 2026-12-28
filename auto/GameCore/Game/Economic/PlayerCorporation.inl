#pragma once
#include "GameCore/Game/Economic/PlayerCorporation.hpp"
namespace GameCore::Game::Economic {
inline PlayerCorporation::PlayerCorporation()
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
}
