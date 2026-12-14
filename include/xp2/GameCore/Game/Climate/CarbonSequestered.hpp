#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Game::Climate {

class CarbonSequestered {
public:
    // XP2 declaration 0x2975050
    // DWARF: AutoVariableString toString() const;
    xp2::Type<"AutoVariableString"> toString() const;
private:
    GameCore::PlayerTypes m_ePlayer;  // 0x0
    int m_iAmount;  // 0x4
};

} // namespace xp2::GameCore::Game::Climate
