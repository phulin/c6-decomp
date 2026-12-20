#include "GameCore/Game/Capabilities/PlayerAllowances.hpp"

namespace GameCore::Game::Capabilities {

// Linux XP2 RVA 0x29652b0
GameCore::AllowanceTypes PlayerAllowances::Get(GameCore::PlayerTypes ePlayer) const {
    const auto index = static_cast<uint>(ePlayer);
    return index < m_aAllowances.size() ? m_aAllowances[index] : AllowanceTypes::None;
}

// Linux XP2 RVA 0x29652d0
void PlayerAllowances::Set(GameCore::PlayerTypes ePlayer, GameCore::AllowanceTypes eAllowance) {
    const auto index = static_cast<uint>(ePlayer);
    if (index < m_aAllowances.size()) m_aAllowances[index] = eAllowance;
}

// Linux XP2 RVA 0x29652f0
void PlayerAllowances::ClearTo(uint uiSize, GameCore::AllowanceTypes eAllowance) {
    m_aAllowances.assign(uiSize, eAllowance);
}

// Linux XP2 RVA 0x2965310
bool PlayerAllowances::operator==(const GameCore::Game::Capabilities::PlayerAllowances & rhs) const {
    return m_aAllowances == rhs.m_aAllowances;
}

} // namespace GameCore::Game::Capabilities
