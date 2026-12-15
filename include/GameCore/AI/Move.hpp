#pragma once

#include "XP2/Types.hpp"

namespace Serialization {
OStream& operator<<(OStream&, const GameCore::AI::Move&);
IStream& operator>>(IStream&, GameCore::AI::Move&);
} // namespace Serialization

namespace GameCore::AI {

class Move {
    friend Serialization::OStream& Serialization::operator<<(Serialization::OStream&, const Move&);
    friend Serialization::IStream& Serialization::operator>>(Serialization::IStream&, Move&);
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
