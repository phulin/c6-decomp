#include "GameCore/Definition/CityEvent.hpp"

namespace GameCore::Definition {

// XP2 pending 0x210e150
uint32_t CityEvent::GetCollectionIndex() const {
    /* XP2 assembly
    0x210e150: mov    eax,DWORD PTR [rdi+0x14]
    0x210e153: ret
    */
    xp2::unimplemented(0x210e150);
}

// XP2 pending 0x210e160
int32_t CityEvent::GetDatabaseRowId() const {
    /* XP2 assembly
    0x210e160: mov    eax,DWORD PTR [rdi+0x10]
    0x210e163: ret
    */
    xp2::unimplemented(0x210e160);
}

// XP2 pending 0x21eed40
void CityEvent::SetEventType(const char * eventType) {
    /* XP2 assembly
    0x21eed40: push   r14
    0x21eed42: push   rbx
    0x21eed43: push   rax
    0x21eed44: mov    rbx,rsi
    0x21eed47: mov    r14,rdi
    0x21eed4a: lea    rdi,[r14+0x20]
    0x21eed4e: test   rbx,rbx
    0x21eed51: je     21eed65
    0x21eed53: mov    rsi,rbx
    0x21eed56: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21eed5b: mov    rdi,rbx
    0x21eed5e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21eed63: jmp    21eed6c
    0x21eed65: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21eed6a: xor    eax,eax
    0x21eed6c: mov    DWORD PTR [r14+0x18],eax
    0x21eed70: add    rsp,0x8
    0x21eed74: pop    rbx
    0x21eed75: pop    r14
    0x21eed77: ret
    */
    xp2::unimplemented(0x21eed40);
}

// Linux XP2 RVA 0x2228420
CityEvent::CityEvent() = default;

// XP2 pending 0x2228460
void CityEvent::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x2228460: mov    DWORD PTR [rdi+0x10],esi
    0x2228463: ret
    */
    xp2::unimplemented(0x2228460);
}

// Linux XP2 RVA 0x22798c0
// Linux XP2 RVA 0x22798f0
CityEvent::~CityEvent() = default;

// XP2 pending 0x22b53a0
void CityEvent::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22b53a0: mov    DWORD PTR [rdi+0x14],esi
    0x22b53a3: ret
    */
    xp2::unimplemented(0x22b53a0);
}

// XP2 pending 0x22b58c0
uint32_t CityEvent::GetTypeHash() const {
    /* XP2 assembly
    0x22b58c0: mov    eax,DWORD PTR [rdi+0x18]
    0x22b58c3: ret
    */
    xp2::unimplemented(0x22b58c0);
}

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

// XP2 pending 0x231b230
const char * CityEvent::GetTypeName() const {
    /* XP2 assembly
    0x231b230: add    rdi,0x20
    0x231b234: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    xp2::unimplemented(0x231b230);
}

} // namespace GameCore::Definition
