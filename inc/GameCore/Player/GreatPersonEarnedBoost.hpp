#pragma once

#include "Libraries.hpp"

class AutoVariableString;

#include "GameCore/GreatPersonClassTypes.hpp"

namespace GameCore::Player {

struct GreatPersonEarnedBoost {
    GameCore::GreatPersonClassTypes m_eGreatPersonClass;
    bool m_bTechBoost;
    bool m_bOtherPlayers;
    // XP2 declaration 0x2b14a90
    AutoVariableString toString() const;
};

} // namespace GameCore::Player
