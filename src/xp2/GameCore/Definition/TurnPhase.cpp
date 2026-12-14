#include "xp2/GameCore/Definition/TurnPhase.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x221a6e0
void TurnPhase::SetActiveSegmentType(const char * activeSegmentType) {
    /* XP2 assembly
    0x221a6e0: push   r14
    0x221a6e2: push   rbx
    0x221a6e3: push   rax
    0x221a6e4: mov    rbx,rsi
    0x221a6e7: mov    r14,rdi
    0x221a6ea: lea    rdi,[r14+0x38]
    0x221a6ee: test   rbx,rbx
    0x221a6f1: je     221a705
    0x221a6f3: mov    rsi,rbx
    0x221a6f6: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221a6fb: mov    rdi,rbx
    0x221a6fe: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x221a703: jmp    221a70c
    0x221a705: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x221a70a: xor    eax,eax
    0x221a70c: mov    DWORD PTR [r14+0x18],eax
    0x221a710: add    rsp,0x8
    0x221a714: pop    rbx
    0x221a715: pop    r14
    0x221a717: ret
    */
    xp2::unimplemented(0x221a6e0);
}

// XP2 pending 0x221a720
void TurnPhase::SetInactiveSegmentType(const char * inactiveSegmentType) {
    /* XP2 assembly
    0x221a720: push   r15
    0x221a722: push   r14
    0x221a724: push   rbx
    0x221a725: sub    rsp,0x10
    0x221a729: mov    rbx,rsi
    0x221a72c: mov    r14,rdi
    0x221a72f: test   rbx,rbx
    0x221a732: je     221a764
    0x221a734: lea    r15,[rsp+0x8]
    0x221a739: mov    rdi,r15
    0x221a73c: mov    rsi,rbx
    0x221a73f: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x221a744: lea    rdi,[r14+0x50]
    0x221a748: mov    rsi,r15
    0x221a74b: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x221a750: lea    rdi,[rsp+0x8]
    0x221a755: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221a75a: mov    rdi,rbx
    0x221a75d: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x221a762: jmp    221a76f
    0x221a764: lea    rdi,[r14+0x50]
    0x221a768: call   1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x221a76d: xor    eax,eax
    0x221a76f: mov    DWORD PTR [r14+0x24],eax
    0x221a773: add    rsp,0x10
    0x221a777: pop    rbx
    0x221a778: pop    r14
    0x221a77a: pop    r15
    0x221a77c: ret
    0x221a77d: mov    rbx,rax
    0x221a780: lea    rdi,[rsp+0x8]
    0x221a785: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221a78a: mov    rdi,rbx
    0x221a78d: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x221a720);
}

// XP2 pending 0x221a7a0
void TurnPhase::SetTurnMode(const char * turnMode) {
    /* XP2 assembly
    0x221a7a0: push   r14
    0x221a7a2: push   rbx
    0x221a7a3: push   rax
    0x221a7a4: mov    rbx,rsi
    0x221a7a7: mov    r14,rdi
    0x221a7aa: lea    rdi,[r14+0x40]
    0x221a7ae: test   rbx,rbx
    0x221a7b1: je     221a7c5
    0x221a7b3: mov    rsi,rbx
    0x221a7b6: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221a7bb: mov    rdi,rbx
    0x221a7be: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x221a7c3: jmp    221a7cc
    0x221a7c5: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x221a7ca: xor    eax,eax
    0x221a7cc: mov    DWORD PTR [r14+0x1c],eax
    0x221a7d0: add    rsp,0x8
    0x221a7d4: pop    rbx
    0x221a7d5: pop    r14
    0x221a7d7: ret
    */
    xp2::unimplemented(0x221a7a0);
}

// XP2 pending 0x221a7e0
void TurnPhase::SetTurnPhaseType(const char * turnPhaseType) {
    /* XP2 assembly
    0x221a7e0: push   r14
    0x221a7e2: push   rbx
    0x221a7e3: push   rax
    0x221a7e4: mov    rbx,rsi
    0x221a7e7: mov    r14,rdi
    0x221a7ea: lea    rdi,[r14+0x48]
    0x221a7ee: test   rbx,rbx
    0x221a7f1: je     221a805
    0x221a7f3: mov    rsi,rbx
    0x221a7f6: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221a7fb: mov    rdi,rbx
    0x221a7fe: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x221a803: jmp    221a80c
    0x221a805: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x221a80a: xor    eax,eax
    0x221a80c: mov    DWORD PTR [r14+0x20],eax
    0x221a810: add    rsp,0x8
    0x221a814: pop    rbx
    0x221a815: pop    r14
    0x221a817: ret
    */
    xp2::unimplemented(0x221a7e0);
}

