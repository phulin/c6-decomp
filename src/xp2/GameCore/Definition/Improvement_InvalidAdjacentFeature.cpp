#include "xp2/GameCore/Definition/Improvement_InvalidAdjacentFeature.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2200030
void Improvement_InvalidAdjacentFeature::SetFeatureType(const char * featureType) {
    /* XP2 assembly
    0x2200030: add    rdi,0x18
    0x2200034: test   rsi,rsi
    0x2200037: je     220003e
    0x2200039: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x220003e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x2200030);
}

// XP2 pending 0x2200050
void Improvement_InvalidAdjacentFeature::SetImprovementType(const char * improvementType) {
    /* XP2 assembly
    0x2200050: add    rdi,0x20
    0x2200054: test   rsi,rsi
    0x2200057: je     220005e
    0x2200059: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x220005e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x2200050);
}

// XP2 pending 0x223bde0
Improvement_InvalidAdjacentFeature::Improvement_InvalidAdjacentFeature() {
    /* XP2 assembly
    0x223bde0: push   r15
    0x223bde2: push   r14
    0x223bde4: push   rbx
    0x223bde5: mov    rbx,rdi
    0x223bde8: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x223bded: mov    rax,QWORD PTR [rip+0x18e102c]        # 3b1ce20 <vtable for GameCore::Definition::Improvement_InvalidAdjacentFeature+0xf7378>
    0x223bdf4: add    rax,0x10
    0x223bdf8: mov    QWORD PTR [rbx],rax
    0x223bdfb: lea    r14,[rbx+0x18]
    0x223bdff: mov    rdi,r14
    0x223be02: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x223be07: lea    rdi,[rbx+0x20]
    0x223be0b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x223be10: pop    rbx
    0x223be11: pop    r14
    0x223be13: pop    r15
    0x223be15: ret
    0x223be16: mov    r15,rax
    0x223be19: mov    rdi,r14
    0x223be1c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x223be21: jmp    223be26
    0x223be23: mov    r15,rax
    0x223be26: mov    rdi,rbx
    0x223be29: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x223be2e: mov    rdi,r15
    0x223be31: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x223bde0);
}

// XP2 pending 0x223be40
void Improvement_InvalidAdjacentFeature::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x223be40: mov    DWORD PTR [rdi+0x10],esi
    0x223be43: ret
    */
    xp2::unimplemented(0x223be40);
}

// XP2 pending 0x227d6d0
// XP2 pending 0x227d700
Improvement_InvalidAdjacentFeature::~Improvement_InvalidAdjacentFeature() {
    /* XP2 assembly
    0x227d6d0: push   rbx
    0x227d6d1: mov    rbx,rdi
    0x227d6d4: mov    rax,QWORD PTR [rip+0x189f745]        # 3b1ce20 <vtable for GameCore::Definition::Improvement_InvalidAdjacentFeature+0xf7378>
    0x227d6db: add    rax,0x10
    0x227d6df: mov    QWORD PTR [rbx],rax
    0x227d6e2: lea    rdi,[rbx+0x20]
    0x227d6e6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227d6eb: lea    rdi,[rbx+0x18]
    0x227d6ef: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227d6f4: mov    rdi,rbx
    0x227d6f7: pop    rbx
    0x227d6f8: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227d700: push   rbx
    0x227d701: mov    rbx,rdi
    0x227d704: call   1ec5030 <GameCore::Definition::Improvement_InvalidAdjacentFeature::~Improvement_InvalidAdjacentFeature()@plt>
    0x227d709: mov    rdi,rbx
    0x227d70c: pop    rbx
    0x227d70d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x227d6d0);
}

// XP2 pending 0x2297430
int32_t Improvement_InvalidAdjacentFeature::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2297430: mov    eax,DWORD PTR [rdi+0x10]
    0x2297433: ret
    */
    xp2::unimplemented(0x2297430);
}

// XP2 pending 0x2298b50
void Improvement_InvalidAdjacentFeature::SetFeatureReference(const GameCore::Definition::Feature * featureReference) {
    /* XP2 assembly
    0x2298b50: mov    QWORD PTR [rdi+0x28],rsi
    0x2298b54: ret
    */
    xp2::unimplemented(0x2298b50);
}

// XP2 pending 0x2298b80
void Improvement_InvalidAdjacentFeature::SetImprovementReference(const GameCore::Definition::Improvement * improvementReference) {
    /* XP2 assembly
    0x2298b80: mov    QWORD PTR [rdi+0x30],rsi
    0x2298b84: ret
    */
    xp2::unimplemented(0x2298b80);
}

// XP2 pending 0x22de690
void Improvement_InvalidAdjacentFeature::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22de690: mov    DWORD PTR [rdi+0x14],esi
    0x22de693: ret
    */
    xp2::unimplemented(0x22de690);
}

// XP2 pending 0x231ca80
void Improvement_InvalidAdjacentFeature::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231ca80: ret
    */
    xp2::unimplemented(0x231ca80);
}

} // namespace xp2::GameCore::Definition
