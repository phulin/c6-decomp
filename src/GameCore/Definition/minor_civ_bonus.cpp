#include "GameCore/Definition/minor_civ_bonus.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2202740
void MinorCivBonus::SetMinorCivBonusType(const char* minorCivBonusType) {
    m_MinorCivBonusType = minorCivBonusType ? minorCivBonusType : "";
    m_MinorCivBonusTypeHash = minorCivBonusType ? c6::initialization::MakeHash(minorCivBonusType) : 0;
}

// Linux XP2 RVA 0x2202780
void MinorCivBonus::SetName(const char* name) {
    m_Name = name ? name : "";
}

// XP2 pending 0x223ecc0
void MinorCivBonus::Construct() {
    /* XP2 assembly
    0x223ecc0: push   r15
    0x223ecc2: push   r14
    0x223ecc4: push   rbx
    0x223ecc5: mov    rbx,rdi
    0x223ecc8: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x223eccd: mov    rax,QWORD PTR [rip+0x18d4de4]        # 3b13ab8 <vtable for GameCore::Definition::MinorCivBonus+0xeda90>
    0x223ecd4: add    rax,0x10
    0x223ecd8: mov    QWORD PTR [rbx],rax
    0x223ecdb: lea    r14,[rbx+0x20]
    0x223ecdf: mov    rdi,r14
    0x223ece2: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x223ece7: lea    rdi,[rbx+0x28]
    0x223eceb: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x223ecf0: pop    rbx
    0x223ecf1: pop    r14
    0x223ecf3: pop    r15
    0x223ecf5: ret
    0x223ecf6: mov    r15,rax
    0x223ecf9: mov    rdi,r14
    0x223ecfc: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x223ed01: jmp    223ed06
    0x223ed03: mov    r15,rax
    0x223ed06: mov    rdi,rbx
    0x223ed09: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x223ed0e: mov    rdi,r15
    0x223ed11: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x223ecc0);
}

// XP2 pending 0x227df30
// XP2 pending 0x227df60
void MinorCivBonus::Destruct() {
    /* XP2 assembly
    0x227df30: push   rbx
    0x227df31: mov    rbx,rdi
    0x227df34: mov    rax,QWORD PTR [rip+0x1895b7d]        # 3b13ab8 <vtable for GameCore::Definition::MinorCivBonus+0xeda90>
    0x227df3b: add    rax,0x10
    0x227df3f: mov    QWORD PTR [rbx],rax
    0x227df42: lea    rdi,[rbx+0x28]
    0x227df46: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227df4b: lea    rdi,[rbx+0x20]
    0x227df4f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227df54: mov    rdi,rbx
    0x227df57: pop    rbx
    0x227df58: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227df60: push   rbx
    0x227df61: mov    rbx,rdi
    0x227df64: call   1f46e70 <GameCore::Definition::MinorCivBonus::~MinorCivBonus()@plt>
    0x227df69: mov    rdi,rbx
    0x227df6c: pop    rbx
    0x227df6d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x227df30);
}

// XP2 pending 0x231cf00
void MinorCivBonus::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231cf00: push   r14
    0x231cf02: push   rbx
    0x231cf03: push   rax
    0x231cf04: mov    r14,rsi
    0x231cf07: mov    rbx,rdi
    0x231cf0a: call   1ee2de0 <GameCore::Definition::MinorCivBonus::GetTypeName() const@plt>
    0x231cf0f: mov    rdi,rbx
    0x231cf12: mov    rsi,r14
    0x231cf15: mov    rdx,rax
    0x231cf18: add    rsp,0x8
    0x231cf1c: pop    rbx
    0x231cf1d: pop    r14
    0x231cf1f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    ::xp2::unimplemented(0x231cf00);
}

// Linux XP2 RVA 0x295e370
const char* MinorCivBonus::GetName() const {
    return m_Name.c_str();
}

} // namespace GameCore::Definition
