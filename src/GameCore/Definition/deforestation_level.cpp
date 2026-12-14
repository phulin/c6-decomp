#include "GameCore/Definition/deforestation_level.hpp"

namespace GameCore::Definition {

// XP2 pending 0x21f20e0
void DeforestationLevel::SetDeforestationType(const char * deforestationType) {
    /* XP2 assembly
    0x21f20e0: push   r14
    0x21f20e2: push   rbx
    0x21f20e3: push   rax
    0x21f20e4: mov    rbx,rsi
    0x21f20e7: mov    r14,rdi
    0x21f20ea: lea    rdi,[r14+0x28]
    0x21f20ee: test   rbx,rbx
    0x21f20f1: je     21f2105
    0x21f20f3: mov    rsi,rbx
    0x21f20f6: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f20fb: mov    rdi,rbx
    0x21f20fe: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21f2103: jmp    21f210c
    0x21f2105: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21f210a: xor    eax,eax
    0x21f210c: mov    DWORD PTR [r14+0x18],eax
    0x21f2110: add    rsp,0x8
    0x21f2114: pop    rbx
    0x21f2115: pop    r14
    0x21f2117: ret
    */
    ::xp2::unimplemented(0x21f20e0);
}

// XP2 pending 0x21f2120
void DeforestationLevel::SetDescription(const char * description) {
    /* XP2 assembly
    0x21f2120: add    rdi,0x30
    0x21f2124: test   rsi,rsi
    0x21f2127: je     21f212e
    0x21f2129: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f212e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    ::xp2::unimplemented(0x21f2120);
}

// XP2 pending 0x21f2140
void DeforestationLevel::SetName(const char * name) {
    /* XP2 assembly
    0x21f2140: add    rdi,0x38
    0x21f2144: test   rsi,rsi
    0x21f2147: je     21f214e
    0x21f2149: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f214e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    ::xp2::unimplemented(0x21f2140);
}

// XP2 pending 0x222b730
void DeforestationLevel::Construct() {
    /* XP2 assembly
    0x222b730: push   r15
    0x222b732: push   r14
    0x222b734: push   r12
    0x222b736: push   rbx
    0x222b737: push   rax
    0x222b738: mov    rbx,rdi
    0x222b73b: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x222b740: mov    rax,QWORD PTR [rip+0x18e9cb9]        # 3b15400 <vtable for GameCore::Definition::DeforestationLevel+0xf0f98>
    0x222b747: add    rax,0x10
    0x222b74b: mov    QWORD PTR [rbx],rax
    0x222b74e: lea    r14,[rbx+0x28]
    0x222b752: mov    rdi,r14
    0x222b755: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x222b75a: lea    r12,[rbx+0x30]
    0x222b75e: mov    rdi,r12
    0x222b761: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x222b766: lea    rdi,[rbx+0x38]
    0x222b76a: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x222b76f: add    rsp,0x8
    0x222b773: pop    rbx
    0x222b774: pop    r12
    0x222b776: pop    r14
    0x222b778: pop    r15
    0x222b77a: ret
    0x222b77b: mov    r15,rax
    0x222b77e: mov    rdi,r12
    0x222b781: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x222b786: jmp    222b78b
    0x222b788: mov    r15,rax
    0x222b78b: mov    rdi,r14
    0x222b78e: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x222b793: jmp    222b798
    0x222b795: mov    r15,rax
    0x222b798: mov    rdi,rbx
    0x222b79b: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x222b7a0: mov    rdi,r15
    0x222b7a3: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x222b730);
}

// XP2 pending 0x222b7b0
void DeforestationLevel::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x222b7b0: mov    DWORD PTR [rdi+0x10],esi
    0x222b7b3: ret
    */
    ::xp2::unimplemented(0x222b7b0);
}

// XP2 pending 0x222b7c0
void DeforestationLevel::SetDeforestationPointsPerTurn(int32_t deforestationPointsPerTurn) {
    /* XP2 assembly
    0x222b7c0: mov    DWORD PTR [rdi+0x1c],esi
    0x222b7c3: ret
    */
    ::xp2::unimplemented(0x222b7c0);
}

// XP2 pending 0x222b7d0
void DeforestationLevel::SetMaxDeforestationPercent(int32_t maxDeforestationPercent) {
    /* XP2 assembly
    0x222b7d0: mov    DWORD PTR [rdi+0x20],esi
    0x222b7d3: ret
    */
    ::xp2::unimplemented(0x222b7d0);
}

// XP2 pending 0x227a580
// XP2 pending 0x227a5c0
void DeforestationLevel::Destruct() {
    /* XP2 assembly
    0x227a580: push   rbx
    0x227a581: mov    rbx,rdi
    0x227a584: mov    rax,QWORD PTR [rip+0x189ae75]        # 3b15400 <vtable for GameCore::Definition::DeforestationLevel+0xf0f98>
    0x227a58b: add    rax,0x10
    0x227a58f: mov    QWORD PTR [rbx],rax
    0x227a592: lea    rdi,[rbx+0x38]
    0x227a596: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227a59b: lea    rdi,[rbx+0x30]
    0x227a59f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227a5a4: lea    rdi,[rbx+0x28]
    0x227a5a8: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227a5ad: mov    rdi,rbx
    0x227a5b0: pop    rbx
    0x227a5b1: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227a5c0: push   rbx
    0x227a5c1: mov    rbx,rdi
    0x227a5c4: call   1e6f0e0 <GameCore::Definition::DeforestationLevel::~DeforestationLevel()@plt>
    0x227a5c9: mov    rdi,rbx
    0x227a5cc: pop    rbx
    0x227a5cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x227a580);
}

// XP2 pending 0x22bcb50
void DeforestationLevel::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22bcb50: mov    DWORD PTR [rdi+0x14],esi
    0x22bcb53: ret
    */
    ::xp2::unimplemented(0x22bcb50);
}

// XP2 pending 0x22bd080
uint32_t DeforestationLevel::GetTypeHash() const {
    /* XP2 assembly
    0x22bd080: mov    eax,DWORD PTR [rdi+0x18]
    0x22bd083: ret
    */
    ::xp2::unimplemented(0x22bd080);
}

// XP2 pending 0x231b720
void DeforestationLevel::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231b720: push   r14
    0x231b722: push   rbx
    0x231b723: push   rax
    0x231b724: mov    r14,rsi
    0x231b727: mov    rbx,rdi
    0x231b72a: call   1e8b020 <GameCore::Definition::DeforestationLevel::GetTypeName() const@plt>
    0x231b72f: mov    rdi,rbx
    0x231b732: mov    rsi,r14
    0x231b735: mov    rdx,rax
    0x231b738: add    rsp,0x8
    0x231b73c: pop    rbx
    0x231b73d: pop    r14
    0x231b73f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    ::xp2::unimplemented(0x231b720);
}

// XP2 pending 0x231b750
const char * DeforestationLevel::GetTypeName() const {
    /* XP2 assembly
    0x231b750: add    rdi,0x28
    0x231b754: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    ::xp2::unimplemented(0x231b750);
}

// XP2 pending 0x295e590
const char * DeforestationLevel::GetName() const {
    /* XP2 assembly
    0x295e590: add    rdi,0x38
    0x295e594: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    ::xp2::unimplemented(0x295e590);
}

} // namespace GameCore::Definition
