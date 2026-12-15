#pragma once

#include "AutoVariableString.hpp"
#include "XP2/Types.hpp"
#include "Types/Vector.hpp"
#include "GameCore/AI/Move.hpp"
#include <vector>

namespace Serialization {
OStream& operator<<(OStream&, const GameCore::AI::MoveList&);
IStream& operator>>(IStream&, GameCore::AI::MoveList&);
} // namespace Serialization

namespace GameCore::AI {

enum class MoveListType : int {
    TACTICAL_MOVE_LIST = 0,
    HOMELAND_MOVE_LIST = 1,
};

class MoveList {
    friend Serialization::OStream& Serialization::operator<<(Serialization::OStream&, const MoveList&);
    friend Serialization::IStream& Serialization::operator>>(Serialization::IStream&, MoveList&);
    using MoveTypeList = ::Types::Vector<Move, ::Types::LinearAlloc::Default<1, 0>>;
public:
    using iterator = Move*;
    using const_iterator = const Move*;

    // DWARF: GameCore::AI::MoveList::const_iterator begin() const;
    const_iterator begin() const;
    // DWARF: GameCore::AI::MoveList::const_iterator end() const;
    const_iterator end() const;
    GameCore::AI::MoveList & operator=(const GameCore::AI::MoveList &);
    // XP2 declaration 0x215a530
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
    MoveList();
    ~MoveList();
    void Initialize(const char * leaderName, GameCore::CivilizationTypes civ, GameCore::AI::MoveListType listType, GameCore::HandicapTypes difficulty);
    // XP2 declaration 0x215a6f0
    void Modify(GameCore::AgendaTypes agenda, GameCore::AI::MoveListType listType, GameCore::HandicapTypes difficulty);
    void Update();
private:
    // XP2 declaration 0x215a870
    void Init(int numFlavors);
public:
    // DWARF: GameCore::AI::MoveList::iterator begin();
    iterator begin();
    // DWARF: GameCore::AI::MoveList::iterator end();
    iterator end();
private:
    friend class Homeland;
    ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0>> m_baseMoves;  // 0x0
    MoveTypeList m_moves;  // 0x18
};

} // namespace GameCore::AI
