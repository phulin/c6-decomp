#include "GameCore/Definition/era_xp2.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f8110
void Era_XP2::SetEraType(const char* eraType) {
    m_EraType = eraType ? eraType : "";
    m_EraTypeHash = eraType ? c6::initialization::MakeHash(eraType) : 0;
}

// XP2 pending 0x2232f10
void Era_XP2::Construct() {
    /* XP2 assembly
    0x2232f10: push   r14
    0x2232f12: push   rbx
    0x2232f13: push   rax
    0x2232f14: mov    rbx,rdi
    0x2232f17: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2232f1c: mov    rax,QWORD PTR [rip+0x18da855]        # 3b0d778 <vtable for GameCore::Definition::Era_XP2+0xe8ad0>
    0x2232f23: add    rax,0x10
    0x2232f27: mov    QWORD PTR [rbx],rax
    0x2232f2a: lea    rdi,[rbx+0x24]
    0x2232f2e: call   1f3cd60 <GameCore::Optional<int>::Optional()@plt>
    0x2232f33: lea    rdi,[rbx+0x2c]
    0x2232f37: call   1f3cd60 <GameCore::Optional<int>::Optional()@plt>
    0x2232f3c: lea    rdi,[rbx+0x38]
    0x2232f40: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2232f45: add    rsp,0x8
    0x2232f49: pop    rbx
    0x2232f4a: pop    r14
    0x2232f4c: ret
    0x2232f4d: mov    r14,rax
    0x2232f50: mov    rdi,rbx
    0x2232f53: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2232f58: mov    rdi,r14
    0x2232f5b: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2232f10);
}

// XP2 pending 0x227bab0
// XP2 pending 0x227bae0
void Era_XP2::Destruct() {
    /* XP2 assembly
    0x227bab0: push   rbx
    0x227bab1: mov    rbx,rdi
    0x227bab4: mov    rax,QWORD PTR [rip+0x1891cbd]        # 3b0d778 <vtable for GameCore::Definition::Era_XP2+0xe8ad0>
    0x227babb: add    rax,0x10
    0x227babf: mov    QWORD PTR [rbx],rax
    0x227bac2: lea    rdi,[rbx+0x38]
    0x227bac6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227bacb: mov    rdi,rbx
    0x227bace: pop    rbx
    0x227bacf: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227bae0: push   rbx
    0x227bae1: mov    rbx,rdi
    0x227bae4: call   1e9afe0 <GameCore::Definition::Era_XP2::~Era_XP2()@plt>
    0x227bae9: mov    rdi,rbx
    0x227baec: pop    rbx
    0x227baed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x227bab0);
}

// XP2 pending 0x231be50
void Era_XP2::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231be50: push   r14
    0x231be52: push   rbx
    0x231be53: push   rax
    0x231be54: mov    r14,rsi
    0x231be57: mov    rbx,rdi
    0x231be5a: call   1e9f200 <GameCore::Definition::Era_XP2::GetTypeName() const@plt>
    0x231be5f: mov    rdi,rbx
    0x231be62: mov    rsi,r14
    0x231be65: mov    rdx,rax
    0x231be68: add    rsp,0x8
    0x231be6c: pop    rbx
    0x231be6d: pop    r14
    0x231be6f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    ::xp2::unimplemented(0x231be50);
}

// Linux XP2 RVA 0x231be80
const char* Era_XP2::GetTypeName() const {
    return m_EraType.c_str();
}

} // namespace GameCore::Definition
