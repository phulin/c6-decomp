#include "GameCore/Definition/great_work_mode.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21fdf80
void GreatWork_MODE::SetGreatWorkType(const char* greatWorkType) {
    m_GreatWorkType = greatWorkType ? greatWorkType : "";
    m_GreatWorkTypeHash = greatWorkType ? c6::initialization::MakeHash(greatWorkType) : 0;
}

// Linux XP2 RVA 0x21fdfc0
void GreatWork_MODE::SetRequiredGovernor(const char* requiredGovernor) {
    if (requiredGovernor) m_RequiredGovernor = requiredGovernor;
    else m_RequiredGovernor.reset();
    m_RequiredGovernorHash = requiredGovernor ? c6::initialization::MakeHash(requiredGovernor) : 0;
}

// XP2 pending 0x2239360
void GreatWork_MODE::Construct() {
    /* XP2 assembly
    0x2239360: push   r15
    0x2239362: push   r14
    0x2239364: push   rbx
    0x2239365: mov    rbx,rdi
    0x2239368: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x223936d: mov    rax,QWORD PTR [rip+0x18d62d4]        # 3b0f648 <vtable for GameCore::Definition::GreatWork_MODE+0xe9e60>
    0x2239374: add    rax,0x10
    0x2239378: mov    QWORD PTR [rbx],rax
    0x223937b: lea    r14,[rbx+0x20]
    0x223937f: mov    rdi,r14
    0x2239382: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2239387: lea    rdi,[rbx+0x28]
    0x223938b: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2239390: pop    rbx
    0x2239391: pop    r14
    0x2239393: pop    r15
    0x2239395: ret
    0x2239396: mov    r15,rax
    0x2239399: mov    rdi,r14
    0x223939c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22393a1: jmp    22393a6
    0x22393a3: mov    r15,rax
    0x22393a6: mov    rdi,rbx
    0x22393a9: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x22393ae: mov    rdi,r15
    0x22393b1: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2239360);
}

// XP2 pending 0x227cff0
// XP2 pending 0x227d020
void GreatWork_MODE::Destruct() {
    /* XP2 assembly
    0x227cff0: push   rbx
    0x227cff1: mov    rbx,rdi
    0x227cff4: mov    rax,QWORD PTR [rip+0x189264d]        # 3b0f648 <vtable for GameCore::Definition::GreatWork_MODE+0xe9e60>
    0x227cffb: add    rax,0x10
    0x227cfff: mov    QWORD PTR [rbx],rax
    0x227d002: lea    rdi,[rbx+0x28]
    0x227d006: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227d00b: lea    rdi,[rbx+0x20]
    0x227d00f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227d014: mov    rdi,rbx
    0x227d017: pop    rbx
    0x227d018: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227d020: push   rbx
    0x227d021: mov    rbx,rdi
    0x227d024: call   1f7d9f0 <GameCore::Definition::GreatWork_MODE::~GreatWork_MODE()@plt>
    0x227d029: mov    rdi,rbx
    0x227d02c: pop    rbx
    0x227d02d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x227cff0);
}

// XP2 pending 0x231c800
void GreatWork_MODE::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231c800: push   r14
    0x231c802: push   rbx
    0x231c803: push   rax
    0x231c804: mov    r14,rsi
    0x231c807: mov    rbx,rdi
    0x231c80a: call   1ef2d00 <GameCore::Definition::GreatWork_MODE::GetTypeName() const@plt>
    0x231c80f: mov    rdi,rbx
    0x231c812: mov    rsi,r14
    0x231c815: mov    rdx,rax
    0x231c818: add    rsp,0x8
    0x231c81c: pop    rbx
    0x231c81d: pop    r14
    0x231c81f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    ::xp2::unimplemented(0x231c800);
}

// Linux XP2 RVA 0x231c830
const char* GreatWork_MODE::GetTypeName() const {
    return m_GreatWorkType.c_str();
}

} // namespace GameCore::Definition
