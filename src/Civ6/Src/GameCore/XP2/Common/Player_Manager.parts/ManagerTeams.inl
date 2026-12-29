#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"

// Linux XP2 RVA 0x24274a0
inline const GameCore::Player::TeamMap & GameCore::Player::Manager::GetTeamPlayersMap() const { return m_aTeamPlayersMap; }
