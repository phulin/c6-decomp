#include "xp2/GameCore/Definition/ExcludedGreatPersonClass.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21f8510
void ExcludedGreatPersonClass::SetGreatPersonClassType(const char * greatPersonClassType) {
    /* XP2 assembly
    0x21f8510: add    rdi,0x18
    0x21f8514: test   rsi,rsi
    0x21f8517: je     21f851e
    0x21f8519: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f851e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x21f8510);
}

// XP2 pending 0x21f8530
void ExcludedGreatPersonClass::SetTraitType(const char * traitType) {
    /* XP2 assembly
    0x21f8530: add    rdi,0x20
    0x21f8534: test   rsi,rsi
    0x21f8537: je     21f853e
    0x21f8539: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f853e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x21f8530);
}

// XP2 pending 0x2233290
ExcludedGreatPersonClass::ExcludedGreatPersonClass() {
    /* XP2 assembly
    0x2233290: push   r15
    0x2233292: push   r14
    0x2233294: push   rbx
    0x2233295: mov    rbx,rdi
    0x2233298: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x223329d: mov    rax,QWORD PTR [rip+0x18e261c]        # 3b158c0 <vtable for GameCore::Definition::ExcludedGreatPersonClass+0xf0b58>
    0x22332a4: add    rax,0x10
    0x22332a8: mov    QWORD PTR [rbx],rax
    0x22332ab: lea    r14,[rbx+0x18]
    0x22332af: mov    rdi,r14
    0x22332b2: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x22332b7: lea    rdi,[rbx+0x20]
    0x22332bb: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x22332c0: pop    rbx
    0x22332c1: pop    r14
    0x22332c3: pop    r15
    0x22332c5: ret
    0x22332c6: mov    r15,rax
    0x22332c9: mov    rdi,r14
    0x22332cc: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22332d1: jmp    22332d6
    0x22332d3: mov    r15,rax
    0x22332d6: mov    rdi,rbx
    0x22332d9: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x22332de: mov    rdi,r15
    0x22332e1: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2233290);
}

// XP2 pending 0x22332f0
void ExcludedGreatPersonClass::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x22332f0: mov    DWORD PTR [rdi+0x10],esi
    0x22332f3: ret
    */
    xp2::unimplemented(0x22332f0);
}

// XP2 pending 0x227bba0
// XP2 pending 0x227bbd0
ExcludedGreatPersonClass::~ExcludedGreatPersonClass() {
    /* XP2 assembly
    0x227bba0: push   rbx
    0x227bba1: mov    rbx,rdi
    0x227bba4: mov    rax,QWORD PTR [rip+0x1899d15]        # 3b158c0 <vtable for GameCore::Definition::ExcludedGreatPersonClass+0xf0b58>
    0x227bbab: add    rax,0x10
    0x227bbaf: mov    QWORD PTR [rbx],rax
    0x227bbb2: lea    rdi,[rbx+0x20]
    0x227bbb6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227bbbb: lea    rdi,[rbx+0x18]
    0x227bbbf: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227bbc4: mov    rdi,rbx
    0x227bbc7: pop    rbx
    0x227bbc8: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227bbd0: push   rbx
    0x227bbd1: mov    rbx,rdi
    0x227bbd4: call   1fac900 <GameCore::Definition::ExcludedGreatPersonClass::~ExcludedGreatPersonClass()@plt>
    0x227bbd9: mov    rdi,rbx
    0x227bbdc: pop    rbx
    0x227bbdd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x227bba0);
}

// XP2 pending 0x22928d0
int32_t ExcludedGreatPersonClass::GetDatabaseRowId() const {
    /* XP2 assembly
    0x22928d0: mov    eax,DWORD PTR [rdi+0x10]
    0x22928d3: ret
    */
    xp2::unimplemented(0x22928d0);
}

// XP2 pending 0x22928f0
void ExcludedGreatPersonClass::SetTraitReference(const GameCore::Definition::Trait * traitReference) {
    /* XP2 assembly
    0x22928f0: mov    QWORD PTR [rdi+0x28],rsi
    0x22928f4: ret
    */
    xp2::unimplemented(0x22928f0);
}

// XP2 pending 0x22ca2e0
void ExcludedGreatPersonClass::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22ca2e0: mov    DWORD PTR [rdi+0x14],esi
    0x22ca2e3: ret
    */
    xp2::unimplemented(0x22ca2e0);
}

// XP2 pending 0x231beb0
void ExcludedGreatPersonClass::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231beb0: ret
    */
    xp2::unimplemented(0x231beb0);
}

} // namespace xp2::GameCore::Definition
