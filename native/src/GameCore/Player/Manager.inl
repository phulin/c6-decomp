#pragma once

#include "GameCore/Player/Manager.hpp"

namespace GameCore::Player {

// Linux XP2 RVA 0x263d5d0
inline const GameCore::Player::List & Manager::GetWasEverAliveMajors() const { return m_aWasEverAliveMajorCivs; }

// Linux XP2 RVA 0x2004210
inline const GameCore::Player::IDList & Manager::GetAliveMajorIDs() const { return m_aAliveMajorCivIDs; }

} // namespace GameCore::Player
