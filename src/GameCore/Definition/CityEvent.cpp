#include "GameCore/Definition/CityEvent.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21eed40
void CityEvent::SetEventType(const char* eventType) {
    m_EventType = eventType ? eventType : "";
    m_EventTypeHash = eventType ? c6::initialization::MakeHash(eventType) : 0;
}

// Linux XP2 RVA 0x2228420
CityEvent::CityEvent() = default;

// Linux XP2 RVA 0x22798c0
// Linux XP2 RVA 0x22798f0
CityEvent::~CityEvent() = default;

// XP2 pending 0x231b200
void CityEvent::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231b200: push   r14
    0x231b202: push   rbx
    0x231b203: push   rax
    0x231b204: mov    r14,rsi
    0x231b207: mov    rbx,rdi
    0x231b20a: call   1e8b0c0 <GameCore::Definition::CityEvent::GetTypeName() const@plt>
    0x231b20f: mov    rdi,rbx
    0x231b212: mov    rsi,r14
    0x231b215: mov    rdx,rax
    0x231b218: add    rsp,0x8
    0x231b21c: pop    rbx
    0x231b21d: pop    r14
    0x231b21f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    xp2::unimplemented(0x231b200);
}

// Linux XP2 RVA 0x231b230
const char* CityEvent::GetTypeName() const {
    return m_EventType.c_str();
}

} // namespace GameCore::Definition
