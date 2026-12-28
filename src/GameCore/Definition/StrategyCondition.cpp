#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/StrategyCondition.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Strategy.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/StrategyCondition.cpp.h"

























namespace GameCore::Definition {



// Linux XP2 RVA 0x2218d70
void StrategyCondition::SetConditionFunction(const char * conditionFunction) {
    if (conditionFunction) {
        m_ConditionFunction = conditionFunction;
        m_ConditionFunctionHash = GameCore::Utilities::MakeHash(conditionFunction);
    } else {
        m_ConditionFunction.Clear();
        m_ConditionFunctionHash = 0;
    }
}

// Linux XP2 RVA 0x2218df0
void StrategyCondition::SetStrategyType(const char * strategyType) {
    if (strategyType) m_StrategyType = strategyType;
    else m_StrategyType.Clear();
}

// Linux XP2 RVA 0x2218e50
void StrategyCondition::SetStringValue(const char * stringValue) {
    if (stringValue) m_StringValue = stringValue;
    else m_StringValue.Clear();
}







} // namespace GameCore::Definition
