#include "GameCore/Definition/government_bonus_name.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21fae50
void GovernmentBonusName::SetGovernmentBonusType(const char* governmentBonusType) {
    m_GovernmentBonusType = governmentBonusType ? governmentBonusType : "";
    m_GovernmentBonusTypeHash = governmentBonusType ? c6::initialization::MakeHash(governmentBonusType) : 0;
}

// XP2 pending 0x2236300
void GovernmentBonusName::Construct() {
    /* XP2 assembly
    0x2236300: push   r14
    0x2236302: push   rbx
    0x2236303: push   rax
    0x2236304: mov    rbx,rdi
    0x2236307: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x223630c: mov    rax,QWORD PTR [rip+0x18d5515]        # 3b0b828 <vtable for GameCore::Definition::GovernmentBonusName+0xe65c0>
    0x2236313: add    rax,0x10
    0x2236317: mov    QWORD PTR [rbx],rax
    0x223631a: lea    rdi,[rbx+0x20]
    0x223631e: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2236323: add    rsp,0x8
    0x2236327: pop    rbx
    0x2236328: pop    r14
    0x223632a: ret
    0x223632b: mov    r14,rax
    0x223632e: mov    rdi,rbx
    0x2236331: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2236336: mov    rdi,r14
    0x2236339: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2236300);
}

// XP2 pending 0x227c5b0
// XP2 pending 0x227c5e0
void GovernmentBonusName::Destruct() {
    /* XP2 assembly
    0x227c5b0: push   rbx
    0x227c5b1: mov    rbx,rdi
    0x227c5b4: mov    rax,QWORD PTR [rip+0x188f26d]        # 3b0b828 <vtable for GameCore::Definition::GovernmentBonusName+0xe65c0>
    0x227c5bb: add    rax,0x10
    0x227c5bf: mov    QWORD PTR [rbx],rax
    0x227c5c2: lea    rdi,[rbx+0x20]
    0x227c5c6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227c5cb: mov    rdi,rbx
    0x227c5ce: pop    rbx
    0x227c5cf: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227c5e0: push   rbx
    0x227c5e1: mov    rbx,rdi
    0x227c5e4: call   1f692e0 <GameCore::Definition::GovernmentBonusName::~GovernmentBonusName()@plt>
    0x227c5e9: mov    rdi,rbx
    0x227c5ec: pop    rbx
    0x227c5ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x227c5b0);
}

// XP2 pending 0x231c3d0
void GovernmentBonusName::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231c3d0: push   r14
    0x231c3d2: push   rbx
    0x231c3d3: push   rax
    0x231c3d4: mov    r14,rsi
    0x231c3d7: mov    rbx,rdi
    0x231c3da: call   1e3d640 <GameCore::Definition::GovernmentBonusName::GetTypeName() const@plt>
    0x231c3df: mov    rdi,rbx
    0x231c3e2: mov    rsi,r14
    0x231c3e5: mov    rdx,rax
    0x231c3e8: add    rsp,0x8
    0x231c3ec: pop    rbx
    0x231c3ed: pop    r14
    0x231c3ef: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    ::xp2::unimplemented(0x231c3d0);
}

// Linux XP2 RVA 0x231c400
const char* GovernmentBonusName::GetTypeName() const {
    return m_GovernmentBonusType.c_str();
}

} // namespace GameCore::Definition
