#include "GameCore/Definition/governor_replace.hpp"

namespace GameCore::Definition {

// XP2 pending 0x21fbfe0
void GovernorReplace::SetReplacesGovernorType(const char * replacesGovernorType) {
    /* XP2 assembly
    0x21fbfe0: add    rdi,0x18
    0x21fbfe4: test   rsi,rsi
    0x21fbfe7: je     21fbfee
    0x21fbfe9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21fbfee: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    ::xp2::unimplemented(0x21fbfe0);
}

// XP2 pending 0x21fc000
void GovernorReplace::SetUniqueGovernorType(const char * uniqueGovernorType) {
    /* XP2 assembly
    0x21fc000: add    rdi,0x20
    0x21fc004: test   rsi,rsi
    0x21fc007: je     21fc00e
    0x21fc009: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21fc00e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    ::xp2::unimplemented(0x21fc000);
}

// XP2 pending 0x22373d0
void GovernorReplace::Construct() {
    /* XP2 assembly
    0x22373d0: push   r15
    0x22373d2: push   r14
    0x22373d4: push   rbx
    0x22373d5: mov    rbx,rdi
    0x22373d8: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x22373dd: mov    rax,QWORD PTR [rip+0x18d16a4]        # 3b08a88 <vtable for GameCore::Definition::GovernorReplace+0xe34e0>
    0x22373e4: add    rax,0x10
    0x22373e8: mov    QWORD PTR [rbx],rax
    0x22373eb: lea    r14,[rbx+0x18]
    0x22373ef: mov    rdi,r14
    0x22373f2: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x22373f7: lea    rdi,[rbx+0x20]
    0x22373fb: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2237400: pop    rbx
    0x2237401: pop    r14
    0x2237403: pop    r15
    0x2237405: ret
    0x2237406: mov    r15,rax
    0x2237409: mov    rdi,r14
    0x223740c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2237411: jmp    2237416
    0x2237413: mov    r15,rax
    0x2237416: mov    rdi,rbx
    0x2237419: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x223741e: mov    rdi,r15
    0x2237421: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x22373d0);
}

// XP2 pending 0x2237430
void GovernorReplace::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x2237430: mov    DWORD PTR [rdi+0x10],esi
    0x2237433: ret
    */
    ::xp2::unimplemented(0x2237430);
}

// XP2 pending 0x227cae0
// XP2 pending 0x227cb10
void GovernorReplace::Destruct() {
    /* XP2 assembly
    0x227cae0: push   rbx
    0x227cae1: mov    rbx,rdi
    0x227cae4: mov    rax,QWORD PTR [rip+0x188bf9d]        # 3b08a88 <vtable for GameCore::Definition::GovernorReplace+0xe34e0>
    0x227caeb: add    rax,0x10
    0x227caef: mov    QWORD PTR [rbx],rax
    0x227caf2: lea    rdi,[rbx+0x20]
    0x227caf6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227cafb: lea    rdi,[rbx+0x18]
    0x227caff: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227cb04: mov    rdi,rbx
    0x227cb07: pop    rbx
    0x227cb08: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227cb10: push   rbx
    0x227cb11: mov    rbx,rdi
    0x227cb14: call   1e429d0 <GameCore::Definition::GovernorReplace::~GovernorReplace()@plt>
    0x227cb19: mov    rdi,rbx
    0x227cb1c: pop    rbx
    0x227cb1d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x227cae0);
}

// XP2 pending 0x2295ae0
int32_t GovernorReplace::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2295ae0: mov    eax,DWORD PTR [rdi+0x10]
    0x2295ae3: ret
    */
    ::xp2::unimplemented(0x2295ae0);
}

// XP2 pending 0x2295b00
void GovernorReplace::SetBaseGovernorReference(const GameCore::Definition::Governor * baseGovernorReference) {
    /* XP2 assembly
    0x2295b00: mov    QWORD PTR [rdi+0x28],rsi
    0x2295b04: ret
    */
    ::xp2::unimplemented(0x2295b00);
}

// XP2 pending 0x2295b30
void GovernorReplace::SetReplacementGovernorReference(const GameCore::Definition::Governor * replacementGovernorReference) {
    /* XP2 assembly
    0x2295b30: mov    QWORD PTR [rdi+0x30],rsi
    0x2295b34: ret
    */
    ::xp2::unimplemented(0x2295b30);
}

// XP2 pending 0x22d74f0
void GovernorReplace::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22d74f0: mov    DWORD PTR [rdi+0x14],esi
    0x22d74f3: ret
    */
    ::xp2::unimplemented(0x22d74f0);
}

// XP2 pending 0x231c6c0
void GovernorReplace::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231c6c0: ret
    */
    ::xp2::unimplemented(0x231c6c0);
}

} // namespace GameCore::Definition
