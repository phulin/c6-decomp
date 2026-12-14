#include "xp2/GameCore/Definition/PolicyModifier.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2205730
void PolicyModifier::SetModifierId(const char * modifierId) {
    /* XP2 assembly
    0x2205730: add    rdi,0x18
    0x2205734: test   rsi,rsi
    0x2205737: je     220573e
    0x2205739: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x220573e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x2205730);
}

// XP2 pending 0x2205750
void PolicyModifier::SetPolicyType(const char * policyType) {
    /* XP2 assembly
    0x2205750: add    rdi,0x20
    0x2205754: test   rsi,rsi
    0x2205757: je     220575e
    0x2205759: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x220575e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x2205750);
}

// XP2 pending 0x2241bb0
PolicyModifier::PolicyModifier() {
    /* XP2 assembly
    0x2241bb0: push   r15
    0x2241bb2: push   r14
    0x2241bb4: push   rbx
    0x2241bb5: mov    rbx,rdi
    0x2241bb8: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2241bbd: mov    rax,QWORD PTR [rip+0x18cffa4]        # 3b11b68 <vtable for GameCore::Definition::PolicyModifier+0xeb480>
    0x2241bc4: add    rax,0x10
    0x2241bc8: mov    QWORD PTR [rbx],rax
    0x2241bcb: lea    r14,[rbx+0x18]
    0x2241bcf: mov    rdi,r14
    0x2241bd2: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2241bd7: lea    rdi,[rbx+0x20]
    0x2241bdb: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2241be0: pop    rbx
    0x2241be1: pop    r14
    0x2241be3: pop    r15
    0x2241be5: ret
    0x2241be6: mov    r15,rax
    0x2241be9: mov    rdi,r14
    0x2241bec: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2241bf1: jmp    2241bf6
    0x2241bf3: mov    r15,rax
    0x2241bf6: mov    rdi,rbx
    0x2241bf9: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2241bfe: mov    rdi,r15
    0x2241c01: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2241bb0);
}

// XP2 pending 0x2241c10
void PolicyModifier::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x2241c10: mov    DWORD PTR [rdi+0x10],esi
    0x2241c13: ret
    */
    xp2::unimplemented(0x2241c10);
}

// XP2 pending 0x227e940
// XP2 pending 0x227e970
PolicyModifier::~PolicyModifier() {
    /* XP2 assembly
    0x227e940: push   rbx
    0x227e941: mov    rbx,rdi
    0x227e944: mov    rax,QWORD PTR [rip+0x189321d]        # 3b11b68 <vtable for GameCore::Definition::PolicyModifier+0xeb480>
    0x227e94b: add    rax,0x10
    0x227e94f: mov    QWORD PTR [rbx],rax
    0x227e952: lea    rdi,[rbx+0x20]
    0x227e956: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227e95b: lea    rdi,[rbx+0x18]
    0x227e95f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227e964: mov    rdi,rbx
    0x227e967: pop    rbx
    0x227e968: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227e970: push   rbx
    0x227e971: mov    rbx,rdi
    0x227e974: call   1f33d00 <GameCore::Definition::PolicyModifier::~PolicyModifier()@plt>
    0x227e979: mov    rdi,rbx
    0x227e97c: pop    rbx
    0x227e97d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x227e940);
}

// XP2 pending 0x229a7e0
int32_t PolicyModifier::GetDatabaseRowId() const {
    /* XP2 assembly
    0x229a7e0: mov    eax,DWORD PTR [rdi+0x10]
    0x229a7e3: ret
    */
    xp2::unimplemented(0x229a7e0);
}

// XP2 pending 0x22f0b30
void PolicyModifier::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22f0b30: mov    DWORD PTR [rdi+0x14],esi
    0x22f0b33: ret
    */
    xp2::unimplemented(0x22f0b30);
}

// XP2 pending 0x231d520
void PolicyModifier::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231d520: ret
    */
    xp2::unimplemented(0x231d520);
}

} // namespace xp2::GameCore::Definition
