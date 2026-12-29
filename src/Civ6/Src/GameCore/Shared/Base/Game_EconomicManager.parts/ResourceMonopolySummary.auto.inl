#pragma once
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
namespace GameCore::Game::Economic {
inline ResourceMonopolySummary::ResourceMonopolySummary()
    : m_ePlayer(PlayerTypes::NO_PLAYER), m_iResourceAmount(0) {}
}
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
namespace GameCore::Game::Economic {
inline AutoVariableString ResourceMonopolySummary::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_ePlayer=%i, m_iResourceAmount=%i", m_ePlayer, m_iResourceAmount);
    return text;
}
}
