#pragma once
#include "GameCore/Game/Economic/ResourceMonopolySummary.hpp"
namespace GameCore::Game::Economic {
inline ResourceMonopolySummary::ResourceMonopolySummary()
    : m_ePlayer(PlayerTypes::NO_PLAYER), m_iResourceAmount(0) {}
}
#include "AutoVariableString.hpp"
namespace GameCore::Game::Economic {
inline AutoVariableString ResourceMonopolySummary::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_ePlayer=%i, m_iResourceAmount=%i", m_ePlayer, m_iResourceAmount);
    return text;
}
}
