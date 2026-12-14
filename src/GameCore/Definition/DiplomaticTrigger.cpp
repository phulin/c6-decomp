#include "GameCore/Definition/DiplomaticTrigger.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f3c00
void DiplomaticTrigger::SetTriggerType(const char* triggerType) {
    m_TriggerType = triggerType ? triggerType : "";
    m_TriggerTypeHash = triggerType ? c6::initialization::MakeHash(triggerType) : 0;
}

// Linux XP2 RVA 0x222d3f0
DiplomaticTrigger::DiplomaticTrigger() = default;

// Linux XP2 RVA 0x227a9e0
// Linux XP2 RVA 0x227aa10
DiplomaticTrigger::~DiplomaticTrigger() = default;

// XP2 pending 0x231b910
void DiplomaticTrigger::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231b910: push   r14
    0x231b912: push   rbx
    0x231b913: push   rax
    0x231b914: mov    r14,rsi
    0x231b917: mov    rbx,rdi
    0x231b91a: call   1e19950 <GameCore::Definition::DiplomaticTrigger::GetTypeName() const@plt>
    0x231b91f: mov    rdi,rbx
    0x231b922: mov    rsi,r14
    0x231b925: mov    rdx,rax
    0x231b928: add    rsp,0x8
    0x231b92c: pop    rbx
    0x231b92d: pop    r14
    0x231b92f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    xp2::unimplemented(0x231b910);
}

// Linux XP2 RVA 0x231b940
const char* DiplomaticTrigger::GetTypeName() const {
    return m_TriggerType.c_str();
}

} // namespace GameCore::Definition
