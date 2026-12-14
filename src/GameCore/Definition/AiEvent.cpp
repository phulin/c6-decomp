#include "GameCore/Definition/AiEvent.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21e8770
void AiEvent::SetEventType(const char* eventType) {
    m_EventType = eventType ? eventType : "";
    m_EventTypeHash = eventType ? c6::initialization::MakeHash(eventType) : 0;
}

// Linux XP2 RVA 0x2221480
AiEvent::AiEvent() = default;

// Linux XP2 RVA 0x22783f0
// Linux XP2 RVA 0x2278420
AiEvent::~AiEvent() = default;

// XP2 pending 0x231aa80
void AiEvent::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231aa80: push   r14
    0x231aa82: push   rbx
    0x231aa83: push   rax
    0x231aa84: mov    r14,rsi
    0x231aa87: mov    rbx,rdi
    0x231aa8a: call   1f84c80 <GameCore::Definition::AiEvent::GetTypeName() const@plt>
    0x231aa8f: mov    rdi,rbx
    0x231aa92: mov    rsi,r14
    0x231aa95: mov    rdx,rax
    0x231aa98: add    rsp,0x8
    0x231aa9c: pop    rbx
    0x231aa9d: pop    r14
    0x231aa9f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    xp2::unimplemented(0x231aa80);
}

// Linux XP2 RVA 0x231aab0
const char* AiEvent::GetTypeName() const {
    return m_EventType.c_str();
}

// Linux XP2 RVA 0x26e6190
const char* AiEvent::GetEventType() const {
    return m_EventType.c_str();
}

} // namespace GameCore::Definition
