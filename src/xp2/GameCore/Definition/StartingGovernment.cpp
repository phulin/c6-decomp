#include "xp2/GameCore/Definition/StartingGovernment.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2218aa0
void StartingGovernment::SetEra(const char * era) {
    /* XP2 assembly
    0x2218aa0: add    rdi,0x18
    0x2218aa4: test   rsi,rsi
    0x2218aa7: je     2218aae
    0x2218aa9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2218aae: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x2218aa0);
}

// XP2 pending 0x2218ac0
void StartingGovernment::SetGovernment(const char * government) {
    /* XP2 assembly
    0x2218ac0: add    rdi,0x20
    0x2218ac4: test   rsi,rsi
    0x2218ac7: je     2218ace
    0x2218ac9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2218ace: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x2218ac0);
}

// XP2 pending 0x226fce0
StartingGovernment::StartingGovernment() {
    /* XP2 assembly
    0x226fce0: push   r15
    0x226fce2: push   r14
    0x226fce4: push   rbx
    0x226fce5: mov    rbx,rdi
    0x226fce8: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x226fced: mov    rax,QWORD PTR [rip+0x189aa04]        # 3b0a6f8 <vtable for GameCore::Definition::StartingGovernment+0xe2e10>
    0x226fcf4: add    rax,0x10
    0x226fcf8: mov    QWORD PTR [rbx],rax
    0x226fcfb: lea    r14,[rbx+0x18]
    0x226fcff: mov    rdi,r14
    0x226fd02: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x226fd07: lea    rdi,[rbx+0x20]
    0x226fd0b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x226fd10: pop    rbx
    0x226fd11: pop    r14
    0x226fd13: pop    r15
    0x226fd15: ret
    0x226fd16: mov    r15,rax
    0x226fd19: mov    rdi,r14
    0x226fd1c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x226fd21: jmp    226fd26
    0x226fd23: mov    r15,rax
    0x226fd26: mov    rdi,rbx
    0x226fd29: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x226fd2e: mov    rdi,r15
    0x226fd31: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x226fce0);
}

// XP2 pending 0x226fd40
void StartingGovernment::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x226fd40: mov    DWORD PTR [rdi+0x10],esi
    0x226fd43: ret
    */
    xp2::unimplemented(0x226fd40);
}

// XP2 pending 0x226fd50
void StartingGovernment::SetIsChange(bool change) {
    /* XP2 assembly
    0x226fd50: mov    al,BYTE PTR [rdi+0x28]
    0x226fd53: and    al,0xfe
    0x226fd55: or     al,sil
    0x226fd58: mov    BYTE PTR [rdi+0x28],al
    0x226fd5b: ret
    */
    xp2::unimplemented(0x226fd50);
}

// XP2 pending 0x2280780
// XP2 pending 0x22807b0
StartingGovernment::~StartingGovernment() {
    /* XP2 assembly
    0x2280780: push   rbx
    0x2280781: mov    rbx,rdi
    0x2280784: mov    rax,QWORD PTR [rip+0x1889f6d]        # 3b0a6f8 <vtable for GameCore::Definition::StartingGovernment+0xe2e10>
    0x228078b: add    rax,0x10
    0x228078f: mov    QWORD PTR [rbx],rax
    0x2280792: lea    rdi,[rbx+0x20]
    0x2280796: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x228079b: lea    rdi,[rbx+0x18]
    0x228079f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22807a4: mov    rdi,rbx
    0x22807a7: pop    rbx
    0x22807a8: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x22807b0: push   rbx
    0x22807b1: mov    rbx,rdi
    0x22807b4: call   1e6b5a0 <GameCore::Definition::StartingGovernment::~StartingGovernment()@plt>
    0x22807b9: mov    rdi,rbx
    0x22807bc: pop    rbx
    0x22807bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2280780);
}

// XP2 pending 0x2291e70
int32_t StartingGovernment::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2291e70: mov    eax,DWORD PTR [rdi+0x10]
    0x2291e73: ret
    */
    xp2::unimplemented(0x2291e70);
}

// XP2 pending 0x2308230
void StartingGovernment::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x2308230: mov    DWORD PTR [rdi+0x14],esi
    0x2308233: ret
    */
    xp2::unimplemented(0x2308230);
}

// XP2 pending 0x231e6e0
void StartingGovernment::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231e6e0: ret
    */
    xp2::unimplemented(0x231e6e0);
}

// XP2 pending 0x23212f0
void StartingGovernment::SetEraReference(const GameCore::Definition::Era * eraReference) {
    /* XP2 assembly
    0x23212f0: mov    QWORD PTR [rdi+0x30],rsi
    0x23212f4: ret
    */
    xp2::unimplemented(0x23212f0);
}

// XP2 pending 0x2321320
void StartingGovernment::SetGovernmentReference(const GameCore::Definition::Government * governmentReference) {
    /* XP2 assembly
    0x2321320: mov    QWORD PTR [rdi+0x38],rsi
    0x2321324: ret
    */
    xp2::unimplemented(0x2321320);
}

} // namespace xp2::GameCore::Definition
