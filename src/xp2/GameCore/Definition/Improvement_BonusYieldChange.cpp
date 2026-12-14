#include "xp2/GameCore/Definition/Improvement_BonusYieldChange.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21ffd70
void Improvement_BonusYieldChange::SetImprovementType(const char * improvementType) {
    /* XP2 assembly
    0x21ffd70: add    rdi,0x20
    0x21ffd74: test   rsi,rsi
    0x21ffd77: je     21ffd7e
    0x21ffd79: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21ffd7e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x21ffd70);
}

// XP2 pending 0x21ffd90
void Improvement_BonusYieldChange::SetPrereqCivic(const char * prereqCivic) {
    /* XP2 assembly
    0x21ffd90: push   r14
    0x21ffd92: push   rbx
    0x21ffd93: push   rax
    0x21ffd94: mov    rbx,rdi
    0x21ffd97: test   rsi,rsi
    0x21ffd9a: je     21ffdc6
    0x21ffd9c: mov    r14,rsp
    0x21ffd9f: mov    rdi,r14
    0x21ffda2: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21ffda7: add    rbx,0x30
    0x21ffdab: mov    rdi,rbx
    0x21ffdae: mov    rsi,r14
    0x21ffdb1: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21ffdb6: mov    rdi,rsp
    0x21ffdb9: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21ffdbe: add    rsp,0x8
    0x21ffdc2: pop    rbx
    0x21ffdc3: pop    r14
    0x21ffdc5: ret
    0x21ffdc6: add    rbx,0x30
    0x21ffdca: mov    rdi,rbx
    0x21ffdcd: add    rsp,0x8
    0x21ffdd1: pop    rbx
    0x21ffdd2: pop    r14
    0x21ffdd4: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21ffdd9: mov    rbx,rax
    0x21ffddc: mov    rdi,rsp
    0x21ffddf: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21ffde4: mov    rdi,rbx
    0x21ffde7: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21ffd90);
}

// XP2 pending 0x21ffdf0
void Improvement_BonusYieldChange::SetPrereqTech(const char * prereqTech) {
    /* XP2 assembly
    0x21ffdf0: push   r14
    0x21ffdf2: push   rbx
    0x21ffdf3: push   rax
    0x21ffdf4: mov    rbx,rdi
    0x21ffdf7: test   rsi,rsi
    0x21ffdfa: je     21ffe26
    0x21ffdfc: mov    r14,rsp
    0x21ffdff: mov    rdi,r14
    0x21ffe02: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21ffe07: add    rbx,0x40
    0x21ffe0b: mov    rdi,rbx
    0x21ffe0e: mov    rsi,r14
    0x21ffe11: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21ffe16: mov    rdi,rsp
    0x21ffe19: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21ffe1e: add    rsp,0x8
    0x21ffe22: pop    rbx
    0x21ffe23: pop    r14
    0x21ffe25: ret
    0x21ffe26: add    rbx,0x40
    0x21ffe2a: mov    rdi,rbx
    0x21ffe2d: add    rsp,0x8
    0x21ffe31: pop    rbx
    0x21ffe32: pop    r14
    0x21ffe34: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21ffe39: mov    rbx,rax
    0x21ffe3c: mov    rdi,rsp
    0x21ffe3f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21ffe44: mov    rdi,rbx
    0x21ffe47: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21ffdf0);
}

// XP2 pending 0x21ffe50
void Improvement_BonusYieldChange::SetYieldType(const char * yieldType) {
    /* XP2 assembly
    0x21ffe50: add    rdi,0x28
    0x21ffe54: test   rsi,rsi
    0x21ffe57: je     21ffe5e
    0x21ffe59: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21ffe5e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x21ffe50);
}

// XP2 pending 0x223b920
Improvement_BonusYieldChange::Improvement_BonusYieldChange() {
    /* XP2 assembly
    0x223b920: push   r15
    0x223b922: push   r14
    0x223b924: push   r13
    0x223b926: push   r12
    0x223b928: push   rbx
    0x223b929: mov    rbx,rdi
    0x223b92c: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x223b931: mov    rax,QWORD PTR [rip+0x18d7108]        # 3b12a40 <vtable for GameCore::Definition::Improvement_BonusYieldChange+0xecfd8>
    0x223b938: add    rax,0x10
    0x223b93c: mov    QWORD PTR [rbx],rax
    0x223b93f: lea    r14,[rbx+0x20]
    0x223b943: mov    rdi,r14
    0x223b946: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x223b94b: lea    r15,[rbx+0x28]
    0x223b94f: mov    rdi,r15
    0x223b952: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x223b957: lea    r13,[rbx+0x30]
    0x223b95b: mov    rdi,r13
    0x223b95e: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x223b963: lea    rdi,[rbx+0x40]
    0x223b967: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x223b96c: pop    rbx
    0x223b96d: pop    r12
    0x223b96f: pop    r13
    0x223b971: pop    r14
    0x223b973: pop    r15
    0x223b975: ret
    0x223b976: mov    r12,rax
    0x223b979: mov    rdi,r13
    0x223b97c: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x223b981: jmp    223b986
    0x223b983: mov    r12,rax
    0x223b986: mov    rdi,r15
    0x223b989: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x223b98e: jmp    223b993
    0x223b990: mov    r12,rax
    0x223b993: mov    rdi,r14
    0x223b996: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x223b99b: jmp    223b9a0
    0x223b99d: mov    r12,rax
    0x223b9a0: mov    rdi,rbx
    0x223b9a3: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x223b9a8: mov    rdi,r12
    0x223b9ab: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x223b920);
}

// XP2 pending 0x223b9b0
void Improvement_BonusYieldChange::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x223b9b0: mov    DWORD PTR [rdi+0x10],esi
    0x223b9b3: ret
    */
    xp2::unimplemented(0x223b9b0);
}

