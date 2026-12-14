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
