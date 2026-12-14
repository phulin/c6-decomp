#include "GameCore/Definition/war.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x221f5b0
void War::SetDescription(const char* description) {
    if (description) m_Description = description;
    else m_Description.reset();
}

// Linux XP2 RVA 0x221f610
void War::SetName(const char* name) {
    if (name) m_Name = name;
    else m_Name.reset();
}

// Linux XP2 RVA 0x221f670
void War::SetWarType(const char* warType) {
    m_WarType = warType ? warType : "";
    m_WarTypeHash = warType ? c6::initialization::MakeHash(warType) : 0;
}

// XP2 pending 0x22779e0
void War::Construct() {
    /* XP2 assembly
    0x22779e0: push   r15
    0x22779e2: push   r14
    0x22779e4: push   r12
    0x22779e6: push   rbx
    0x22779e7: push   rax
    0x22779e8: mov    rbx,rdi
    0x22779eb: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x22779f0: mov    rax,QWORD PTR [rip+0x18991a1]        # 3b10b98 <vtable for GameCore::Definition::War+0xe8770>
    0x22779f7: add    rax,0x10
    0x22779fb: mov    QWORD PTR [rbx],rax
    0x22779fe: lea    r14,[rbx+0x20]
    0x2277a02: mov    rdi,r14
    0x2277a05: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2277a0a: lea    r12,[rbx+0x28]
    0x2277a0e: mov    rdi,r12
    0x2277a11: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2277a16: lea    rdi,[rbx+0x38]
    0x2277a1a: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2277a1f: add    rsp,0x8
    0x2277a23: pop    rbx
    0x2277a24: pop    r12
    0x2277a26: pop    r14
    0x2277a28: pop    r15
    0x2277a2a: ret
    0x2277a2b: mov    r15,rax
    0x2277a2e: mov    rdi,r12
    0x2277a31: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2277a36: jmp    2277a3b
    0x2277a38: mov    r15,rax
    0x2277a3b: mov    rdi,r14
    0x2277a3e: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2277a43: jmp    2277a48
    0x2277a45: mov    r15,rax
    0x2277a48: mov    rdi,rbx
    0x2277a4b: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2277a50: mov    rdi,r15
    0x2277a53: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x22779e0);
}

// XP2 pending 0x2281df0
// XP2 pending 0x2281e30
void War::Destruct() {
    /* XP2 assembly
    0x2281df0: push   rbx
    0x2281df1: mov    rbx,rdi
    0x2281df4: mov    rax,QWORD PTR [rip+0x188ed9d]        # 3b10b98 <vtable for GameCore::Definition::War+0xe8770>
    0x2281dfb: add    rax,0x10
    0x2281dff: mov    QWORD PTR [rbx],rax
    0x2281e02: lea    rdi,[rbx+0x38]
    0x2281e06: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2281e0b: lea    rdi,[rbx+0x28]
    0x2281e0f: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2281e14: lea    rdi,[rbx+0x20]
    0x2281e18: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2281e1d: mov    rdi,rbx
    0x2281e20: pop    rbx
    0x2281e21: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x2281e30: push   rbx
    0x2281e31: mov    rbx,rdi
    0x2281e34: call   1f7fa60 <GameCore::Definition::War::~War()@plt>
    0x2281e39: mov    rdi,rbx
    0x2281e3c: pop    rbx
    0x2281e3d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2281df0);
}

// XP2 pending 0x231f3e0
void War::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231f3e0: push   r14
    0x231f3e2: push   rbx
    0x231f3e3: push   rax
    0x231f3e4: mov    r14,rsi
    0x231f3e7: mov    rbx,rdi
    0x231f3ea: call   1f52aa0 <GameCore::Definition::War::GetTypeName() const@plt>
    0x231f3ef: mov    rdi,rbx
    0x231f3f2: mov    rsi,r14
    0x231f3f5: mov    rdx,rax
    0x231f3f8: add    rsp,0x8
    0x231f3fc: pop    rbx
    0x231f3fd: pop    r14
    0x231f3ff: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    ::xp2::unimplemented(0x231f3e0);
}

// Linux XP2 RVA 0x231f410
const char* War::GetTypeName() const {
    return m_WarType.c_str();
}

} // namespace GameCore::Definition
