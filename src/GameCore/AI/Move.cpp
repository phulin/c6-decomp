#include "GameCore/AI/Move.hpp"

#include "GameCore/Definition/AllowedMove.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "Serialization/Hash.hpp"
#include "Serialization/TradeGraphStream.hpp"

namespace Serialization {

// Linux XP2 RVA 0x215a380
OStream& operator<<(OStream& stream, const GameCore::AI::Move& move) {
    using Simulation::MessageStream::Write;
    Write(stream.bytes, 2u);
    WriteIndexToHash(stream.bytes, unsigned(move.m_move), GameCore::Definitions::GetAllowedMoveDefinitions());
    Write(stream.bytes, move.m_priority);
    return stream;
}

// Linux XP2 RVA 0x215a3f0
IStream& operator>>(IStream& stream, GameCore::AI::Move& move) {
    using Simulation::MessageStream::Read;
    unsigned version;
    Read(stream.bytes, version);
    if (version != 2) throw std::invalid_argument("unsupported XP2 move version");
    move.m_move = GameCore::AI::MoveType{ReadHashToIndex(stream.bytes, GameCore::Definitions::GetAllowedMoveDefinitions())};
    Read(stream.bytes, move.m_priority);
    return stream;
}

} // namespace Serialization

namespace GameCore::AI {

// Linux XP2 RVA 0x213c9f0
GameCore::AI::MoveType Move::GetType() const { return m_move; }

// Linux XP2 RVA 0x215af10
Move::Move() noexcept : m_move{-1}, m_priority(-1) {}

// Linux XP2 RVA 0x215b5f0
bool Move::operator<(const GameCore::AI::Move & other) const {
    return m_move != MoveType{-1} && (other.m_move == MoveType{-1} || m_priority < other.m_priority);
}

} // namespace GameCore::AI
