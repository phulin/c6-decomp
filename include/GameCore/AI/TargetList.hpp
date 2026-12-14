#pragma once

#include "c6/auto_variable_string.hpp"
#include "xp2/types.hpp"
#include "GameCore/AI/AiTarget.hpp"
#include <vector>

namespace GameCore::AI {

class TargetList {
public:
    unsigned int size() const;
    // XP2 declaration 0x20e2eb0
    // DWARF: GameCore::AI::TargetList::const_iterator begin() const;
    xp2::Type<"GameCore::AI::TargetList::const_iterator"> begin() const;
    // XP2 declaration 0x20e2ec0
    // DWARF: GameCore::AI::TargetList::const_iterator end() const;
    xp2::Type<"GameCore::AI::TargetList::const_iterator"> end() const;
    // XP2 declaration 0x21a8680
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
    TargetList();
    virtual ~TargetList();
    // XP2 declaration 0x21a8ce0
    TargetList(GameCore::AI::TargetList && rhs);
    // XP2 declaration 0x21a8d30
    GameCore::AI::TargetList & operator=(GameCore::AI::TargetList && rhs);
    // XP2 declaration 0x21ac5f0
    void reserve(unsigned int elements);
    // XP2 declaration 0x21ac690
    void clear();
    void push_back(GameCore::AI::AiTarget & target);
    // XP2 declaration 0x21acb30
    // DWARF: GameCore::AI::TargetList::iterator begin();
    xp2::Type<"GameCore::AI::TargetList::iterator"> begin();
    // XP2 declaration 0x21acb40
    // DWARF: GameCore::AI::TargetList::iterator end();
    xp2::Type<"GameCore::AI::TargetList::iterator"> end();
    // XP2 declaration 0x21ad8c0
    GameCore::AI::TargetList & operator=(const GameCore::AI::TargetList & rhs);
    // XP2 declaration 0x26f4a90
    const GameCore::AI::AiTarget & operator[](unsigned int i) const;
private:
    std::vector<AiTarget> m_targets;  // 0x8
};

} // namespace GameCore::AI
