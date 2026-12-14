#include "GameCore/Definition/era_xp2.hpp"

namespace GameCore::Definition {

// XP2 pending 0x21f8110
void Era_XP2::SetEraType(const char * eraType) {
    /* XP2 assembly
    0x21f8110: push   r14
    0x21f8112: push   rbx
    0x21f8113: push   rax
    0x21f8114: mov    rbx,rsi
    0x21f8117: mov    r14,rdi
    0x21f811a: lea    rdi,[r14+0x38]
    0x21f811e: test   rbx,rbx
    0x21f8121: je     21f8135
    0x21f8123: mov    rsi,rbx
    0x21f8126: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f812b: mov    rdi,rbx
    0x21f812e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21f8133: jmp    21f813c
    0x21f8135: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21f813a: xor    eax,eax
    0x21f813c: mov    DWORD PTR [r14+0x18],eax
    0x21f8140: add    rsp,0x8
    0x21f8144: pop    rbx
    0x21f8145: pop    r14
    0x21f8147: ret
    */
    ::xp2::unimplemented(0x21f8110);
}

// XP2 pending 0x2232f10
void Era_XP2::Construct() {
    /* XP2 assembly
    0x2232f10: push   r14
    0x2232f12: push   rbx
    0x2232f13: push   rax
    0x2232f14: mov    rbx,rdi
    0x2232f17: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2232f1c: mov    rax,QWORD PTR [rip+0x18da855]        # 3b0d778 <vtable for GameCore::Definition::Era_XP2+0xe8ad0>
    0x2232f23: add    rax,0x10
    0x2232f27: mov    QWORD PTR [rbx],rax
    0x2232f2a: lea    rdi,[rbx+0x24]
    0x2232f2e: call   1f3cd60 <GameCore::Optional<int>::Optional()@plt>
    0x2232f33: lea    rdi,[rbx+0x2c]
    0x2232f37: call   1f3cd60 <GameCore::Optional<int>::Optional()@plt>
    0x2232f3c: lea    rdi,[rbx+0x38]
    0x2232f40: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2232f45: add    rsp,0x8
    0x2232f49: pop    rbx
    0x2232f4a: pop    r14
    0x2232f4c: ret
    0x2232f4d: mov    r14,rax
    0x2232f50: mov    rdi,rbx
    0x2232f53: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2232f58: mov    rdi,r14
    0x2232f5b: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2232f10);
}

// XP2 pending 0x2232f60
void Era_XP2::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x2232f60: mov    DWORD PTR [rdi+0x10],esi
    0x2232f63: ret
    */
    ::xp2::unimplemented(0x2232f60);
}

// XP2 pending 0x2232f70
void Era_XP2::SetEraScoreThresholdShift(const ::xp2::Type<"GameCore::Optional<int>"> & eraScoreThresholdShift) {
    /* XP2 assembly
    0x2232f70: add    rdi,0x24
    0x2232f74: jmp    1faccc0 <GameCore::Optional<int>::operator=(GameCore::Optional<int> const&)@plt>
    */
    ::xp2::unimplemented(0x2232f70);
}

// XP2 pending 0x2232f80
void Era_XP2::SetGrievanceDecayRate(int32_t grievanceDecayRate) {
    /* XP2 assembly
    0x2232f80: mov    DWORD PTR [rdi+0x1c],esi
    0x2232f83: ret
    */
    ::xp2::unimplemented(0x2232f80);
}

// XP2 pending 0x2232f90
void Era_XP2::SetTensionDecayRate(int32_t tensionDecayRate) {
    /* XP2 assembly
    0x2232f90: mov    DWORD PTR [rdi+0x20],esi
    0x2232f93: ret
    */
    ::xp2::unimplemented(0x2232f90);
}

// XP2 pending 0x2232fa0
void Era_XP2::SetTradeRouteMinimumEndTurnChange(const ::xp2::Type<"GameCore::Optional<int>"> & tradeRouteMinimumEndTurnChange) {
    /* XP2 assembly
    0x2232fa0: add    rdi,0x2c
    0x2232fa4: jmp    1faccc0 <GameCore::Optional<int>::operator=(GameCore::Optional<int> const&)@plt>
    */
    ::xp2::unimplemented(0x2232fa0);
}

// XP2 pending 0x227bab0
// XP2 pending 0x227bae0
void Era_XP2::Destruct() {
    /* XP2 assembly
    0x227bab0: push   rbx
    0x227bab1: mov    rbx,rdi
    0x227bab4: mov    rax,QWORD PTR [rip+0x1891cbd]        # 3b0d778 <vtable for GameCore::Definition::Era_XP2+0xe8ad0>
    0x227babb: add    rax,0x10
    0x227babf: mov    QWORD PTR [rbx],rax
    0x227bac2: lea    rdi,[rbx+0x38]
    0x227bac6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227bacb: mov    rdi,rbx
    0x227bace: pop    rbx
    0x227bacf: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227bae0: push   rbx
    0x227bae1: mov    rbx,rdi
    0x227bae4: call   1e9afe0 <GameCore::Definition::Era_XP2::~Era_XP2()@plt>
    0x227bae9: mov    rdi,rbx
    0x227baec: pop    rbx
    0x227baed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x227bab0);
}

// XP2 pending 0x22c94d0
void Era_XP2::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22c94d0: mov    DWORD PTR [rdi+0x14],esi
    0x22c94d3: ret
    */
    ::xp2::unimplemented(0x22c94d0);
}

// XP2 pending 0x231be50
void Era_XP2::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231be50: push   r14
    0x231be52: push   rbx
    0x231be53: push   rax
    0x231be54: mov    r14,rsi
    0x231be57: mov    rbx,rdi
    0x231be5a: call   1e9f200 <GameCore::Definition::Era_XP2::GetTypeName() const@plt>
    0x231be5f: mov    rdi,rbx
    0x231be62: mov    rsi,r14
    0x231be65: mov    rdx,rax
    0x231be68: add    rsp,0x8
    0x231be6c: pop    rbx
    0x231be6d: pop    r14
    0x231be6f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    ::xp2::unimplemented(0x231be50);
}

// XP2 pending 0x231be80
const char * Era_XP2::GetTypeName() const {
    /* XP2 assembly
    0x231be80: add    rdi,0x38
    0x231be84: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    ::xp2::unimplemented(0x231be80);
}

} // namespace GameCore::Definition
