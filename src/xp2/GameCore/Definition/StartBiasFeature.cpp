#include "xp2/GameCore/Definition/StartBiasFeature.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2217c00
void StartBiasFeature::SetCivilizationType(const char * civilizationType) {
    /* XP2 assembly
    0x2217c00: push   r14
    0x2217c02: push   rbx
    0x2217c03: push   rax
    0x2217c04: mov    rbx,rsi
    0x2217c07: mov    r14,rdi
    0x2217c0a: lea    rdi,[r14+0x20]
    0x2217c0e: test   rbx,rbx
    0x2217c11: je     2217c25
    0x2217c13: mov    rsi,rbx
    0x2217c16: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2217c1b: mov    rdi,rbx
    0x2217c1e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2217c23: jmp    2217c2c
    0x2217c25: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x2217c2a: xor    eax,eax
    0x2217c2c: mov    DWORD PTR [r14+0x18],eax
    0x2217c30: add    rsp,0x8
    0x2217c34: pop    rbx
    0x2217c35: pop    r14
    0x2217c37: ret
    */
    xp2::unimplemented(0x2217c00);
}

// XP2 pending 0x2217c40
void StartBiasFeature::SetFeatureType(const char * featureType) {
    /* XP2 assembly
    0x2217c40: add    rdi,0x28
    0x2217c44: test   rsi,rsi
    0x2217c47: je     2217c4e
    0x2217c49: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2217c4e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x2217c40);
}

// XP2 pending 0x226e510
StartBiasFeature::StartBiasFeature() {
    /* XP2 assembly
    0x226e510: push   r15
    0x226e512: push   r14
    0x226e514: push   rbx
    0x226e515: mov    rbx,rdi
    0x226e518: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x226e51d: mov    rax,QWORD PTR [rip+0x18af8f4]        # 3b1de18 <vtable for GameCore::Definition::StartBiasFeature+0xf67b0>
    0x226e524: add    rax,0x10
    0x226e528: mov    QWORD PTR [rbx],rax
    0x226e52b: lea    r14,[rbx+0x20]
    0x226e52f: mov    rdi,r14
    0x226e532: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x226e537: lea    rdi,[rbx+0x28]
    0x226e53b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x226e540: pop    rbx
    0x226e541: pop    r14
    0x226e543: pop    r15
    0x226e545: ret
    0x226e546: mov    r15,rax
    0x226e549: mov    rdi,r14
    0x226e54c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x226e551: jmp    226e556
    0x226e553: mov    r15,rax
    0x226e556: mov    rdi,rbx
    0x226e559: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x226e55e: mov    rdi,r15
    0x226e561: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x226e510);
}

// XP2 pending 0x226e570
void StartBiasFeature::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x226e570: mov    DWORD PTR [rdi+0x10],esi
    0x226e573: ret
    */
    xp2::unimplemented(0x226e570);
}

// XP2 pending 0x226e580
void StartBiasFeature::SetTier(int32_t tier) {
    /* XP2 assembly
    0x226e580: mov    DWORD PTR [rdi+0x1c],esi
    0x226e583: ret
    */
    xp2::unimplemented(0x226e580);
}

// XP2 pending 0x2280450
// XP2 pending 0x2280480
StartBiasFeature::~StartBiasFeature() {
    /* XP2 assembly
    0x2280450: push   rbx
    0x2280451: mov    rbx,rdi
    0x2280454: mov    rax,QWORD PTR [rip+0x189d9bd]        # 3b1de18 <vtable for GameCore::Definition::StartBiasFeature+0xf67b0>
    0x228045b: add    rax,0x10
    0x228045f: mov    QWORD PTR [rbx],rax
    0x2280462: lea    rdi,[rbx+0x28]
    0x2280466: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x228046b: lea    rdi,[rbx+0x20]
    0x228046f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2280474: mov    rdi,rbx
    0x2280477: pop    rbx
    0x2280478: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x2280480: push   rbx
    0x2280481: mov    rbx,rdi
    0x2280484: call   1e478d0 <GameCore::Definition::StartBiasFeature::~StartBiasFeature()@plt>
    0x2280489: mov    rdi,rbx
    0x228048c: pop    rbx
    0x228048d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2280450);
}

// XP2 pending 0x228a220
int32_t StartBiasFeature::GetDatabaseRowId() const {
    /* XP2 assembly
    0x228a220: mov    eax,DWORD PTR [rdi+0x10]
    0x228a223: ret
    */
    xp2::unimplemented(0x228a220);
}

// XP2 pending 0x23054a0
void StartBiasFeature::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x23054a0: mov    DWORD PTR [rdi+0x14],esi
    0x23054a3: ret
    */
    xp2::unimplemented(0x23054a0);
}

// XP2 pending 0x231e450
void StartBiasFeature::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231e450: ret
    */
    xp2::unimplemented(0x231e450);
}

// XP2 pending 0x2320f90
void StartBiasFeature::SetCivilizationReference(const GameCore::Definition::Civilization * civilizationReference) {
    /* XP2 assembly
    0x2320f90: mov    QWORD PTR [rdi+0x30],rsi
    0x2320f94: ret
    */
    xp2::unimplemented(0x2320f90);
}

// XP2 pending 0x2320fc0
void StartBiasFeature::SetFeatureReference(const GameCore::Definition::Feature * featureReference) {
    /* XP2 assembly
    0x2320fc0: mov    QWORD PTR [rdi+0x38],rsi
    0x2320fc4: ret
    */
    xp2::unimplemented(0x2320fc0);
}

} // namespace xp2::GameCore::Definition
