#include "GameCore/AI/Move.hpp"
#include "GameCore/Definition/AllowedMove.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x213c9f0
GameCore::AI::MoveType Move::GetType() const { return m_move; }

// Linux XP2 RVA 0x215af10
Move::Move()
    : m_move{-1}, m_priority(-1) {}

} // namespace GameCore::AI
