#include "xp2/GameCore/Definition/AiEvent.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2112150
uint32_t AiEvent::GetCollectionIndex() const {
    /* XP2 assembly
    0x2112150: mov    eax,DWORD PTR [rdi+0x14]
    0x2112153: ret
    */
    xp2::unimplemented(0x2112150);
}

// XP2 pending 0x21e8770
void AiEvent::SetEventType(const char * eventType) {
    /* XP2 assembly
    0x21e8770: push   r14
    0x21e8772: push   rbx
    0x21e8773: push   rax
    0x21e8774: mov    rbx,rsi
    0x21e8777: mov    r14,rdi
    0x21e877a: lea    rdi,[r14+0x20]
    0x21e877e: test   rbx,rbx
    0x21e8781: je     21e8795
    0x21e8783: mov    rsi,rbx
    0x21e8786: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21e878b: mov    rdi,rbx
    0x21e878e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21e8793: jmp    21e879c
    0x21e8795: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21e879a: xor    eax,eax
    0x21e879c: mov    DWORD PTR [r14+0x18],eax
    0x21e87a0: add    rsp,0x8
    0x21e87a4: pop    rbx
    0x21e87a5: pop    r14
    0x21e87a7: ret
    */
    xp2::unimplemented(0x21e8770);
}

// XP2 pending 0x2221480
AiEvent::AiEvent() {
    /* XP2 assembly
    0x2221480: push   r14
    0x2221482: push   rbx
    0x2221483: push   rax
    0x2221484: mov    rbx,rdi
    0x2221487: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x222148c: mov    rax,QWORD PTR [rip+0x18f25bd]        # 3b13a50 <vtable for GameCore::Definition::AiEvent+0xf04e8>
    0x2221493: add    rax,0x10
    0x2221497: mov    QWORD PTR [rbx],rax
    0x222149a: lea    rdi,[rbx+0x20]
    0x222149e: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x22214a3: add    rsp,0x8
    0x22214a7: pop    rbx
    0x22214a8: pop    r14
    0x22214aa: ret
    0x22214ab: mov    r14,rax
    0x22214ae: mov    rdi,rbx
    0x22214b1: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x22214b6: mov    rdi,r14
    0x22214b9: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2221480);
}

// XP2 pending 0x22214c0
void AiEvent::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x22214c0: mov    DWORD PTR [rdi+0x10],esi
    0x22214c3: ret
    */
    xp2::unimplemented(0x22214c0);
}

// XP2 pending 0x22783f0
// XP2 pending 0x2278420
AiEvent::~AiEvent() {
    /* XP2 assembly
    0x22783f0: push   rbx
    0x22783f1: mov    rbx,rdi
    0x22783f4: mov    rax,QWORD PTR [rip+0x189b655]        # 3b13a50 <vtable for GameCore::Definition::AiEvent+0xf04e8>
    0x22783fb: add    rax,0x10
    0x22783ff: mov    QWORD PTR [rbx],rax
    0x2278402: lea    rdi,[rbx+0x20]
    0x2278406: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227840b: mov    rdi,rbx
    0x227840e: pop    rbx
    0x227840f: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x2278420: push   rbx
    0x2278421: mov    rbx,rdi
    0x2278424: call   1ea5d30 <GameCore::Definition::AiEvent::~AiEvent()@plt>
    0x2278429: mov    rdi,rbx
    0x227842c: pop    rbx
    0x227842d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x22783f0);
}

// XP2 pending 0x22a8760
void AiEvent::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22a8760: mov    DWORD PTR [rdi+0x14],esi
    0x22a8763: ret
    */
    xp2::unimplemented(0x22a8760);
}

// XP2 pending 0x22a8c80
uint32_t AiEvent::GetTypeHash() const {
    /* XP2 assembly
    0x22a8c80: mov    eax,DWORD PTR [rdi+0x18]
    0x22a8c83: ret
    */
    xp2::unimplemented(0x22a8c80);
}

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

// XP2 pending 0x231aab0
const char * AiEvent::GetTypeName() const {
    /* XP2 assembly
    0x231aab0: add    rdi,0x20
    0x231aab4: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    xp2::unimplemented(0x231aab0);
}

// XP2 pending 0x23236f0
int32_t AiEvent::GetDatabaseRowId() const {
    /* XP2 assembly
    0x23236f0: mov    eax,DWORD PTR [rdi+0x10]
    0x23236f3: ret
    */
    xp2::unimplemented(0x23236f0);
}

// XP2 pending 0x26e6190
const char * AiEvent::GetEventType() const {
    /* XP2 assembly
    0x26e6190: add    rdi,0x20
    0x26e6194: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    xp2::unimplemented(0x26e6190);
}

} // namespace xp2::GameCore::Definition
