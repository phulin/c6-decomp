#include "GameCore/Definition/district_xp2.hpp"

namespace GameCore::Definition {

// XP2 pending 0x21f5be0
void District_XP2::SetDistrictType(const char * districtType) {
    /* XP2 assembly
    0x21f5be0: push   r14
    0x21f5be2: push   rbx
    0x21f5be3: push   rax
    0x21f5be4: mov    rbx,rsi
    0x21f5be7: mov    r14,rdi
    0x21f5bea: lea    rdi,[r14+0x20]
    0x21f5bee: test   rbx,rbx
    0x21f5bf1: je     21f5c05
    0x21f5bf3: mov    rsi,rbx
    0x21f5bf6: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f5bfb: mov    rdi,rbx
    0x21f5bfe: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21f5c03: jmp    21f5c0c
    0x21f5c05: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21f5c0a: xor    eax,eax
    0x21f5c0c: mov    DWORD PTR [r14+0x18],eax
    0x21f5c10: add    rsp,0x8
    0x21f5c14: pop    rbx
    0x21f5c15: pop    r14
    0x21f5c17: ret
    */
    ::xp2::unimplemented(0x21f5be0);
}

// XP2 pending 0x2230e30
void District_XP2::Construct() {
    /* XP2 assembly
    0x2230e30: push   r14
    0x2230e32: push   rbx
    0x2230e33: push   rax
    0x2230e34: mov    rbx,rdi
    0x2230e37: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2230e3c: mov    rax,QWORD PTR [rip+0x18da3d5]        # 3b0b218 <vtable for GameCore::Definition::District_XP2+0xe67f0>
    0x2230e43: add    rax,0x10
    0x2230e47: mov    QWORD PTR [rbx],rax
    0x2230e4a: lea    rdi,[rbx+0x20]
    0x2230e4e: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2230e53: add    rsp,0x8
    0x2230e57: pop    rbx
    0x2230e58: pop    r14
    0x2230e5a: ret
    0x2230e5b: mov    r14,rax
    0x2230e5e: mov    rdi,rbx
    0x2230e61: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2230e66: mov    rdi,r14
    0x2230e69: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2230e30);
}

// XP2 pending 0x2230e70
void District_XP2::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x2230e70: mov    DWORD PTR [rdi+0x10],esi
    0x2230e73: ret
    */
    ::xp2::unimplemented(0x2230e70);
}

// XP2 pending 0x2230e80
void District_XP2::SetAttackRange(int32_t attackRange) {
    /* XP2 assembly
    0x2230e80: mov    DWORD PTR [rdi+0x1c],esi
    0x2230e83: ret
    */
    ::xp2::unimplemented(0x2230e80);
}

// XP2 pending 0x2230e90
void District_XP2::SetIsCanal(bool canal) {
    /* XP2 assembly
    0x2230e90: mov    al,BYTE PTR [rdi+0x28]
    0x2230e93: and    al,0xfe
    0x2230e95: or     al,sil
    0x2230e98: mov    BYTE PTR [rdi+0x28],al
    0x2230e9b: ret
    */
    ::xp2::unimplemented(0x2230e90);
}

// XP2 pending 0x2230ea0
void District_XP2::SetIsOnePerRiver(bool onePerRiver) {
    /* XP2 assembly
    0x2230ea0: mov    al,BYTE PTR [rdi+0x28]
    0x2230ea3: add    sil,sil
    0x2230ea6: and    al,0xfd
    0x2230ea8: or     al,sil
    0x2230eab: mov    BYTE PTR [rdi+0x28],al
    0x2230eae: ret
    */
    ::xp2::unimplemented(0x2230ea0);
}

// XP2 pending 0x2230eb0
void District_XP2::SetIsPreventsDrought(bool preventsDrought) {
    /* XP2 assembly
    0x2230eb0: mov    al,BYTE PTR [rdi+0x28]
    0x2230eb3: shl    sil,0x2
    0x2230eb7: and    al,0xfb
    0x2230eb9: or     al,sil
    0x2230ebc: mov    BYTE PTR [rdi+0x28],al
    0x2230ebf: ret
    */
    ::xp2::unimplemented(0x2230eb0);
}

// XP2 pending 0x2230ec0
void District_XP2::SetIsPreventsFloods(bool preventsFloods) {
    /* XP2 assembly
    0x2230ec0: mov    al,BYTE PTR [rdi+0x28]
    0x2230ec3: shl    sil,0x3
    0x2230ec7: and    al,0xf7
    0x2230ec9: or     al,sil
    0x2230ecc: mov    BYTE PTR [rdi+0x28],al
    0x2230ecf: ret
    */
    ::xp2::unimplemented(0x2230ec0);
}

// XP2 pending 0x227b2d0
// XP2 pending 0x227b300
void District_XP2::Destruct() {
    /* XP2 assembly
    0x227b2d0: push   rbx
    0x227b2d1: mov    rbx,rdi
    0x227b2d4: mov    rax,QWORD PTR [rip+0x188ff3d]        # 3b0b218 <vtable for GameCore::Definition::District_XP2+0xe67f0>
    0x227b2db: add    rax,0x10
    0x227b2df: mov    QWORD PTR [rbx],rax
    0x227b2e2: lea    rdi,[rbx+0x20]
    0x227b2e6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227b2eb: mov    rdi,rbx
    0x227b2ee: pop    rbx
    0x227b2ef: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227b300: push   rbx
    0x227b301: mov    rbx,rdi
    0x227b304: call   1f15500 <GameCore::Definition::District_XP2::~District_XP2()@plt>
    0x227b309: mov    rdi,rbx
    0x227b30c: pop    rbx
    0x227b30d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x227b2d0);
}

// XP2 pending 0x22c4570
void District_XP2::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22c4570: mov    DWORD PTR [rdi+0x14],esi
    0x22c4573: ret
    */
    ::xp2::unimplemented(0x22c4570);
}

// XP2 pending 0x231bb00
void District_XP2::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231bb00: push   r14
    0x231bb02: push   rbx
    0x231bb03: push   rax
    0x231bb04: mov    r14,rsi
    0x231bb07: mov    rbx,rdi
    0x231bb0a: call   1f997c0 <GameCore::Definition::District_XP2::GetTypeName() const@plt>
    0x231bb0f: mov    rdi,rbx
    0x231bb12: mov    rsi,r14
    0x231bb15: mov    rdx,rax
    0x231bb18: add    rsp,0x8
    0x231bb1c: pop    rbx
    0x231bb1d: pop    r14
    0x231bb1f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    ::xp2::unimplemented(0x231bb00);
}

// XP2 pending 0x231bb30
const char * District_XP2::GetTypeName() const {
    /* XP2 assembly
    0x231bb30: add    rdi,0x20
    0x231bb34: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    ::xp2::unimplemented(0x231bb30);
}

} // namespace GameCore::Definition
