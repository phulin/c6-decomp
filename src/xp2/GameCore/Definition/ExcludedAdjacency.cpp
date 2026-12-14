#include "xp2/GameCore/Definition/ExcludedAdjacency.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21f82f0
void ExcludedAdjacency::SetTraitType(const char * traitType) {
    /* XP2 assembly
    0x21f82f0: add    rdi,0x18
    0x21f82f4: test   rsi,rsi
    0x21f82f7: je     21f82fe
    0x21f82f9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f82fe: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x21f82f0);
}

// XP2 pending 0x21f8310
void ExcludedAdjacency::SetYieldChangeId(const char * yieldChangeId) {
    /* XP2 assembly
    0x21f8310: add    rdi,0x20
    0x21f8314: test   rsi,rsi
    0x21f8317: je     21f831e
    0x21f8319: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f831e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x21f8310);
}

// XP2 pending 0x2232fb0
ExcludedAdjacency::ExcludedAdjacency() {
    /* XP2 assembly
    0x2232fb0: push   r15
    0x2232fb2: push   r14
    0x2232fb4: push   rbx
    0x2232fb5: mov    rbx,rdi
    0x2232fb8: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2232fbd: mov    rax,QWORD PTR [rip+0x18d649c]        # 3b09460 <vtable for GameCore::Definition::ExcludedAdjacency+0xe4778>
    0x2232fc4: add    rax,0x10
    0x2232fc8: mov    QWORD PTR [rbx],rax
    0x2232fcb: lea    r14,[rbx+0x18]
    0x2232fcf: mov    rdi,r14
    0x2232fd2: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2232fd7: lea    rdi,[rbx+0x20]
    0x2232fdb: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2232fe0: pop    rbx
    0x2232fe1: pop    r14
    0x2232fe3: pop    r15
    0x2232fe5: ret
    0x2232fe6: mov    r15,rax
    0x2232fe9: mov    rdi,r14
    0x2232fec: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2232ff1: jmp    2232ff6
    0x2232ff3: mov    r15,rax
    0x2232ff6: mov    rdi,rbx
    0x2232ff9: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2232ffe: mov    rdi,r15
    0x2233001: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2232fb0);
}

// XP2 pending 0x2233010
void ExcludedAdjacency::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x2233010: mov    DWORD PTR [rdi+0x10],esi
    0x2233013: ret
    */
    xp2::unimplemented(0x2233010);
}

// XP2 pending 0x227bb00
// XP2 pending 0x227bb30
ExcludedAdjacency::~ExcludedAdjacency() {
    /* XP2 assembly
    0x227bb00: push   rbx
    0x227bb01: mov    rbx,rdi
    0x227bb04: mov    rax,QWORD PTR [rip+0x188d955]        # 3b09460 <vtable for GameCore::Definition::ExcludedAdjacency+0xe4778>
    0x227bb0b: add    rax,0x10
    0x227bb0f: mov    QWORD PTR [rbx],rax
    0x227bb12: lea    rdi,[rbx+0x20]
    0x227bb16: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227bb1b: lea    rdi,[rbx+0x18]
    0x227bb1f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227bb24: mov    rdi,rbx
    0x227bb27: pop    rbx
    0x227bb28: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227bb30: push   rbx
    0x227bb31: mov    rbx,rdi
    0x227bb34: call   1e75290 <GameCore::Definition::ExcludedAdjacency::~ExcludedAdjacency()@plt>
    0x227bb39: mov    rdi,rbx
    0x227bb3c: pop    rbx
    0x227bb3d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x227bb00);
}

// XP2 pending 0x2292820
int32_t ExcludedAdjacency::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2292820: mov    eax,DWORD PTR [rdi+0x10]
    0x2292823: ret
    */
    xp2::unimplemented(0x2292820);
}

// XP2 pending 0x2292840
void ExcludedAdjacency::SetTraitReference(const GameCore::Definition::Trait * traitReference) {
    /* XP2 assembly
    0x2292840: mov    QWORD PTR [rdi+0x28],rsi
    0x2292844: ret
    */
    xp2::unimplemented(0x2292840);
}

// XP2 pending 0x22c9ce0
void ExcludedAdjacency::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22c9ce0: mov    DWORD PTR [rdi+0x14],esi
    0x22c9ce3: ret
    */
    xp2::unimplemented(0x22c9ce0);
}

// XP2 pending 0x231be90
void ExcludedAdjacency::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231be90: ret
    */
    xp2::unimplemented(0x231be90);
}

} // namespace xp2::GameCore::Definition
