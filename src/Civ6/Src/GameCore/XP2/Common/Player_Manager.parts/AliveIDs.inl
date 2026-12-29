#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"

// Linux XP2 RVA 0x1fe5640
inline const GameCore::Player::IDList& GameCore::Player::Manager::GetAliveIDs() const { return m_aAlivePlayerIDs; }

// Linux XP2 RVA 0x20dfd50
inline const GameCore::Player::IDList & GameCore::Player::Manager::GetAliveBarbarianIDs() const { return m_aAliveBarbarianCivIDs; }
