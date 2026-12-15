#include "GameCore/Definition/PlotEvalCondition.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2126b90
const char* PlotEvalCondition::GetPoorTooltipString() const {
    return m_PoorTooltipString ? m_PoorTooltipString->c_str() : nullptr;
}

// Linux XP2 RVA 0x2126cd0
const char* PlotEvalCondition::GetGoodTooltipString() const {
    return m_GoodTooltipString ? m_GoodTooltipString->c_str() : nullptr;
}

// Linux XP2 RVA 0x22050b0
void PlotEvalCondition::SetConditionType(const char* conditionType) {
    m_ConditionType = conditionType ? conditionType : "";
    m_ConditionTypeHash = conditionType ? GameCore::Utilities::MakeHash(conditionType) : 0;
}

// Linux XP2 RVA 0x22050f0
void PlotEvalCondition::SetGoodTooltipString(const char* goodTooltipString) {
    if (goodTooltipString) m_GoodTooltipString = goodTooltipString;
    else m_GoodTooltipString.reset();
}

// Linux XP2 RVA 0x2205150
void PlotEvalCondition::SetPoorTooltipString(const char* poorTooltipString) {
    if (poorTooltipString) m_PoorTooltipString = poorTooltipString;
    else m_PoorTooltipString.reset();
}

// Linux XP2 RVA 0x22415a0
PlotEvalCondition::PlotEvalCondition() = default;

// Linux XP2 RVA 0x227e820
// Linux XP2 RVA 0x227e860
PlotEvalCondition::~PlotEvalCondition() = default;

// Linux XP2 RVA 0x231d410
void PlotEvalCondition::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231d440
const char* PlotEvalCondition::GetTypeName() const {
    return m_ConditionType.c_str();
}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x2113010
    [[nodiscard]] std::int32_t PlotEvalCondition::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x2241620
    void PlotEvalCondition::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x2113000
    [[nodiscard]] std::uint32_t PlotEvalCondition::GetCollectionIndex() const { return m_CollectionIndex; }

    // Linux XP2 RVA 0x22ef000
    void PlotEvalCondition::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x22ef520
    [[nodiscard]] std::uint32_t PlotEvalCondition::GetTypeHash() const { return m_ConditionTypeHash; }

    // Linux XP2 RVA 0x2126cc0
    [[nodiscard]] std::int32_t PlotEvalCondition::GetGoodValue() const { return m_GoodValue; }

    // Linux XP2 RVA 0x2241630
    void PlotEvalCondition::SetGoodValue(std::int32_t goodValue) { m_GoodValue = goodValue; }

    // Linux XP2 RVA 0x2126bc0
    [[nodiscard]] std::int32_t PlotEvalCondition::GetPoorValue() const { return m_PoorValue; }

    // Linux XP2 RVA 0x2241640
    void PlotEvalCondition::SetPoorValue(std::int32_t poorValue) { m_PoorValue = poorValue; }

    // Linux XP2 RVA 0x2241650
    void PlotEvalCondition::SetValue(std::int32_t value) { m_Value = value; }

}
