#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/AI/Move.hpp"
#include "GameCore/Definition/AllowedMove.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x213c9f0
GameCore::AI::MoveType Move::GetType() const { return m_move; }

// Linux XP2 RVA 0x215af10
Move::Move()
    : m_move(static_cast<decltype(m_move)>(-1)), m_priority(-1) {}

} // namespace GameCore::AI

namespace GameCore::AI {

// Linux XP2 RVA 0x215b5f0
bool Move::operator<(const GameCore::AI::Move & other) const {
    return m_move != static_cast<MoveType>(-1) && (other.m_move == static_cast<MoveType>(-1) || m_priority < other.m_priority);
}

} // namespace GameCore::AI
