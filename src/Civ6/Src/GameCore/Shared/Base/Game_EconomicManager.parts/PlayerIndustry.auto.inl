#pragma once
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "Reconstruction/src/AutoVariable/ToString.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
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
