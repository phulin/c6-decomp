#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::AI {

enum class MoveListType : int { TACTICAL_MOVE_LIST = 0, HOMELAND_MOVE_LIST = 1, };

} // namespace GameCore::AI

namespace GameCore::AI { class MoveList; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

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

class AutoVariableString;
namespace GameCore::AI { class Move; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "CivTech/Libs/Types/Types_Vector.h"

namespace GameCore::AI { class MoveList; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::AI::MoveList &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::AI::MoveList &);
}

namespace GameCore::AI {

class MoveList {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::AI::MoveList &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::AI::MoveList &);
    using MoveTypeList = ::Types::Vector<GameCore::AI::Move, ::Types::LinearAlloc::Default<1, 0> >;
    using iterator = ::Types::Vector<GameCore::AI::Move, ::Types::LinearAlloc::Default<1, 0> >::iterator;
    using const_iterator = ::Types::Vector<GameCore::AI::Move, ::Types::LinearAlloc::Default<1, 0> >::const_iterator;
    ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > m_baseMoves;
    GameCore::AI::MoveList::MoveTypeList m_moves;
public:
    // XP2 declaration 0x215a610
    MoveList();
    // XP2 declaration 0x215a640
    ~MoveList();
    // XP2 declaration 0x215a670
    void Initialize(const char * leaderName, GameCore::CivilizationTypes civ, GameCore::AI::MoveListType listType, GameCore::HandicapTypes difficulty);
    // XP2 declaration 0x215a6f0
    void Modify(GameCore::AgendaTypes agenda, GameCore::AI::MoveListType listType, GameCore::HandicapTypes difficulty);
    // XP2 declaration 0x215a750
    void Update();
    // XP2 declaration 0x215aab0
    GameCore::AI::MoveList::iterator begin();
    // XP2 declaration 0x213c980
    GameCore::AI::MoveList::const_iterator begin() const;
    // XP2 declaration 0x215aac0
    GameCore::AI::MoveList::iterator end();
    // XP2 declaration 0x213c990
    GameCore::AI::MoveList::const_iterator end() const;
    // XP2 declaration 0x215a530
    AutoVariableString toString() const;
private:
    // XP2 declaration 0x215a870
    void Init(int numFlavors);
};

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

namespace GameCore::AI {
inline MoveList::const_iterator MoveList::begin() const { return m_moves.begin(); }
}
namespace GameCore::AI {
inline MoveList::const_iterator MoveList::end() const { return m_moves.end(); }
}
namespace GameCore::AI {
inline MoveList::iterator MoveList::begin() { return m_moves.begin(); }
}
namespace GameCore::AI {
inline MoveList::iterator MoveList::end() { return m_moves.end(); }
}
