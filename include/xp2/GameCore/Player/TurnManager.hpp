#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Player {

class TurnManager {
public:
    // XP2 declaration 0x2ba0b20
    ~TurnManager();
private:
    GameCore::Player::Instance * m_pPlayer;  // 0x0
};

} // namespace xp2::GameCore::Player