// XP2 pending 0x223b9c0
void Improvement_BonusYieldChange::SetBonusYieldChange(int32_t bonusYieldChange) {
    /* XP2 assembly
    0x223b9c0: mov    DWORD PTR [rdi+0x18],esi
    0x223b9c3: ret
    */
    xp2::unimplemented(0x223b9c0);
}

// XP2 pending 0x223b9d0
void Improvement_BonusYieldChange::SetId(int32_t id) {
    /* XP2 assembly
    0x223b9d0: mov    DWORD PTR [rdi+0x1c],esi
    0x223b9d3: ret
    */
    xp2::unimplemented(0x223b9d0);
}

// XP2 pending 0x227d670
// XP2 pending 0x227d6b0
Improvement_BonusYieldChange::~Improvement_BonusYieldChange() {
    /* XP2 assembly
    0x227d670: push   rbx
    0x227d671: mov    rbx,rdi
    0x227d674: mov    rax,QWORD PTR [rip+0x18953c5]        # 3b12a40 <vtable for GameCore::Definition::Improvement_BonusYieldChange+0xecfd8>
    0x227d67b: add    rax,0x10
    0x227d67f: mov    QWORD PTR [rbx],rax
    0x227d682: lea    rdi,[rbx+0x40]
    0x227d686: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227d68b: lea    rdi,[rbx+0x30]
    0x227d68f: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227d694: lea    rdi,[rbx+0x28]
    0x227d698: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227d69d: lea    rdi,[rbx+0x20]
    0x227d6a1: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227d6a6: mov    rdi,rbx
    0x227d6a9: pop    rbx
    0x227d6aa: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227d6b0: push   rbx
    0x227d6b1: mov    rbx,rdi
    0x227d6b4: call   1e153f0 <GameCore::Definition::Improvement_BonusYieldChange::~Improvement_BonusYieldChange()@plt>
    0x227d6b9: mov    rdi,rbx
    0x227d6bc: pop    rbx
    0x227d6bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x227d670);
}

// XP2 pending 0x22970b0
int32_t Improvement_BonusYieldChange::GetDatabaseRowId() const {
    /* XP2 assembly
    0x22970b0: mov    eax,DWORD PTR [rdi+0x10]
    0x22970b3: ret
    */
    xp2::unimplemented(0x22970b0);
}

// XP2 pending 0x2298a70
void Improvement_BonusYieldChange::SetImprovementReference(const GameCore::Definition::Improvement * improvementReference) {
    /* XP2 assembly
    0x2298a70: mov    QWORD PTR [rdi+0x50],rsi
    0x2298a74: ret
    */
    xp2::unimplemented(0x2298a70);
}

// XP2 pending 0x2298aa0
void Improvement_BonusYieldChange::SetPrereqCivicReference(const GameCore::Definition::Civic * prereqCivicReference) {
    /* XP2 assembly
    0x2298aa0: mov    QWORD PTR [rdi+0x58],rsi
    0x2298aa4: ret
    */
    xp2::unimplemented(0x2298aa0);
}

// XP2 pending 0x2298ad0
void Improvement_BonusYieldChange::SetPrereqTechReference(const GameCore::Definition::Technology * prereqTechReference) {
    /* XP2 assembly
    0x2298ad0: mov    QWORD PTR [rdi+0x60],rsi
    0x2298ad4: ret
    */
    xp2::unimplemented(0x2298ad0);
}

// XP2 pending 0x2298b00
void Improvement_BonusYieldChange::SetYieldReference(const GameCore::Definition::Yield * yieldReference) {
    /* XP2 assembly
    0x2298b00: mov    QWORD PTR [rdi+0x68],rsi
    0x2298b04: ret
    */
    xp2::unimplemented(0x2298b00);
}

// XP2 pending 0x22de390
void Improvement_BonusYieldChange::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22de390: mov    DWORD PTR [rdi+0x14],esi
    0x22de393: ret
    */
    xp2::unimplemented(0x22de390);
}

// XP2 pending 0x231ca70
void Improvement_BonusYieldChange::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231ca70: ret
    */
    xp2::unimplemented(0x231ca70);
}

} // namespace xp2::GameCore::Definition
