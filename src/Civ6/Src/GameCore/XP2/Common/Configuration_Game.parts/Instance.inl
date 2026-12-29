#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"

namespace GameCore::Configuration::Game {

// Linux XP2 RVA 0x29fbd20
inline GameCore::Configuration::Player::Instance& Instance::EditPlayerConfiguration(uint playerIndex) {
    return m_aPlayerConfigurations[playerIndex];
}

// Linux XP2 RVA 0x2003e70
inline const PlayerIDList& Instance::GetParticipantsIDs() const {
    return m_aParticipantIDs;
}

} // namespace GameCore::Configuration::Game
