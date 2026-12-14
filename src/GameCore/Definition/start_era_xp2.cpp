#include "GameCore/Definition/start_era_xp2.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x22183e0
void StartEra_XP2::SetEraType(const char* eraType) {
    if (eraType) m_EraType = eraType;
    else m_EraType.reset();
    m_EraTypeHash = eraType ? c6::initialization::MakeHash(eraType) : 0;
}

// XP2 pending 0x226f080
void StartEra_XP2::Construct() {
    /* XP2 assembly
    0x226f080: push   r14
    0x226f082: push   rbx
    0x226f083: push   rax
    0x226f084: mov    rbx,rdi
    0x226f087: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x226f08c: mov    rax,QWORD PTR [rip+0x189c80d]        # 3b0b8a0 <vtable for GameCore::Definition::StartEra_XP2+0xe40f8>
    0x226f093: add    rax,0x10
    0x226f097: mov    QWORD PTR [rbx],rax
    0x226f09a: lea    rdi,[rbx+0x20]
    0x226f09e: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x226f0a3: add    rsp,0x8
    0x226f0a7: pop    rbx
    0x226f0a8: pop    r14
    0x226f0aa: ret
    0x226f0ab: mov    r14,rax
    0x226f0ae: mov    rdi,rbx
    0x226f0b1: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x226f0b6: mov    rdi,r14
    0x226f0b9: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x226f080);
}

// XP2 pending 0x22805e0
// XP2 pending 0x2280610
void StartEra_XP2::Destruct() {
    /* XP2 assembly
    0x22805e0: push   rbx
    0x22805e1: mov    rbx,rdi
    0x22805e4: mov    rax,QWORD PTR [rip+0x188b2b5]        # 3b0b8a0 <vtable for GameCore::Definition::StartEra_XP2+0xe40f8>
    0x22805eb: add    rax,0x10
    0x22805ef: mov    QWORD PTR [rbx],rax
    0x22805f2: lea    rdi,[rbx+0x20]
    0x22805f6: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22805fb: mov    rdi,rbx
    0x22805fe: pop    rbx
    0x22805ff: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x2280610: push   rbx
    0x2280611: mov    rbx,rdi
    0x2280614: call   1fa5be0 <GameCore::Definition::StartEra_XP2::~StartEra_XP2()@plt>
    0x2280619: mov    rdi,rbx
    0x228061c: pop    rbx
    0x228061d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x22805e0);
}

// XP2 pending 0x231e5a0
void StartEra_XP2::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231e5a0: push   r14
    0x231e5a2: push   rbx
    0x231e5a3: push   rax
    0x231e5a4: mov    r14,rsi
    0x231e5a7: mov    rbx,rdi
    0x231e5aa: call   1f31640 <GameCore::Definition::StartEra_XP2::GetTypeName() const@plt>
    0x231e5af: mov    rdi,rbx
    0x231e5b2: mov    rsi,r14
    0x231e5b5: mov    rdx,rax
    0x231e5b8: add    rsp,0x8
    0x231e5bc: pop    rbx
    0x231e5bd: pop    r14
    0x231e5bf: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    ::xp2::unimplemented(0x231e5a0);
}

// Linux XP2 RVA 0x231e5d0
const char* StartEra_XP2::GetTypeName() const {
    return m_EraType ? m_EraType->c_str() : nullptr;
}

} // namespace GameCore::Definition
