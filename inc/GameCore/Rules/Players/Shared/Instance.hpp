#pragma once

#include "Libraries.hpp"

#include "GameCore/PlayerTypes.hpp"

namespace GameCore::Rules::Players::Shared {

class Instance {
public:
    // XP2 declaration 0x26ae6b0
    Instance() = default;
    // XP2 declaration 0x26ae6c0
    bool AreOnSameTeam(GameCore::PlayerTypes ePlayer1, GameCore::PlayerTypes ePlayer2);
    // XP2 declaration 0x26ae740
    const char * GetAgendaName(const char * szAgendaModifierID);
};

} // namespace GameCore::Rules::Players::Shared
