#pragma once

#include "AutoVariableString.hpp"
#include "XP2/Types.hpp"

namespace GameCore::Player {

class GreatPersonEarnedBoost {
public:
    // XP2 declaration 0x2b14a90
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
private:
    GameCore::GreatPersonClassTypes m_eGreatPersonClass;  // 0x0
    bool m_bTechBoost;  // 0x4
    bool m_bOtherPlayers;  // 0x5
};

} // namespace GameCore::Player
