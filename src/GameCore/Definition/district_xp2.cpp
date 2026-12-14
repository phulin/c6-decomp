#include "GameCore/Definition/district_xp2.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f5be0
void District_XP2::SetDistrictType(const char* districtType) {
    m_DistrictType = districtType ? districtType : "";
    m_DistrictTypeHash = districtType ? c6::initialization::MakeHash(districtType) : 0;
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

// Linux XP2 RVA 0x231bb30
const char* District_XP2::GetTypeName() const {
    return m_DistrictType.c_str();
}

} // namespace GameCore::Definition
