#pragma once

#include "AutoVariableString.hpp"
#include "XP2/Types.hpp"
#include "Types/Vector.hpp"
#include "GameCore/AI/Move.hpp"
#include <vector>

namespace GameCore::AI {

class MoveList {
    using MoveTypeList = ::Types::Vector<Move, ::Types::LinearAlloc::Default<1, 0>>;
public:
    using iterator = Move*;
    using const_iterator = const Move*;

    // XP2 declaration 0x213c980
    // DWARF: GameCore::AI::MoveList::const_iterator begin() const;
    const_iterator begin() const;
    // XP2 declaration 0x213c990
    // DWARF: GameCore::AI::MoveList::const_iterator end() const;
    const_iterator end() const;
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
    iterator begin();
    // XP2 declaration 0x215aac0
    // DWARF: GameCore::AI::MoveList::iterator end();
    iterator end();
private:
    std::vector<int> m_baseMoves;  // 0x0
    MoveTypeList m_moves;  // 0x18
};

} // namespace GameCore::AI
