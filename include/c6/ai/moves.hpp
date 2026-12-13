#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::Move
namespace GameCore::AI {
class Move {
public:
    // XP2 declaration 0x215af10
    Move();
    // No separate body
    Move(GameCore::AI::MoveType, int);
    // No separate body
    void Reset();
    // XP2 declaration 0x213c9f0
    GameCore::AI::MoveType GetType() const;
    // XP2 declaration 0x215b5f0
    bool operator<(const GameCore::AI::Move & other) const;
private:
    GameCore::AI::MoveType m_move;  // offset 0x0
    int m_priority;  // offset 0x4
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::MoveList
namespace GameCore::AI {
class MoveList {
public:
    // XP2 declaration 0x213f8f0
    GameCore::AI::MoveList & operator=(const GameCore::AI::MoveList &);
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
private:
    using MoveTypeList = Types::Vector<GameCore::AI::Move, Types::LinearAlloc::Default<1, 0> >;
    using iterator = Types::Vector<GameCore::AI::Move, Types::LinearAlloc::Default<1, 0> >::iterator;
    using const_iterator = Types::Vector<GameCore::AI::Move, Types::LinearAlloc::Default<1, 0> >::const_iterator;
public:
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
    Types::Vector<int, Types::LinearAlloc::Default<1, 0> > m_baseMoves;  // offset 0x0
    GameCore::AI::MoveList::MoveTypeList m_moves;  // offset 0x18
};
}
#endif // XP2 scaffold
