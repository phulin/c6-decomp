#include "GameCore/Definition/boost_name.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21ec570
void BoostName::SetBoostType(const char* boostType) {
    m_BoostType = boostType ? boostType : "";
    m_BoostTypeHash = boostType ? c6::initialization::MakeHash(boostType) : 0;
}

// XP2 pending 0x22245e0
void BoostName::Construct() {
    /* XP2 assembly
    0x22245e0: push   r14
    0x22245e2: push   rbx
    0x22245e3: push   rax
    0x22245e4: mov    rbx,rdi
    0x22245e7: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x22245ec: mov    rax,QWORD PTR [rip+0x18f81bd]        # 3b1c7b0 <vtable for GameCore::Definition::BoostName+0xf8cc8>
    0x22245f3: add    rax,0x10
    0x22245f7: mov    QWORD PTR [rbx],rax
    0x22245fa: lea    rdi,[rbx+0x20]
    0x22245fe: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2224603: add    rsp,0x8
    0x2224607: pop    rbx
    0x2224608: pop    r14
    0x222460a: ret
    0x222460b: mov    r14,rax
    0x222460e: mov    rdi,rbx
    0x2224611: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2224616: mov    rdi,r14
    0x2224619: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x22245e0);
}

// XP2 pending 0x2278e40
// XP2 pending 0x2278e70
void BoostName::Destruct() {
    /* XP2 assembly
    0x2278e40: push   rbx
    0x2278e41: mov    rbx,rdi
    0x2278e44: mov    rax,QWORD PTR [rip+0x18a3965]        # 3b1c7b0 <vtable for GameCore::Definition::BoostName+0xf8cc8>
    0x2278e4b: add    rax,0x10
    0x2278e4f: mov    QWORD PTR [rbx],rax
    0x2278e52: lea    rdi,[rbx+0x20]
    0x2278e56: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2278e5b: mov    rdi,rbx
    0x2278e5e: pop    rbx
    0x2278e5f: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x2278e70: push   rbx
    0x2278e71: mov    rbx,rdi
    0x2278e74: call   1ee42c0 <GameCore::Definition::BoostName::~BoostName()@plt>
    0x2278e79: mov    rdi,rbx
    0x2278e7c: pop    rbx
    0x2278e7d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2278e40);
}

// XP2 pending 0x231af60
void BoostName::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231af60: push   r14
    0x231af62: push   rbx
    0x231af63: push   rax
    0x231af64: mov    r14,rsi
    0x231af67: mov    rbx,rdi
    0x231af6a: call   1fa2ae0 <GameCore::Definition::BoostName::GetTypeName() const@plt>
    0x231af6f: mov    rdi,rbx
    0x231af72: mov    rsi,r14
    0x231af75: mov    rdx,rax
    0x231af78: add    rsp,0x8
    0x231af7c: pop    rbx
    0x231af7d: pop    r14
    0x231af7f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    ::xp2::unimplemented(0x231af60);
}

// Linux XP2 RVA 0x231af90
const char* BoostName::GetTypeName() const {
    return m_BoostType.c_str();
}

} // namespace GameCore::Definition
