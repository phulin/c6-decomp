#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Player {

class GreatPersonEarnedBoost {
public:
    // XP2 declaration 0x2b14a90
    // DWARF: AutoVariableString toString() const;
    xp2::Type<"AutoVariableString"> toString() const;
private:
    GameCore::GreatPersonClassTypes m_eGreatPersonClass;  // 0x0
    bool m_bTechBoost;  // 0x4
    bool m_bOtherPlayers;  // 0x5
};

} // namespace xp2::GameCore::Player
