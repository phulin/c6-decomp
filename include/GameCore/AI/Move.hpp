#pragma once

#include "XP2/Types.hpp"

namespace GameCore::AI {

class Move {
public:
    GameCore::AI::MoveType GetType() const;
    Move() noexcept;
    bool operator<(const GameCore::AI::Move & other) const;
private:
    friend class MoveList;
    GameCore::AI::MoveType m_move;  // 0x0
    int m_priority;  // 0x4
};

} // namespace GameCore::AI
