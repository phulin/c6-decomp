#include "GameCore/Definition/governor_promotion_condition.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21fbb20
void GovernorPromotionCondition::SetEarliestGameEra(const char* earliestGameEra) {
    if (earliestGameEra) m_EarliestGameEra = earliestGameEra;
    else m_EarliestGameEra.reset();
}

// Linux XP2 RVA 0x21fbb80
void GovernorPromotionCondition::SetGovernorPromotionType(const char* governorPromotionType) {
    m_GovernorPromotionType = governorPromotionType ? governorPromotionType : "";
    m_GovernorPromotionTypeHash = governorPromotionType ? c6::initialization::MakeHash(governorPromotionType) : 0;
}

// XP2 pending 0x2237000
void GovernorPromotionCondition::Construct() {
    /* XP2 assembly
    0x2237000: push   r15
    0x2237002: push   r14
    0x2237004: push   rbx
    0x2237005: mov    rbx,rdi
    0x2237008: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x223700d: mov    rax,QWORD PTR [rip+0x18de46c]        # 3b15480 <vtable for GameCore::Definition::GovernorPromotionCondition+0xeffd8>
    0x2237014: add    rax,0x10
    0x2237018: mov    QWORD PTR [rbx],rax
    0x223701b: lea    r14,[rbx+0x20]
    0x223701f: mov    rdi,r14
    0x2237022: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2237027: lea    rdi,[rbx+0x28]
    0x223702b: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2237030: pop    rbx
    0x2237031: pop    r14
    0x2237033: pop    r15
    0x2237035: ret
    0x2237036: mov    r15,rax
    0x2237039: mov    rdi,r14
    0x223703c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2237041: jmp    2237046
    0x2237043: mov    r15,rax
    0x2237046: mov    rdi,rbx
    0x2237049: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x223704e: mov    rdi,r15
    0x2237051: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2237000);
}

// XP2 pending 0x227c9a0
// XP2 pending 0x227c9d0
void GovernorPromotionCondition::Destruct() {
    /* XP2 assembly
    0x227c9a0: push   rbx
    0x227c9a1: mov    rbx,rdi
    0x227c9a4: mov    rax,QWORD PTR [rip+0x1898ad5]        # 3b15480 <vtable for GameCore::Definition::GovernorPromotionCondition+0xeffd8>
    0x227c9ab: add    rax,0x10
    0x227c9af: mov    QWORD PTR [rbx],rax
    0x227c9b2: lea    rdi,[rbx+0x28]
    0x227c9b6: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227c9bb: lea    rdi,[rbx+0x20]
    0x227c9bf: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227c9c4: mov    rdi,rbx
    0x227c9c7: pop    rbx
    0x227c9c8: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227c9d0: push   rbx
    0x227c9d1: mov    rbx,rdi
    0x227c9d4: call   1f82aa0 <GameCore::Definition::GovernorPromotionCondition::~GovernorPromotionCondition()@plt>
    0x227c9d9: mov    rdi,rbx
    0x227c9dc: pop    rbx
    0x227c9dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x227c9a0);
}

// XP2 pending 0x231c610
void GovernorPromotionCondition::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231c610: push   r14
    0x231c612: push   rbx
    0x231c613: push   rax
    0x231c614: mov    r14,rsi
    0x231c617: mov    rbx,rdi
    0x231c61a: call   1ed65d0 <GameCore::Definition::GovernorPromotionCondition::GetTypeName() const@plt>
    0x231c61f: mov    rdi,rbx
    0x231c622: mov    rsi,r14
    0x231c625: mov    rdx,rax
    0x231c628: add    rsp,0x8
    0x231c62c: pop    rbx
    0x231c62d: pop    r14
    0x231c62f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    ::xp2::unimplemented(0x231c610);
}

// Linux XP2 RVA 0x231c640
const char* GovernorPromotionCondition::GetTypeName() const {
    return m_GovernorPromotionType.c_str();
}

} // namespace GameCore::Definition
