#pragma once

#include "Libraries.hpp"

namespace GameCore::AI { class MoveList; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "GameCore/AI/MoveType.hpp"

namespace GameCore::AI { class Move; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::AI::Move &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::AI::Move &);
}

namespace GameCore::AI {

class Move {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::AI::Move &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::AI::Move &);
    friend class MoveList;
    GameCore::AI::MoveType m_move;
    int m_priority;
public:
    // XP2 declaration 0x215af10
    Move();
    Move(GameCore::AI::MoveType, int);
    void Reset();
    // XP2 declaration 0x213c9f0
    GameCore::AI::MoveType GetType() const;
    // XP2 declaration 0x215b5f0
    bool operator<(const GameCore::AI::Move & other) const;
};

} // namespace GameCore::AI
