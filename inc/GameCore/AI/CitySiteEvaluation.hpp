#pragma once

#include "Libraries.hpp"

class AutoVariableString;

#include "GameCore/AI/CitySiteConditions.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "Types/LinearAlloc/Default.hpp"
#include "Types/Vector.hpp"

namespace GameCore::AI {

struct CitySiteEvaluation {
    GameCore::AI::CitySiteConditions Condition;
    int ThresholdValue;
    int Value;
    ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > YieldValues;
    ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > ResourceValues;
    ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > FeatureValues;
    ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > ResourceClassValues;
    ::String::Basic TooltipString;
    // XP2 declaration 0x2192520
    CitySiteEvaluation();
    // XP2 declaration 0x21131d0
    void Initialize(int i);
    // XP2 declaration 0x2192660
    void AddSubValue(int value, const ::String::Basic & subType);
    // XP2 declaration 0x2191fa0
    AutoVariableString toString() const;
};

} // namespace GameCore::AI
