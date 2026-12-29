#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Rules::Players::Shared {

class Instance {
public:
    // XP2 declaration 0x26ae6b0
    Instance();
    // XP2 declaration 0x26ae6c0
    bool AreOnSameTeam(GameCore::PlayerTypes ePlayer1, GameCore::PlayerTypes ePlayer2);
    // XP2 declaration 0x26ae740
    const char * GetAgendaName(const char * szAgendaModifierID);
};

} // namespace GameCore::Rules::Players::Shared
