#include "GameCore/Definition/TriggeredBehaviorTree.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21124b0
const char* TriggeredBehaviorTree::GetTreeName() const {
    return m_TreeName.c_str();
}

// Linux XP2 RVA 0x21124c0
const char* TriggeredBehaviorTree::GetOperationName() const {
    return m_OperationName ? m_OperationName->c_str() : nullptr;
}

// Linux XP2 RVA 0x221a4a0
void TriggeredBehaviorTree::SetAIEvent(const char* aIEvent) {
    m_AIEvent = aIEvent ? aIEvent : "";
    m_AIEventHash = aIEvent ? c6::initialization::MakeHash(aIEvent) : 0;
}

// Linux XP2 RVA 0x221a4e0
void TriggeredBehaviorTree::SetOperationName(const char* operationName) {
    if (operationName) m_OperationName = operationName;
    else m_OperationName.reset();
}

// Linux XP2 RVA 0x221a540
void TriggeredBehaviorTree::SetTreeName(const char* treeName) {
    m_TreeName = treeName ? treeName : "";
}

// Linux XP2 RVA 0x221a560
void TriggeredBehaviorTree::SetTriggerType(const char* triggerType) {
    m_TriggerType = triggerType ? triggerType : "";
    m_TriggerTypeHash = triggerType ? c6::initialization::MakeHash(triggerType) : 0;
}

// Linux XP2 RVA 0x2272bb0
TriggeredBehaviorTree::TriggeredBehaviorTree() = default;

// Linux XP2 RVA 0x2280fc0
// Linux XP2 RVA 0x2281000
TriggeredBehaviorTree::~TriggeredBehaviorTree() = default;

// XP2 pending 0x231eaf0
void TriggeredBehaviorTree::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231eaf0: push   r14
    0x231eaf2: push   rbx
    0x231eaf3: push   rax
    0x231eaf4: mov    r14,rsi
    0x231eaf7: mov    rbx,rdi
    0x231eafa: call   1e03b70 <GameCore::Definition::TriggeredBehaviorTree::GetTypeName() const@plt>
    0x231eaff: mov    rdi,rbx
    0x231eb02: mov    rsi,r14
    0x231eb05: mov    rdx,rax
    0x231eb08: add    rsp,0x8
    0x231eb0c: pop    rbx
    0x231eb0d: pop    r14
    0x231eb0f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    xp2::unimplemented(0x231eaf0);
}

// Linux XP2 RVA 0x231eb20
const char* TriggeredBehaviorTree::GetTypeName() const {
    return m_TriggerType.c_str();
}

} // namespace GameCore::Definition
