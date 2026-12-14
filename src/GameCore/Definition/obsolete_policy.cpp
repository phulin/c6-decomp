#include "GameCore/Definition/obsolete_policy.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2204e80
void ObsoletePolicy::SetObsoletePolicy(const char* obsoletePolicy) {
    if (obsoletePolicy) m_ObsoletePolicy = obsoletePolicy;
    else m_ObsoletePolicy.reset();
}

// Linux XP2 RVA 0x2204ee0
void ObsoletePolicy::SetPolicyType(const char* policyType) {
    m_PolicyType = policyType ? policyType : "";
}

// Linux XP2 RVA 0x2204f00
void ObsoletePolicy::SetRequiresAvailableGreatPersonClass(const char* requiresAvailableGreatPersonClass) {
    if (requiresAvailableGreatPersonClass) m_RequiresAvailableGreatPersonClass = requiresAvailableGreatPersonClass;
    else m_RequiresAvailableGreatPersonClass.reset();
}

// XP2 pending 0x2241210
void ObsoletePolicy::Construct() {
    /* XP2 assembly
    0x2241210: push   r15
    0x2241212: push   r14
    0x2241214: push   r12
    0x2241216: push   rbx
    0x2241217: push   rax
    0x2241218: mov    rbx,rdi
    0x224121b: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2241220: mov    rax,QWORD PTR [rip+0x18c9d29]        # 3b0af50 <vtable for GameCore::Definition::ObsoletePolicy+0xe4928>
    0x2241227: add    rax,0x10
    0x224122b: mov    QWORD PTR [rbx],rax
    0x224122e: lea    r14,[rbx+0x18]
    0x2241232: mov    rdi,r14
    0x2241235: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x224123a: lea    r12,[rbx+0x20]
    0x224123e: mov    rdi,r12
    0x2241241: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2241246: lea    rdi,[rbx+0x30]
    0x224124a: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x224124f: add    rsp,0x8
    0x2241253: pop    rbx
    0x2241254: pop    r12
    0x2241256: pop    r14
    0x2241258: pop    r15
    0x224125a: ret
    0x224125b: mov    r15,rax
    0x224125e: mov    rdi,r12
    0x2241261: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2241266: jmp    224126b
    0x2241268: mov    r15,rax
    0x224126b: mov    rdi,r14
    0x224126e: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2241273: jmp    2241278
    0x2241275: mov    r15,rax
    0x2241278: mov    rdi,rbx
    0x224127b: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2241280: mov    rdi,r15
    0x2241283: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2241210);
}

// XP2 pending 0x227e7c0
// XP2 pending 0x227e800
void ObsoletePolicy::Destruct() {
    /* XP2 assembly
    0x227e7c0: push   rbx
    0x227e7c1: mov    rbx,rdi
    0x227e7c4: mov    rax,QWORD PTR [rip+0x188c785]        # 3b0af50 <vtable for GameCore::Definition::ObsoletePolicy+0xe4928>
    0x227e7cb: add    rax,0x10
    0x227e7cf: mov    QWORD PTR [rbx],rax
    0x227e7d2: lea    rdi,[rbx+0x30]
    0x227e7d6: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227e7db: lea    rdi,[rbx+0x20]
    0x227e7df: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227e7e4: lea    rdi,[rbx+0x18]
    0x227e7e8: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227e7ed: mov    rdi,rbx
    0x227e7f0: pop    rbx
    0x227e7f1: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227e800: push   rbx
    0x227e801: mov    rbx,rdi
    0x227e804: call   1ecb870 <GameCore::Definition::ObsoletePolicy::~ObsoletePolicy()@plt>
    0x227e809: mov    rdi,rbx
    0x227e80c: pop    rbx
    0x227e80d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x227e7c0);
}

// XP2 pending 0x231d3e0
void ObsoletePolicy::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231d3e0: ret
    */
    ::xp2::unimplemented(0x231d3e0);
}

} // namespace GameCore::Definition
