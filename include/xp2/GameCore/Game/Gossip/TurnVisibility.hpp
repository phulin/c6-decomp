#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Game::Gossip {

class TurnVisibility {
public:
    // XP2 declaration 0x29b38b0
    // DWARF: AutoVariableString toString() const;
    xp2::Type<"AutoVariableString"> toString() const;
private:
    unsigned short m_iTurn;  // 0x0
    char m_cViewingPlayer;  // 0x2
    char m_cViewedPlayer;  // 0x3
    char m_cVisibility;  // 0x4
    char m_cSource;  // 0x5
    int m_iSourceNameIndex;  // 0x8
};

} // namespace xp2::GameCore::Game::Gossip
