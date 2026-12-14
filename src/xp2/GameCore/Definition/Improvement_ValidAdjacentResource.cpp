#include "xp2/GameCore/Definition/Improvement_ValidAdjacentResource.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2200540
void Improvement_ValidAdjacentResource::SetImprovementType(const char * improvementType) {
    /* XP2 assembly
    0x2200540: add    rdi,0x18
    0x2200544: test   rsi,rsi
    0x2200547: je     220054e
    0x2200549: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x220054e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x2200540);
}

// XP2 pending 0x2200560
void Improvement_ValidAdjacentResource::SetResourceType(const char * resourceType) {
    /* XP2 assembly
    0x2200560: add    rdi,0x20
    0x2200564: test   rsi,rsi
    0x2200567: je     220056e
    0x2200569: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x220056e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x2200560);
}

// XP2 pending 0x223c470
Improvement_ValidAdjacentResource::Improvement_ValidAdjacentResource() {
    /* XP2 assembly
    0x223c470: push   r15
    0x223c472: push   r14
    0x223c474: push   rbx
    0x223c475: mov    rbx,rdi
    0x223c478: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x223c47d: mov    rax,QWORD PTR [rip+0x18dd10c]        # 3b19590 <vtable for GameCore::Definition::Improvement_ValidAdjacentResource+0xf3a28>
    0x223c484: add    rax,0x10
    0x223c488: mov    QWORD PTR [rbx],rax
    0x223c48b: lea    r14,[rbx+0x18]
    0x223c48f: mov    rdi,r14
    0x223c492: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x223c497: lea    rdi,[rbx+0x20]
    0x223c49b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x223c4a0: pop    rbx
    0x223c4a1: pop    r14
    0x223c4a3: pop    r15
    0x223c4a5: ret
    0x223c4a6: mov    r15,rax
    0x223c4a9: mov    rdi,r14
    0x223c4ac: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x223c4b1: jmp    223c4b6
    0x223c4b3: mov    r15,rax
    0x223c4b6: mov    rdi,rbx
    0x223c4b9: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x223c4be: mov    rdi,r15
    0x223c4c1: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x223c470);
}

// XP2 pending 0x223c4d0
void Improvement_ValidAdjacentResource::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x223c4d0: mov    DWORD PTR [rdi+0x10],esi
    0x223c4d3: ret
    */
    xp2::unimplemented(0x223c4d0);
}

// XP2 pending 0x227d7d0
// XP2 pending 0x227d800
Improvement_ValidAdjacentResource::~Improvement_ValidAdjacentResource() {
    /* XP2 assembly
    0x227d7d0: push   rbx
    0x227d7d1: mov    rbx,rdi
    0x227d7d4: mov    rax,QWORD PTR [rip+0x189bdb5]        # 3b19590 <vtable for GameCore::Definition::Improvement_ValidAdjacentResource+0xf3a28>
    0x227d7db: add    rax,0x10
    0x227d7df: mov    QWORD PTR [rbx],rax
    0x227d7e2: lea    rdi,[rbx+0x20]
    0x227d7e6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227d7eb: lea    rdi,[rbx+0x18]
    0x227d7ef: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227d7f4: mov    rdi,rbx
    0x227d7f7: pop    rbx
    0x227d7f8: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227d800: push   rbx
    0x227d801: mov    rbx,rdi
    0x227d804: call   1f8fff0 <GameCore::Definition::Improvement_ValidAdjacentResource::~Improvement_ValidAdjacentResource()@plt>
    0x227d809: mov    rdi,rbx
    0x227d80c: pop    rbx
    0x227d80d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x227d7d0);
}

// XP2 pending 0x2297870
int32_t Improvement_ValidAdjacentResource::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2297870: mov    eax,DWORD PTR [rdi+0x10]
    0x2297873: ret
    */
    xp2::unimplemented(0x2297870);
}

// XP2 pending 0x2298c80
void Improvement_ValidAdjacentResource::SetImprovementReference(const GameCore::Definition::Improvement * improvementReference) {
    /* XP2 assembly
    0x2298c80: mov    QWORD PTR [rdi+0x28],rsi
    0x2298c84: ret
    */
    xp2::unimplemented(0x2298c80);
}

// XP2 pending 0x2298cb0
void Improvement_ValidAdjacentResource::SetResourceReference(const GameCore::Definition::Resource * resourceReference) {
    /* XP2 assembly
    0x2298cb0: mov    QWORD PTR [rdi+0x30],rsi
    0x2298cb4: ret
    */
    xp2::unimplemented(0x2298cb0);
}

// XP2 pending 0x22df9f0
void Improvement_ValidAdjacentResource::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22df9f0: mov    DWORD PTR [rdi+0x14],esi
    0x22df9f3: ret
    */
    xp2::unimplemented(0x22df9f0);
}

// XP2 pending 0x231cb30
void Improvement_ValidAdjacentResource::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231cb30: ret
    */
    xp2::unimplemented(0x231cb30);
}

} // namespace xp2::GameCore::Definition
