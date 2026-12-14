#include "GameCore/Definition/government_tier.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21fb070
void GovernmentTier::SetTierType(const char* tierType) {
    m_TierType = tierType ? tierType : "";
    m_TierTypeHash = tierType ? c6::initialization::MakeHash(tierType) : 0;
}

// XP2 pending 0x22363d0
void GovernmentTier::Construct() {
    /* XP2 assembly
    0x22363d0: push   r14
    0x22363d2: push   rbx
    0x22363d3: push   rax
    0x22363d4: mov    rbx,rdi
    0x22363d7: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x22363dc: mov    rax,QWORD PTR [rip+0x18dc36d]        # 3b12750 <vtable for GameCore::Definition::GovernmentTier+0xed468>
    0x22363e3: add    rax,0x10
    0x22363e7: mov    QWORD PTR [rbx],rax
    0x22363ea: lea    rdi,[rbx+0x20]
    0x22363ee: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x22363f3: add    rbx,0x28
    0x22363f7: mov    rdi,rbx
    0x22363fa: add    rsp,0x8
    0x22363fe: pop    rbx
    0x22363ff: pop    r14
    0x2236401: jmp    1ef0360 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Government>::DefinitionReferenceCollection()@plt>
    0x2236406: mov    r14,rax
    0x2236409: mov    rdi,rbx
    0x223640c: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2236411: mov    rdi,r14
    0x2236414: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x22363d0);
}

// XP2 pending 0x227c650
// XP2 pending 0x227c680
void GovernmentTier::Destruct() {
    /* XP2 assembly
    0x227c650: push   rbx
    0x227c651: mov    rbx,rdi
    0x227c654: mov    rax,QWORD PTR [rip+0x18960f5]        # 3b12750 <vtable for GameCore::Definition::GovernmentTier+0xed468>
    0x227c65b: add    rax,0x10
    0x227c65f: mov    QWORD PTR [rbx],rax
    0x227c662: lea    rdi,[rbx+0x28]
    0x227c666: call   1ea6d70 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Government>::~DefinitionReferenceCollection()@plt>
    0x227c66b: lea    rdi,[rbx+0x20]
    0x227c66f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227c674: mov    rdi,rbx
    0x227c677: pop    rbx
    0x227c678: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227c680: push   rbx
    0x227c681: mov    rbx,rdi
    0x227c684: call   1f90650 <GameCore::Definition::GovernmentTier::~GovernmentTier()@plt>
    0x227c689: mov    rdi,rbx
    0x227c68c: pop    rbx
    0x227c68d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x227c650);
}

// XP2 pending 0x231c460
void GovernmentTier::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231c460: push   r14
    0x231c462: push   rbx
    0x231c463: push   rax
    0x231c464: mov    r14,rsi
    0x231c467: mov    rbx,rdi
    0x231c46a: call   1ec9670 <GameCore::Definition::GovernmentTier::GetTypeName() const@plt>
    0x231c46f: mov    rdi,rbx
    0x231c472: mov    rsi,r14
    0x231c475: mov    rdx,rax
    0x231c478: add    rsp,0x8
    0x231c47c: pop    rbx
    0x231c47d: pop    r14
    0x231c47f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    ::xp2::unimplemented(0x231c460);
}

// Linux XP2 RVA 0x231c490
const char* GovernmentTier::GetTypeName() const {
    return m_TierType.c_str();
}

} // namespace GameCore::Definition
