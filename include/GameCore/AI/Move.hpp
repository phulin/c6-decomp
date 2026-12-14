#pragma once

#include "XP2/Types.hpp"

namespace GameCore::AI {

class Move {
public:
    // XP2 declaration 0x213c9f0
    GameCore::AI::MoveType GetType() const;
    // XP2 declaration 0x215af10
    Move();
    // XP2 declaration 0x215b5f0
    bool operator<(const GameCore::AI::Move & other) const;
private:
    GameCore::AI::MoveType m_move;  // 0x0
    int m_priority;  // 0x4
};

} // namespace GameCore::AI
