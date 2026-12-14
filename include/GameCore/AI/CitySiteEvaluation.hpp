#pragma once

#include "c6/auto_variable_string.hpp"
#include "xp2/types.hpp"

namespace GameCore::AI {

class CitySiteEvaluation {
public:
    // XP2 declaration 0x2103770
    ~CitySiteEvaluation();
    // XP2 declaration 0x2112ee0
    GameCore::AI::CitySiteEvaluation & operator=(const GameCore::AI::CitySiteEvaluation &);
    // XP2 declaration 0x21131d0
    void Initialize(int i);
    // XP2 declaration 0x2129e00
    CitySiteEvaluation(GameCore::AI::CitySiteEvaluation &&);
    // XP2 declaration 0x212a010
    CitySiteEvaluation(const GameCore::AI::CitySiteEvaluation &);
    // XP2 declaration 0x2191fa0
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
    // XP2 declaration 0x2192520
    CitySiteEvaluation();
    // XP2 declaration 0x2192660
    void AddSubValue(int value, const String::Basic & subType);
private:
    GameCore::AI::CitySiteConditions Condition;  // 0x0
    int ThresholdValue;  // 0x4
    int Value;  // 0x8
    xp2::Type<"Types::Vector<int, Types::LinearAlloc::Default<1, 0> >"> YieldValues;  // 0x10
    xp2::Type<"Types::Vector<int, Types::LinearAlloc::Default<1, 0> >"> ResourceValues;  // 0x28
    xp2::Type<"Types::Vector<int, Types::LinearAlloc::Default<1, 0> >"> FeatureValues;  // 0x40
    xp2::Type<"Types::Vector<int, Types::LinearAlloc::Default<1, 0> >"> ResourceClassValues;  // 0x58
    String::Basic TooltipString;  // 0x70
};

} // namespace GameCore::AI
