#pragma once

#include "GameCore/Player/Manager.hpp"

// Linux XP2 RVA 0x24274a0
inline const GameCore::Player::TeamMap & GameCore::Player::Manager::GetTeamPlayersMap() const { return m_aTeamPlayersMap; }
