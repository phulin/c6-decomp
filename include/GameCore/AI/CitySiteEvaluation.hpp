#pragma once

#include "GameCore/Definition/collections.hpp"
#include "GameCore/Definitions/functions.hpp"
#include "c6/auto_variable_string.hpp"
#include "xp2/types.hpp"
#include <string>
#include <vector>

namespace GameCore::AI {

namespace Lists { struct HandlerTest; }

// Linux XP2 RVA 0x2103770
class CitySiteEvaluation {
public:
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
    // Linux XP2 RVA 0x2192520
    CitySiteEvaluation() : ThresholdValue(0), Value(0) {
        ResourceValues.assign(Definitions::GetResourceDefinitions().GetCount(), 0);
        FeatureValues.assign(Definitions::GetFeatureDefinitions().GetCount(), 0);
        YieldValues.assign(Definitions::GetYieldDefinitions().GetCount(), 0);
        ResourceClassValues.assign(3, 0);
    }
    // XP2 declaration 0x2192660
    void AddSubValue(int value, const String::Basic & subType);
private:
    friend struct Lists::HandlerTest;
    GameCore::AI::CitySiteConditions Condition;  // 0x0
    int ThresholdValue;  // 0x4
    int Value;  // 0x8
    std::vector<int> YieldValues;  // 0x10
    std::vector<int> ResourceValues;  // 0x28
    std::vector<int> FeatureValues;  // 0x40
    std::vector<int> ResourceClassValues;  // 0x58
    std::string TooltipString;  // 0x70
};

} // namespace GameCore::AI
