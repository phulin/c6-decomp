#pragma once

#include "c6/auto_variable_string.hpp"
#include "xp2/types.hpp"

namespace GameCore::AI {

class MoveList {
public:
    // XP2 declaration 0x213c980
    // DWARF: GameCore::AI::MoveList::const_iterator begin() const;
    xp2::Type<"GameCore::AI::MoveList::const_iterator"> begin() const;
    // XP2 declaration 0x213c990
    // DWARF: GameCore::AI::MoveList::const_iterator end() const;
    xp2::Type<"GameCore::AI::MoveList::const_iterator"> end() const;
    // XP2 declaration 0x213f8f0
    GameCore::AI::MoveList & operator=(const GameCore::AI::MoveList &);
    // XP2 declaration 0x215a530
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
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
    // XP2 declaration 0x215a870
    void Init(int numFlavors);
public:
    // XP2 declaration 0x215aab0
    // DWARF: GameCore::AI::MoveList::iterator begin();
    xp2::Type<"GameCore::AI::MoveList::iterator"> begin();
    // XP2 declaration 0x215aac0
    // DWARF: GameCore::AI::MoveList::iterator end();
    xp2::Type<"GameCore::AI::MoveList::iterator"> end();
private:
    xp2::Type<"Types::Vector<int, Types::LinearAlloc::Default<1, 0> >"> m_baseMoves;  // 0x0
    xp2::Type<"GameCore::AI::MoveList::MoveTypeList"> m_moves;  // 0x18
};

} // namespace GameCore::AI
