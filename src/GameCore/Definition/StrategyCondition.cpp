#include "GameCore/Definition/StrategyCondition.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21dd4d0
const char* StrategyCondition::GetStringValue() const {
    return m_StringValue ? m_StringValue->c_str() : nullptr;
}

// Linux XP2 RVA 0x2218d70
void StrategyCondition::SetConditionFunction(const char* conditionFunction) {
    if (conditionFunction) m_ConditionFunction = conditionFunction;
    else m_ConditionFunction.reset();
    m_ConditionFunctionHash = conditionFunction ? GameCore::Utilities::MakeHash(conditionFunction) : 0;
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

// Linux XP2 RVA 0x231e7d0
void StrategyCondition::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x23213d0
    [[nodiscard]] std::int32_t StrategyCondition::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x2270510
    void StrategyCondition::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x2309340
    void StrategyCondition::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x21dd4b0
    [[nodiscard]] std::uint32_t StrategyCondition::GetConditionFunctionHash() const { return m_ConditionFunctionHash; }

    // Linux XP2 RVA 0x21dd510
    [[nodiscard]] bool StrategyCondition::IsDisqualifier() const { return m_Disqualifier; }

    // Linux XP2 RVA 0x2270520
    void StrategyCondition::SetIsDisqualifier(bool disqualifier) { m_Disqualifier = disqualifier; }

    // Linux XP2 RVA 0x21dd500
    [[nodiscard]] bool StrategyCondition::IsExclusive() const { return m_Exclusive; }

    // Linux XP2 RVA 0x2270530
    void StrategyCondition::SetIsExclusive(bool exclusive) { m_Exclusive = exclusive; }

    // Linux XP2 RVA 0x21dd520
    [[nodiscard]] bool StrategyCondition::IsForbidden() const { return m_Forbidden; }

    // Linux XP2 RVA 0x2270540
    void StrategyCondition::SetIsForbidden(bool forbidden) { m_Forbidden = forbidden; }

    // Linux XP2 RVA 0x21dd4c0
    [[nodiscard]] std::int32_t StrategyCondition::GetThresholdValue() const { return m_ThresholdValue; }

    // Linux XP2 RVA 0x2270550
    void StrategyCondition::SetThresholdValue(std::int32_t thresholdValue) { m_ThresholdValue = thresholdValue; }

    // Linux XP2 RVA 0x2321e60
    void StrategyCondition::SetStrategyReference(const Strategy* strategyReference) { m_StrategyReference = strategyReference; }

    [[nodiscard]] const Strategy* StrategyCondition::strategy_reference() const { return m_StrategyReference; }

}
