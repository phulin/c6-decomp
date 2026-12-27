#pragma once
#include "GameCore/Game/Economic/PlayerIndustry.hpp"
#include "AutoVariable/ToString.inl"
#include "AutoVariableString.hpp"
namespace GameCore::Game::Economic {
inline PlayerIndustry::PlayerIndustry()
    : m_ePlayer(PlayerTypes::NO_PLAYER), m_eResource(ResourceTypes::NO_RESOURCE), m_bDisabled(false) {}
}
namespace GameCore::Game::Economic {
inline AutoVariableString PlayerIndustry::toString() const {
    AutoVariableString text;
    text += "m_ePlayer: ";
    text << m_ePlayer;
    text += "m_eResource: ";
    text << m_eResource;
    text += "m_bDisabled: ";
    text << m_bDisabled;
    return text;
}
}
