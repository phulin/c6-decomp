#include "xp2/GameCore/Definition/Improvement_XP2.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2200f00
void Improvement_XP2::SetImprovementType(const char * improvementType) {
    /* XP2 assembly
    0x2200f00: push   r14
    0x2200f02: push   rbx
    0x2200f03: push   rax
    0x2200f04: mov    rbx,rsi
    0x2200f07: mov    r14,rdi
    0x2200f0a: lea    rdi,[r14+0x20]
    0x2200f0e: test   rbx,rbx
    0x2200f11: je     2200f25
    0x2200f13: mov    rsi,rbx
    0x2200f16: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2200f1b: mov    rdi,rbx
    0x2200f1e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2200f23: jmp    2200f2c
    0x2200f25: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x2200f2a: xor    eax,eax
    0x2200f2c: mov    DWORD PTR [r14+0x18],eax
    0x2200f30: add    rsp,0x8
    0x2200f34: pop    rbx
    0x2200f35: pop    r14
    0x2200f37: ret
    */
    xp2::unimplemented(0x2200f00);
}

// XP2 pending 0x223d5a0
Improvement_XP2::Improvement_XP2() {
    /* XP2 assembly
    0x223d5a0: push   r14
    0x223d5a2: push   rbx
    0x223d5a3: push   rax
    0x223d5a4: mov    rbx,rdi
    0x223d5a7: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x223d5ac: mov    rax,QWORD PTR [rip+0x18da7ed]        # 3b17da0 <vtable for GameCore::Definition::Improvement_XP2+0xf20b8>
    0x223d5b3: add    rax,0x10
    0x223d5b7: mov    QWORD PTR [rbx],rax
    0x223d5ba: lea    rdi,[rbx+0x20]
    0x223d5be: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x223d5c3: add    rsp,0x8
    0x223d5c7: pop    rbx
    0x223d5c8: pop    r14
    0x223d5ca: ret
    0x223d5cb: mov    r14,rax
    0x223d5ce: mov    rdi,rbx
    0x223d5d1: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x223d5d6: mov    rdi,r14
    0x223d5d9: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x223d5a0);
}

// XP2 pending 0x223d5e0
void Improvement_XP2::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x223d5e0: mov    DWORD PTR [rdi+0x10],esi
    0x223d5e3: ret
    */
    xp2::unimplemented(0x223d5e0);
}

// XP2 pending 0x223d5f0
void Improvement_XP2::SetIsAllowImpassableMovement(bool allowImpassableMovement) {
    /* XP2 assembly
    0x223d5f0: mov    al,BYTE PTR [rdi+0x28]
    0x223d5f3: and    al,0xfe
    0x223d5f5: or     al,sil
    0x223d5f8: mov    BYTE PTR [rdi+0x28],al
    0x223d5fb: ret
    */
    xp2::unimplemented(0x223d5f0);
}

// XP2 pending 0x223d600
void Improvement_XP2::SetIsBuildOnAdjacentPlot(bool buildOnAdjacentPlot) {
    /* XP2 assembly
    0x223d600: mov    al,BYTE PTR [rdi+0x28]
    0x223d603: add    sil,sil
    0x223d606: and    al,0xfd
    0x223d608: or     al,sil
    0x223d60b: mov    BYTE PTR [rdi+0x28],al
    0x223d60e: ret
    */
    xp2::unimplemented(0x223d600);
}

// XP2 pending 0x223d610
void Improvement_XP2::SetIsDisasterResistant(bool disasterResistant) {
    /* XP2 assembly
    0x223d610: mov    al,BYTE PTR [rdi+0x28]
    0x223d613: shl    sil,0x2
    0x223d617: and    al,0xfb
    0x223d619: or     al,sil
    0x223d61c: mov    BYTE PTR [rdi+0x28],al
    0x223d61f: ret
    */
    xp2::unimplemented(0x223d610);
}

// XP2 pending 0x223d620
void Improvement_XP2::SetIsPreventsDrought(bool preventsDrought) {
    /* XP2 assembly
    0x223d620: mov    al,BYTE PTR [rdi+0x28]
    0x223d623: shl    sil,0x3
    0x223d627: and    al,0xf7
    0x223d629: or     al,sil
    0x223d62c: mov    BYTE PTR [rdi+0x28],al
    0x223d62f: ret
    */
    xp2::unimplemented(0x223d620);
}

// XP2 pending 0x227d9d0
// XP2 pending 0x227da00
Improvement_XP2::~Improvement_XP2() {
    /* XP2 assembly
    0x227d9d0: push   rbx
    0x227d9d1: mov    rbx,rdi
    0x227d9d4: mov    rax,QWORD PTR [rip+0x189a3c5]        # 3b17da0 <vtable for GameCore::Definition::Improvement_XP2+0xf20b8>
    0x227d9db: add    rax,0x10
    0x227d9df: mov    QWORD PTR [rbx],rax
    0x227d9e2: lea    rdi,[rbx+0x20]
    0x227d9e6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227d9eb: mov    rdi,rbx
    0x227d9ee: pop    rbx
    0x227d9ef: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227da00: push   rbx
    0x227da01: mov    rbx,rdi
    0x227da04: call   1e46850 <GameCore::Definition::Improvement_XP2::~Improvement_XP2()@plt>
    0x227da09: mov    rdi,rbx
    0x227da0c: pop    rbx
    0x227da0d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x227d9d0);
}

// XP2 pending 0x22e0c10
void Improvement_XP2::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22e0c10: mov    DWORD PTR [rdi+0x14],esi
    0x22e0c13: ret
    */
    xp2::unimplemented(0x22e0c10);
}

// XP2 pending 0x231cbb0
void Improvement_XP2::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231cbb0: push   r14
    0x231cbb2: push   rbx
    0x231cbb3: push   rax
    0x231cbb4: mov    r14,rsi
    0x231cbb7: mov    rbx,rdi
    0x231cbba: call   1ee6930 <GameCore::Definition::Improvement_XP2::GetTypeName() const@plt>
    0x231cbbf: mov    rdi,rbx
    0x231cbc2: mov    rsi,r14
    0x231cbc5: mov    rdx,rax
    0x231cbc8: add    rsp,0x8
    0x231cbcc: pop    rbx
    0x231cbcd: pop    r14
    0x231cbcf: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    xp2::unimplemented(0x231cbb0);
}

// XP2 pending 0x231cbe0
const char * Improvement_XP2::GetTypeName() const {
    /* XP2 assembly
    0x231cbe0: add    rdi,0x20
    0x231cbe4: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    xp2::unimplemented(0x231cbe0);
}

} // namespace xp2::GameCore::Definition
