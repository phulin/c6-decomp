#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Player {

class Scoring {
public:
    // XP2 declaration 0x2b7bf00
    ~Scoring();
private:
    xp2::Type<"const int"> GAME_PLAYER_SCORE;
    const GameCore::Player::Instance * m_pPlayer;  // 0x0
    int m_iLastTurnCalculated;  // 0x8
    int m_iCachedScore;  // 0xc
};

} // namespace xp2::GameCore::Player
