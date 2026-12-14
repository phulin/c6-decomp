#include "GameCore/Definition/policy_government_exclusive_xp2.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2205830
void Policy_GovernmentExclusive_XP2::SetGovernmentType(const char* governmentType) {
    if (governmentType) m_GovernmentType = governmentType;
    else m_GovernmentType.reset();
}

// Linux XP2 RVA 0x2205890
void Policy_GovernmentExclusive_XP2::SetPolicyType(const char* policyType) {
    if (policyType) m_PolicyType = policyType;
    else m_PolicyType.reset();
}

// XP2 pending 0x2241c20
void Policy_GovernmentExclusive_XP2::Construct() {
    /* XP2 assembly
    0x2241c20: push   r15
    0x2241c22: push   r14
    0x2241c24: push   rbx
    0x2241c25: mov    rbx,rdi
    0x2241c28: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2241c2d: mov    rax,QWORD PTR [rip+0x18c99dc]        # 3b0b610 <vtable for GameCore::Definition::Policy_GovernmentExclusive_XP2+0xe4ee8>
    0x2241c34: add    rax,0x10
    0x2241c38: mov    QWORD PTR [rbx],rax
    0x2241c3b: lea    r14,[rbx+0x18]
    0x2241c3f: mov    rdi,r14
    0x2241c42: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2241c47: lea    rdi,[rbx+0x28]
    0x2241c4b: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2241c50: pop    rbx
    0x2241c51: pop    r14
    0x2241c53: pop    r15
    0x2241c55: ret
    0x2241c56: mov    r15,rax
    0x2241c59: mov    rdi,r14
    0x2241c5c: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2241c61: jmp    2241c66
    0x2241c63: mov    r15,rax
    0x2241c66: mov    rdi,rbx
    0x2241c69: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2241c6e: mov    rdi,r15
    0x2241c71: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2241c20);
}

// XP2 pending 0x227e990
// XP2 pending 0x227e9c0
void Policy_GovernmentExclusive_XP2::Destruct() {
    /* XP2 assembly
    0x227e990: push   rbx
    0x227e991: mov    rbx,rdi
    0x227e994: mov    rax,QWORD PTR [rip+0x188cc75]        # 3b0b610 <vtable for GameCore::Definition::Policy_GovernmentExclusive_XP2+0xe4ee8>
    0x227e99b: add    rax,0x10
    0x227e99f: mov    QWORD PTR [rbx],rax
    0x227e9a2: lea    rdi,[rbx+0x28]
    0x227e9a6: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227e9ab: lea    rdi,[rbx+0x18]
    0x227e9af: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227e9b4: mov    rdi,rbx
    0x227e9b7: pop    rbx
    0x227e9b8: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227e9c0: push   rbx
    0x227e9c1: mov    rbx,rdi
    0x227e9c4: call   1f40ea0 <GameCore::Definition::Policy_GovernmentExclusive_XP2::~Policy_GovernmentExclusive_XP2()@plt>
    0x227e9c9: mov    rdi,rbx
    0x227e9cc: pop    rbx
    0x227e9cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x227e990);
}

// XP2 pending 0x231d4b0
void Policy_GovernmentExclusive_XP2::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231d4b0: ret
    */
    ::xp2::unimplemented(0x231d4b0);
}

} // namespace GameCore::Definition
