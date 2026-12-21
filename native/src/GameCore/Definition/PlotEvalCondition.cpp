#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/PlotEvalCondition.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x2113000
uint32 GameCore::Definition::PlotEvalCondition::GetCollectionIndex() const {
    return m_CollectionIndex;
}

// Linux XP2 RVA 0x2113010
int32 GameCore::Definition::PlotEvalCondition::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x2126bc0
int32 GameCore::Definition::PlotEvalCondition::GetPoorValue() const {
    return m_PoorValue;
}

// Linux XP2 RVA 0x2126cc0
int32 GameCore::Definition::PlotEvalCondition::GetGoodValue() const {
    return m_GoodValue;
}

// Linux XP2 RVA 0x2241620
void GameCore::Definition::PlotEvalCondition::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x2241630
void GameCore::Definition::PlotEvalCondition::SetGoodValue(int32 goodValue) {
    this->m_GoodValue = goodValue;
}

// Linux XP2 RVA 0x2241640
void GameCore::Definition::PlotEvalCondition::SetPoorValue(int32 poorValue) {
    this->m_PoorValue = poorValue;
}

// Linux XP2 RVA 0x2241650
void GameCore::Definition::PlotEvalCondition::SetValue(int32 value) {
    this->m_Value = value;
}

// Linux XP2 RVA 0x22ef000
void GameCore::Definition::PlotEvalCondition::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x22ef520
uint32 GameCore::Definition::PlotEvalCondition::GetTypeHash() const {
    return m_ConditionTypeHash;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x2126b90
const char * PlotEvalCondition::GetPoorTooltipString() const {
    return m_PoorTooltipString.IsValid() ? m_PoorTooltipString.Get().c_str() : nullptr;
}

// Linux XP2 RVA 0x2126cd0
const char * PlotEvalCondition::GetGoodTooltipString() const {
    return m_GoodTooltipString.IsValid() ? m_GoodTooltipString.Get().c_str() : nullptr;
}

// Linux XP2 RVA 0x22050b0
void PlotEvalCondition::SetConditionType(const char * conditionType) {
    if (conditionType) {
        m_ConditionType = conditionType;
        m_ConditionTypeHash = GameCore::Utilities::MakeHash(conditionType);
    } else {
        m_ConditionType.Empty();
        m_ConditionTypeHash = 0;
    }
}

// Linux XP2 RVA 0x22050f0
void PlotEvalCondition::SetGoodTooltipString(const char * goodTooltipString) {
    if (goodTooltipString) m_GoodTooltipString = goodTooltipString;
    else m_GoodTooltipString.Clear();
}

// Linux XP2 RVA 0x2205150
void PlotEvalCondition::SetPoorTooltipString(const char * poorTooltipString) {
    if (poorTooltipString) m_PoorTooltipString = poorTooltipString;
    else m_PoorTooltipString.Clear();
}

// Linux XP2 RVA 0x231d410
void PlotEvalCondition::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231d440
const char * PlotEvalCondition::GetTypeName() const {
    return m_ConditionType.c_str();
}

// Linux XP2 RVA 0x22415a0
PlotEvalCondition::PlotEvalCondition() = default;

// Linux XP2 RVA 0x227e820
// Linux XP2 RVA 0x227e860
PlotEvalCondition::~PlotEvalCondition() = default;

} // namespace GameCore::Definition
