#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"

namespace GameCore::Player {

// Linux XP2 RVA 0x263d5d0
inline const GameCore::Player::List & Manager::GetWasEverAliveMajors() const { return m_aWasEverAliveMajorCivs.players; }

// Linux XP2 RVA 0x2004210
inline const GameCore::Player::IDList & Manager::GetAliveMajorIDs() const { return m_aAliveMajorCivIDs; }

// Linux XP2 RVA 0x2005000
inline bool Manager::IsValidRange(PlayerTypes ePlayer) const {
    return static_cast<uint>(ePlayer) < static_cast<uint>(PlayerTypes::MAX_PLAYER_ID);
}

// Linux XP2 RVA 0x206d900
inline const GameCore::Player::List & Manager::GetAlive() const { return m_aAlivePlayers.players; }

// Linux XP2 RVA 0x206deb0
inline const GameCore::Player::List & Manager::GetAliveMajors() const {
    return m_aAliveMajorCivs.players;
}

// Linux XP2 RVA 0x24273f0
inline const GameCore::Player::List & Manager::GetWasEverAlive() const { return m_aWasEverAlivePlayers.players; }

// Linux XP2 RVA 0x20a0d40
inline const GameCore::Player::List & Manager::GetAliveMinors() const { return m_aAliveMinorCivs.players; }

// Linux XP2 RVA 0x28205f0
inline const GameCore::Player::IDList & Manager::GetAliveFreeCityIDs() const { return m_aAliveFreeCityCivIDs; }

} // namespace GameCore::Player
