#pragma once

#include "GameCore/Player/Manager.hpp"

// Linux XP2 RVA 0x1fe5640
inline const GameCore::Player::IDList& GameCore::Player::Manager::GetAliveIDs() const { return m_aAlivePlayerIDs; }
