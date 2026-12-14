#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Game {

class GrievanceLogItem {
public:
    // XP2 declaration 0x2988a30
    // DWARF: AutoVariableString toString() const;
    xp2::Type<"AutoVariableString"> toString() const;
    // XP2 declaration 0x298a660
    ~GrievanceLogItem();
private:
    GameCore::PlayerTypes m_eTarget;  // 0x0
    GameCore::PlayerTypes m_eInitiator;  // 0x4
    int m_iGameTurn;  // 0x8
    int m_iAmount;  // 0xc
    String::Basic m_szDescriptionKey;  // 0x10
    String::Basic m_szDescArgKey;  // 0x18
};

} // namespace xp2::GameCore::Game