// XP2 pending 0x2272e60
TurnPhase::TurnPhase() {
    /* XP2 assembly
    0x2272e60: push   r15
    0x2272e62: push   r14
    0x2272e64: push   r13
    0x2272e66: push   r12
    0x2272e68: push   rbx
    0x2272e69: mov    rbx,rdi
    0x2272e6c: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2272e71: mov    rax,QWORD PTR [rip+0x18a3518]        # 3b16390 <vtable for GameCore::Definition::TurnPhase+0xee6a8>
    0x2272e78: add    rax,0x10
    0x2272e7c: mov    QWORD PTR [rbx],rax
    0x2272e7f: lea    rdi,[rbx+0x2c]
    0x2272e83: call   1f3cd60 <GameCore::Optional<int>::Optional()@plt>
    0x2272e88: lea    r14,[rbx+0x38]
    0x2272e8c: mov    rdi,r14
    0x2272e8f: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2272e94: lea    r15,[rbx+0x40]
    0x2272e98: mov    rdi,r15
    0x2272e9b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2272ea0: lea    r13,[rbx+0x48]
    0x2272ea4: mov    rdi,r13
    0x2272ea7: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2272eac: lea    rdi,[rbx+0x50]
    0x2272eb0: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2272eb5: pop    rbx
    0x2272eb6: pop    r12
    0x2272eb8: pop    r13
    0x2272eba: pop    r14
    0x2272ebc: pop    r15
    0x2272ebe: ret
    0x2272ebf: mov    r12,rax
    0x2272ec2: mov    rdi,r13
    0x2272ec5: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2272eca: jmp    2272ecf
    0x2272ecc: mov    r12,rax
    0x2272ecf: mov    rdi,r15
    0x2272ed2: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2272ed7: jmp    2272edc
    0x2272ed9: mov    r12,rax
    0x2272edc: mov    rdi,r14
    0x2272edf: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2272ee4: jmp    2272ee9
    0x2272ee6: mov    r12,rax
    0x2272ee9: mov    rdi,rbx
    0x2272eec: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2272ef1: mov    rdi,r12
    0x2272ef4: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2272e60);
}

// XP2 pending 0x2272f00
void TurnPhase::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x2272f00: mov    DWORD PTR [rdi+0x10],esi
    0x2272f03: ret
    */
    xp2::unimplemented(0x2272f00);
}

// XP2 pending 0x2272f10
void TurnPhase::SetID(const xp2::Type<"GameCore::Optional<int>"> & iD) {
    /* XP2 assembly
    0x2272f10: add    rdi,0x2c
    0x2272f14: jmp    1faccc0 <GameCore::Optional<int>::operator=(GameCore::Optional<int> const&)@plt>
    */
    xp2::unimplemented(0x2272f10);
}

// XP2 pending 0x2272f20
void TurnPhase::SetPhaseOrder(int32_t phaseOrder) {
    /* XP2 assembly
    0x2272f20: mov    DWORD PTR [rdi+0x28],esi
    0x2272f23: ret
    */
    xp2::unimplemented(0x2272f20);
}

// XP2 pending 0x2281020
// XP2 pending 0x2281060
TurnPhase::~TurnPhase() {
    /* XP2 assembly
    0x2281020: push   rbx
    0x2281021: mov    rbx,rdi
    0x2281024: mov    rax,QWORD PTR [rip+0x1895365]        # 3b16390 <vtable for GameCore::Definition::TurnPhase+0xee6a8>
    0x228102b: add    rax,0x10
    0x228102f: mov    QWORD PTR [rbx],rax
    0x2281032: lea    rdi,[rbx+0x50]
    0x2281036: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x228103b: lea    rdi,[rbx+0x48]
    0x228103f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2281044: lea    rdi,[rbx+0x40]
    0x2281048: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x228104d: lea    rdi,[rbx+0x38]
    0x2281051: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2281056: mov    rdi,rbx
    0x2281059: pop    rbx
    0x228105a: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x2281060: push   rbx
    0x2281061: mov    rbx,rdi
    0x2281064: call   1f02060 <GameCore::Definition::TurnPhase::~TurnPhase()@plt>
    0x2281069: mov    rdi,rbx
    0x228106c: pop    rbx
    0x228106d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2281020);
}

// XP2 pending 0x230db30
void TurnPhase::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x230db30: mov    DWORD PTR [rdi+0x14],esi
    0x230db33: ret
    */
    xp2::unimplemented(0x230db30);
}

// XP2 pending 0x231eb50
void TurnPhase::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231eb50: ret
    */
    xp2::unimplemented(0x231eb50);
}

// XP2 pending 0x23237a0
int32_t TurnPhase::GetDatabaseRowId() const {
    /* XP2 assembly
    0x23237a0: mov    eax,DWORD PTR [rdi+0x10]
    0x23237a3: ret
    */
    xp2::unimplemented(0x23237a0);
}

// XP2 pending 0x2323820
void TurnPhase::SetActiveSegment(const GameCore::Definition::TurnSegment * activeSegment) {
    /* XP2 assembly
    0x2323820: mov    QWORD PTR [rdi+0x60],rsi
    0x2323824: ret
    */
    xp2::unimplemented(0x2323820);
}

// XP2 pending 0x2323850
void TurnPhase::SetInactiveSegment(const GameCore::Definition::TurnSegment * inactiveSegment) {
    /* XP2 assembly
    0x2323850: mov    QWORD PTR [rdi+0x68],rsi
    0x2323854: ret
    */
    xp2::unimplemented(0x2323850);
}

} // namespace xp2::GameCore::Definition
