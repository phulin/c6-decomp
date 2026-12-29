#pragma once
#include "Civ6/Src/GameCore/XP2/Common/AI/Moves.h"
namespace GameCore::AI {
inline GameCore::AI::MoveType Move::GetType() const { return m_move; }
}
namespace GameCore::AI {
inline Move::Move()
    : m_move(static_cast<decltype(m_move)>(-1)), m_priority(-1) {}
}
namespace GameCore::AI {
inline bool Move::operator<(const GameCore::AI::Move & other) const {
    return m_move != static_cast<MoveType>(-1) && (other.m_move == static_cast<MoveType>(-1) || m_priority < other.m_priority);
}
}
