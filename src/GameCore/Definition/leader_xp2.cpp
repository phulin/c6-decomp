#include "GameCore/Definition/leader_xp2.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x22017b0
void Leader_XP2::SetLeaderType(const char* leaderType) {
    m_LeaderType = leaderType ? leaderType : "";
    m_LeaderTypeHash = leaderType ? c6::initialization::MakeHash(leaderType) : 0;
}

// Linux XP2 RVA 0x22017f0
void Leader_XP2::SetMinorCivBonusType(const char* minorCivBonusType) {
    if (minorCivBonusType) m_MinorCivBonusType = minorCivBonusType;
    else m_MinorCivBonusType.reset();
}

// XP2 pending 0x223e0b0
void Leader_XP2::Construct() {
    /* XP2 assembly
    0x223e0b0: push   r15
    0x223e0b2: push   r14
    0x223e0b4: push   rbx
    0x223e0b5: mov    rbx,rdi
    0x223e0b8: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x223e0bd: mov    rax,QWORD PTR [rip+0x18ca85c]        # 3b08920 <vtable for GameCore::Definition::Leader_XP2+0xe2ab8>
    0x223e0c4: add    rax,0x10
    0x223e0c8: mov    QWORD PTR [rbx],rax
    0x223e0cb: lea    r14,[rbx+0x20]
    0x223e0cf: mov    rdi,r14
    0x223e0d2: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x223e0d7: lea    rdi,[rbx+0x28]
    0x223e0db: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x223e0e0: pop    rbx
    0x223e0e1: pop    r14
    0x223e0e3: pop    r15
    0x223e0e5: ret
    0x223e0e6: mov    r15,rax
    0x223e0e9: mov    rdi,r14
    0x223e0ec: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x223e0f1: jmp    223e0f6
    0x223e0f3: mov    r15,rax
    0x223e0f6: mov    rdi,rbx
    0x223e0f9: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x223e0fe: mov    rdi,r15
    0x223e101: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x223e0b0);
}

// XP2 pending 0x227dc80
// XP2 pending 0x227dcb0
void Leader_XP2::Destruct() {
    /* XP2 assembly
    0x227dc80: push   rbx
    0x227dc81: mov    rbx,rdi
    0x227dc84: mov    rax,QWORD PTR [rip+0x188ac95]        # 3b08920 <vtable for GameCore::Definition::Leader_XP2+0xe2ab8>
    0x227dc8b: add    rax,0x10
    0x227dc8f: mov    QWORD PTR [rbx],rax
    0x227dc92: lea    rdi,[rbx+0x28]
    0x227dc96: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227dc9b: lea    rdi,[rbx+0x20]
    0x227dc9f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227dca4: mov    rdi,rbx
    0x227dca7: pop    rbx
    0x227dca8: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227dcb0: push   rbx
    0x227dcb1: mov    rbx,rdi
    0x227dcb4: call   1f54cc0 <GameCore::Definition::Leader_XP2::~Leader_XP2()@plt>
    0x227dcb9: mov    rdi,rbx
    0x227dcbc: pop    rbx
    0x227dcbd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x227dc80);
}

// XP2 pending 0x231ccf0
void Leader_XP2::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231ccf0: push   r14
    0x231ccf2: push   rbx
    0x231ccf3: push   rax
    0x231ccf4: mov    r14,rsi
    0x231ccf7: mov    rbx,rdi
    0x231ccfa: call   1f37860 <GameCore::Definition::Leader_XP2::GetTypeName() const@plt>
    0x231ccff: mov    rdi,rbx
    0x231cd02: mov    rsi,r14
    0x231cd05: mov    rdx,rax
    0x231cd08: add    rsp,0x8
    0x231cd0c: pop    rbx
    0x231cd0d: pop    r14
    0x231cd0f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    ::xp2::unimplemented(0x231ccf0);
}

// Linux XP2 RVA 0x231cd20
const char* Leader_XP2::GetTypeName() const {
    return m_LeaderType.c_str();
}

} // namespace GameCore::Definition
