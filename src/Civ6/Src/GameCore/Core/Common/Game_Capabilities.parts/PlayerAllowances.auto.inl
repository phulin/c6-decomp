#pragma once
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
namespace GameCore::Game::Capabilities {
inline GameCore::AllowanceTypes PlayerAllowances::Get(GameCore::PlayerTypes ePlayer) const {
    const auto index = static_cast<uint>(ePlayer);
    return index < m_aAllowances.size() ? m_aAllowances[index] : AllowanceTypes::None;
}
}
namespace GameCore::Game::Capabilities {
inline void PlayerAllowances::Set(GameCore::PlayerTypes ePlayer, GameCore::AllowanceTypes eAllowance) {
    const auto index = static_cast<uint>(ePlayer);
    if (index < m_aAllowances.size()) m_aAllowances[index] = eAllowance;
}
}
namespace GameCore::Game::Capabilities {
inline void PlayerAllowances::ClearTo(uint uiSize, GameCore::AllowanceTypes eAllowance) {
    m_aAllowances.assign(uiSize, eAllowance);
}
}
namespace GameCore::Game::Capabilities {
inline bool PlayerAllowances::operator==(const GameCore::Game::Capabilities::PlayerAllowances & rhs) const {
    return m_aAllowances == rhs.m_aAllowances;
}
}
