#include "GameCore/Definition/StrategyCondition.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21dd4d0
const char* StrategyCondition::GetStringValue() const {
    return m_StringValue ? m_StringValue->c_str() : nullptr;
}

// Linux XP2 RVA 0x2218d70
void StrategyCondition::SetConditionFunction(const char* conditionFunction) {
    if (conditionFunction) m_ConditionFunction = conditionFunction;
    else m_ConditionFunction.reset();
    m_ConditionFunctionHash = conditionFunction ? c6::initialization::MakeHash(conditionFunction) : 0;
}

// Linux XP2 RVA 0x2218df0
void StrategyCondition::SetStrategyType(const char* strategyType) {
    if (strategyType) m_StrategyType = strategyType;
    else m_StrategyType.reset();
}

// Linux XP2 RVA 0x2218e50
void StrategyCondition::SetStringValue(const char* stringValue) {
    if (stringValue) m_StringValue = stringValue;
    else m_StringValue.reset();
}

// Linux XP2 RVA 0x2270490
StrategyCondition::StrategyCondition() = default;

// Linux XP2 RVA 0x2280900
// Linux XP2 RVA 0x2280940
StrategyCondition::~StrategyCondition() = default;

// XP2 pending 0x231e7d0
void StrategyCondition::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231e7d0: ret
    */
    xp2::unimplemented(0x231e7d0);
}

} // namespace GameCore::Definition
