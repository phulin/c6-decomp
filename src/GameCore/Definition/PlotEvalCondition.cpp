#include "GameCore/Definition/PlotEvalCondition.hpp"
#include "c6/initialization/make_hash.hpp"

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
    m_ConditionTypeHash = conditionType ? c6::initialization::MakeHash(conditionType) : 0;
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

// XP2 pending 0x231d410
void PlotEvalCondition::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231d410: push   r14
    0x231d412: push   rbx
    0x231d413: push   rax
    0x231d414: mov    r14,rsi
    0x231d417: mov    rbx,rdi
    0x231d41a: call   1ec0960 <GameCore::Definition::PlotEvalCondition::GetTypeName() const@plt>
    0x231d41f: mov    rdi,rbx
    0x231d422: mov    rsi,r14
    0x231d425: mov    rdx,rax
    0x231d428: add    rsp,0x8
    0x231d42c: pop    rbx
    0x231d42d: pop    r14
    0x231d42f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    xp2::unimplemented(0x231d410);
}

// Linux XP2 RVA 0x231d440
const char* PlotEvalCondition::GetTypeName() const {
    return m_ConditionType.c_str();
}

} // namespace GameCore::Definition
