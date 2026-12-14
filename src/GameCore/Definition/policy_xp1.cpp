#include "GameCore/Definition/policy_xp1.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x22059f0
void Policy_XP1::SetMaximumGameEra(const char* maximumGameEra) {
    if (maximumGameEra) m_MaximumGameEra = maximumGameEra;
    else m_MaximumGameEra.reset();
}

// Linux XP2 RVA 0x2205a50
void Policy_XP1::SetMinimumGameEra(const char* minimumGameEra) {
    if (minimumGameEra) m_MinimumGameEra = minimumGameEra;
    else m_MinimumGameEra.reset();
}

// Linux XP2 RVA 0x2205ab0
void Policy_XP1::SetPolicyType(const char* policyType) {
    m_PolicyType = policyType ? policyType : "";
    m_PolicyTypeHash = policyType ? c6::initialization::MakeHash(policyType) : 0;
}

// XP2 pending 0x2241c90
void Policy_XP1::Construct() {
    /* XP2 assembly
    0x2241c90: push   r15
    0x2241c92: push   r14
    0x2241c94: push   r12
    0x2241c96: push   rbx
    0x2241c97: push   rax
    0x2241c98: mov    rbx,rdi
    0x2241c9b: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2241ca0: mov    rax,QWORD PTR [rip+0x18d2441]        # 3b140e8 <vtable for GameCore::Definition::Policy_XP1+0xed980>
    0x2241ca7: add    rax,0x10
    0x2241cab: mov    QWORD PTR [rbx],rax
    0x2241cae: lea    r14,[rbx+0x20]
    0x2241cb2: mov    rdi,r14
    0x2241cb5: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2241cba: lea    r12,[rbx+0x28]
    0x2241cbe: mov    rdi,r12
    0x2241cc1: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2241cc6: lea    rdi,[rbx+0x38]
    0x2241cca: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2241ccf: add    rsp,0x8
    0x2241cd3: pop    rbx
    0x2241cd4: pop    r12
    0x2241cd6: pop    r14
    0x2241cd8: pop    r15
    0x2241cda: ret
    0x2241cdb: mov    r15,rax
    0x2241cde: mov    rdi,r12
    0x2241ce1: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2241ce6: jmp    2241ceb
    0x2241ce8: mov    r15,rax
    0x2241ceb: mov    rdi,r14
    0x2241cee: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2241cf3: jmp    2241cf8
    0x2241cf5: mov    r15,rax
    0x2241cf8: mov    rdi,rbx
    0x2241cfb: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2241d00: mov    rdi,r15
    0x2241d03: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2241c90);
}

// XP2 pending 0x227e9e0
// XP2 pending 0x227ea20
void Policy_XP1::Destruct() {
    /* XP2 assembly
    0x227e9e0: push   rbx
    0x227e9e1: mov    rbx,rdi
    0x227e9e4: mov    rax,QWORD PTR [rip+0x18956fd]        # 3b140e8 <vtable for GameCore::Definition::Policy_XP1+0xed980>
    0x227e9eb: add    rax,0x10
    0x227e9ef: mov    QWORD PTR [rbx],rax
    0x227e9f2: lea    rdi,[rbx+0x38]
    0x227e9f6: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227e9fb: lea    rdi,[rbx+0x28]
    0x227e9ff: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227ea04: lea    rdi,[rbx+0x20]
    0x227ea08: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227ea0d: mov    rdi,rbx
    0x227ea10: pop    rbx
    0x227ea11: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227ea20: push   rbx
    0x227ea21: mov    rbx,rdi
    0x227ea24: call   1f1fe70 <GameCore::Definition::Policy_XP1::~Policy_XP1()@plt>
    0x227ea29: mov    rdi,rbx
    0x227ea2c: pop    rbx
    0x227ea2d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x227e9e0);
}

// XP2 pending 0x231d4c0
void Policy_XP1::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231d4c0: push   r14
    0x231d4c2: push   rbx
    0x231d4c3: push   rax
    0x231d4c4: mov    r14,rsi
    0x231d4c7: mov    rbx,rdi
    0x231d4ca: call   1f6a460 <GameCore::Definition::Policy_XP1::GetTypeName() const@plt>
    0x231d4cf: mov    rdi,rbx
    0x231d4d2: mov    rsi,r14
    0x231d4d5: mov    rdx,rax
    0x231d4d8: add    rsp,0x8
    0x231d4dc: pop    rbx
    0x231d4dd: pop    r14
    0x231d4df: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    ::xp2::unimplemented(0x231d4c0);
}

// Linux XP2 RVA 0x231d4f0
const char* Policy_XP1::GetTypeName() const {
    return m_PolicyType.c_str();
}

} // namespace GameCore::Definition
