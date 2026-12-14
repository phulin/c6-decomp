#include "GameCore/Definition/happiness.hpp"

namespace GameCore::Definition {

// XP2 pending 0x21fe3b0
void Happiness::SetHappinessType(const char * happinessType) {
    /* XP2 assembly
    0x21fe3b0: push   r14
    0x21fe3b2: push   rbx
    0x21fe3b3: push   rax
    0x21fe3b4: mov    rbx,rsi
    0x21fe3b7: mov    r14,rdi
    0x21fe3ba: lea    rdi,[r14+0x40]
    0x21fe3be: test   rbx,rbx
    0x21fe3c1: je     21fe3d5
    0x21fe3c3: mov    rsi,rbx
    0x21fe3c6: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21fe3cb: mov    rdi,rbx
    0x21fe3ce: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21fe3d3: jmp    21fe3dc
    0x21fe3d5: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21fe3da: xor    eax,eax
    0x21fe3dc: mov    DWORD PTR [r14+0x18],eax
    0x21fe3e0: add    rsp,0x8
    0x21fe3e4: pop    rbx
    0x21fe3e5: pop    r14
    0x21fe3e7: ret
    */
    ::xp2::unimplemented(0x21fe3b0);
}

// XP2 pending 0x21fe3f0
void Happiness::SetName(const char * name) {
    /* XP2 assembly
    0x21fe3f0: add    rdi,0x48
    0x21fe3f4: test   rsi,rsi
    0x21fe3f7: je     21fe3fe
    0x21fe3f9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21fe3fe: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    ::xp2::unimplemented(0x21fe3f0);
}

// XP2 pending 0x22397c0
void Happiness::Construct() {
    /* XP2 assembly
    0x22397c0: push   r15
    0x22397c2: push   r14
    0x22397c4: push   rbx
    0x22397c5: mov    rbx,rdi
    0x22397c8: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x22397cd: mov    rax,QWORD PTR [rip+0x18d4b3c]        # 3b0e310 <vtable for GameCore::Definition::Happiness+0xe8a68>
    0x22397d4: add    rax,0x10
    0x22397d8: mov    QWORD PTR [rbx],rax
    0x22397db: lea    rdi,[rbx+0x20]
    0x22397df: call   1f3cd60 <GameCore::Optional<int>::Optional()@plt>
    0x22397e4: lea    rdi,[rbx+0x28]
    0x22397e8: call   1f3cd60 <GameCore::Optional<int>::Optional()@plt>
    0x22397ed: lea    rdi,[rbx+0x30]
    0x22397f1: call   1f2af20 <GameCore::Optional<float>::Optional()@plt>
    0x22397f6: lea    rdi,[rbx+0x38]
    0x22397fa: call   1f2af20 <GameCore::Optional<float>::Optional()@plt>
    0x22397ff: lea    r14,[rbx+0x40]
    0x2239803: mov    rdi,r14
    0x2239806: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x223980b: lea    rdi,[rbx+0x48]
    0x223980f: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2239814: pop    rbx
    0x2239815: pop    r14
    0x2239817: pop    r15
    0x2239819: ret
    0x223981a: mov    r15,rax
    0x223981d: mov    rdi,r14
    0x2239820: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2239825: jmp    223982a
    0x2239827: mov    r15,rax
    0x223982a: mov    rdi,rbx
    0x223982d: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2239832: mov    rdi,r15
    0x2239835: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x22397c0);
}

// XP2 pending 0x2239840
void Happiness::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x2239840: mov    DWORD PTR [rdi+0x10],esi
    0x2239843: ret
    */
    ::xp2::unimplemented(0x2239840);
}

// XP2 pending 0x2239850
void Happiness::SetGrowthModifier(const ::xp2::Type<"GameCore::Optional<float>"> & growthModifier) {
    /* XP2 assembly
    0x2239850: add    rdi,0x30
    0x2239854: jmp    1f11640 <GameCore::Optional<float>::operator=(GameCore::Optional<float> const&)@plt>
    */
    ::xp2::unimplemented(0x2239850);
}

// XP2 pending 0x2239880
void Happiness::SetMaximumAmenityScore(const ::xp2::Type<"GameCore::Optional<int>"> & maximumAmenityScore) {
    /* XP2 assembly
    0x2239880: add    rdi,0x20
    0x2239884: jmp    1faccc0 <GameCore::Optional<int>::operator=(GameCore::Optional<int> const&)@plt>
    */
    ::xp2::unimplemented(0x2239880);
}

// XP2 pending 0x2239890
void Happiness::SetMinimumAmenityScore(const ::xp2::Type<"GameCore::Optional<int>"> & minimumAmenityScore) {
    /* XP2 assembly
    0x2239890: add    rdi,0x28
    0x2239894: jmp    1faccc0 <GameCore::Optional<int>::operator=(GameCore::Optional<int> const&)@plt>
    */
    ::xp2::unimplemented(0x2239890);
}

// XP2 pending 0x22398a0
void Happiness::SetNonFoodYieldModifier(const ::xp2::Type<"GameCore::Optional<float>"> & nonFoodYieldModifier) {
    /* XP2 assembly
    0x22398a0: add    rdi,0x38
    0x22398a4: jmp    1f11640 <GameCore::Optional<float>::operator=(GameCore::Optional<float> const&)@plt>
    */
    ::xp2::unimplemented(0x22398a0);
}

// XP2 pending 0x22398b0
void Happiness::SetRebellionPoints(int32_t rebellionPoints) {
    /* XP2 assembly
    0x22398b0: mov    DWORD PTR [rdi+0x1c],esi
    0x22398b3: ret
    */
    ::xp2::unimplemented(0x22398b0);
}

// XP2 pending 0x227d0f0
// XP2 pending 0x227d120
void Happiness::Destruct() {
    /* XP2 assembly
    0x227d0f0: push   rbx
    0x227d0f1: mov    rbx,rdi
    0x227d0f4: mov    rax,QWORD PTR [rip+0x1891215]        # 3b0e310 <vtable for GameCore::Definition::Happiness+0xe8a68>
    0x227d0fb: add    rax,0x10
    0x227d0ff: mov    QWORD PTR [rbx],rax
    0x227d102: lea    rdi,[rbx+0x48]
    0x227d106: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227d10b: lea    rdi,[rbx+0x40]
    0x227d10f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227d114: mov    rdi,rbx
    0x227d117: pop    rbx
    0x227d118: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227d120: push   rbx
    0x227d121: mov    rbx,rdi
    0x227d124: call   1e1c190 <GameCore::Definition::Happiness::~Happiness()@plt>
    0x227d129: mov    rdi,rbx
    0x227d12c: pop    rbx
    0x227d12d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x227d0f0);
}

// XP2 pending 0x22dba10
void Happiness::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22dba10: mov    DWORD PTR [rdi+0x14],esi
    0x22dba13: ret
    */
    ::xp2::unimplemented(0x22dba10);
}

// XP2 pending 0x231c940
void Happiness::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231c940: push   r14
    0x231c942: push   rbx
    0x231c943: push   rax
    0x231c944: mov    r14,rsi
    0x231c947: mov    rbx,rdi
    0x231c94a: call   1e60fa0 <GameCore::Definition::Happiness::GetTypeName() const@plt>
    0x231c94f: mov    rdi,rbx
    0x231c952: mov    rsi,r14
    0x231c955: mov    rdx,rax
    0x231c958: add    rsp,0x8
    0x231c95c: pop    rbx
    0x231c95d: pop    r14
    0x231c95f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    ::xp2::unimplemented(0x231c940);
}

// XP2 pending 0x2907630
const char * Happiness::GetHappinessType() const {
    /* XP2 assembly
    0x2907630: add    rdi,0x40
    0x2907634: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    ::xp2::unimplemented(0x2907630);
}

// XP2 pending 0x295d400
const char * Happiness::GetName() const {
    /* XP2 assembly
    0x295d400: add    rdi,0x48
    0x295d404: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    ::xp2::unimplemented(0x295d400);
}

} // namespace GameCore::Definition
