#pragma once

#include "Serialization/AIRecordStream.hpp"

#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "AutoVariableString.hpp"
#include <string>
#include <vector>

namespace GameCore::AI {

namespace Lists { struct HandlerTest; }

// Linux XP2 RVA 0x2103770
class CitySiteEvaluation {
    friend Serialization::OStream& Serialization::operator<<(Serialization::OStream&, const CitySiteEvaluation&);
    friend Serialization::IStream& Serialization::operator>>(Serialization::IStream&, CitySiteEvaluation&);

public:
    GameCore::AI::CitySiteEvaluation & operator=(const GameCore::AI::CitySiteEvaluation &);
    void Initialize(int i);
    // XP2 declaration 0x2129e00
    CitySiteEvaluation(GameCore::AI::CitySiteEvaluation &&);
    CitySiteEvaluation(const GameCore::AI::CitySiteEvaluation &);
    // XP2 declaration 0x2191fa0
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
    CitySiteEvaluation();
    void AddSubValue(int value, const String::Basic & subType);
private:
    friend class CityPlanner;
    friend struct GlobalAi;
    friend struct Lists::HandlerTest;
    friend struct StrategicLifetimeTest;

    void ResetDefinitionValues();

    GameCore::AI::CitySiteConditions Condition{-1};  // 0x0
    int ThresholdValue;  // 0x4
    int Value;  // 0x8
    std::vector<int> YieldValues;  // 0x10
    std::vector<int> ResourceValues;  // 0x28
    std::vector<int> FeatureValues;  // 0x40
    std::vector<int> ResourceClassValues;  // 0x58
    std::string TooltipString;  // 0x70
};

} // namespace GameCore::AI
