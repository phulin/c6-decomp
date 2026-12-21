#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/StrategyCondition.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Strategy.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x21dd4b0
uint32 GameCore::Definition::StrategyCondition::GetConditionFunctionHash() const {
    return m_ConditionFunctionHash;
}

// Linux XP2 RVA 0x21dd4c0
int32 GameCore::Definition::StrategyCondition::GetThresholdValue() const {
    return m_ThresholdValue;
}

// Linux XP2 RVA 0x21dd500
bool GameCore::Definition::StrategyCondition::IsExclusive() const {
    return m_Exclusive;
}

// Linux XP2 RVA 0x21dd510
bool GameCore::Definition::StrategyCondition::IsDisqualifier() const {
    return m_Disqualifier;
}

// Linux XP2 RVA 0x21dd520
bool GameCore::Definition::StrategyCondition::IsForbidden() const {
    return m_Forbidden;
}

// Linux XP2 RVA 0x2270510
void GameCore::Definition::StrategyCondition::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x2270520
void GameCore::Definition::StrategyCondition::SetIsDisqualifier(bool disqualifier) {
    this->m_Disqualifier = disqualifier;
}

// Linux XP2 RVA 0x2270530
void GameCore::Definition::StrategyCondition::SetIsExclusive(bool exclusive) {
    this->m_Exclusive = exclusive;
}

// Linux XP2 RVA 0x2270540
void GameCore::Definition::StrategyCondition::SetIsForbidden(bool forbidden) {
    this->m_Forbidden = forbidden;
}

// Linux XP2 RVA 0x2270550
void GameCore::Definition::StrategyCondition::SetThresholdValue(int32 thresholdValue) {
    this->m_ThresholdValue = thresholdValue;
}

// Linux XP2 RVA 0x2309340
void GameCore::Definition::StrategyCondition::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x23213d0
int32 GameCore::Definition::StrategyCondition::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x21dd4d0
const char * StrategyCondition::GetStringValue() const {
    return m_StringValue.IsValid() ? m_StringValue.Get().c_str() : nullptr;
}

// Linux XP2 RVA 0x2218d70
void StrategyCondition::SetConditionFunction(const char * conditionFunction) {
    if (conditionFunction) m_ConditionFunction = conditionFunction;
    else m_ConditionFunction.Clear();
    m_ConditionFunctionHash = conditionFunction ? GameCore::Utilities::MakeHash(conditionFunction) : 0;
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

// Linux XP2 RVA 0x231e7d0
void StrategyCondition::ResolveProperties(::Database::IDatabaseQuery1 *) {}

// Linux XP2 RVA 0x2321e60
void StrategyCondition::SetStrategyReference(const GameCore::Definition::Strategy * strategyReference) { m_StrategyReference = strategyReference; }

// Linux XP2 RVA 0x2270490
StrategyCondition::StrategyCondition() = default;

// Linux XP2 RVA 0x2280900
// Linux XP2 RVA 0x2280940
StrategyCondition::~StrategyCondition() = default;

} // namespace GameCore::Definition
