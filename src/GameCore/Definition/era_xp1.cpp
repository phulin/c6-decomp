#include "GameCore/Definition/era_xp1.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f7f40
void Era_XP1::SetEraType(const char* eraType) {
    m_EraType = eraType ? eraType : "";
    m_EraTypeHash = eraType ? c6::initialization::MakeHash(eraType) : 0;
}

// XP2 pending 0x2232e80
void Era_XP1::Construct() {
    /* XP2 assembly
    0x2232e80: push   r14
    0x2232e82: push   rbx
    0x2232e83: push   rax
    0x2232e84: mov    rbx,rdi
    0x2232e87: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2232e8c: mov    rax,QWORD PTR [rip+0x18d677d]        # 3b09610 <vtable for GameCore::Definition::Era_XP1+0xe49a8>
    0x2232e93: add    rax,0x10
    0x2232e97: mov    QWORD PTR [rbx],rax
    0x2232e9a: lea    rdi,[rbx+0x20]
    0x2232e9e: call   1f3cd60 <GameCore::Optional<int>::Optional()@plt>
    0x2232ea3: lea    rdi,[rbx+0x28]
    0x2232ea7: call   1f3cd60 <GameCore::Optional<int>::Optional()@plt>
    0x2232eac: lea    rdi,[rbx+0x30]
    0x2232eb0: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2232eb5: add    rsp,0x8
    0x2232eb9: pop    rbx
    0x2232eba: pop    r14
    0x2232ebc: ret
    0x2232ebd: mov    r14,rax
    0x2232ec0: mov    rdi,rbx
    0x2232ec3: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2232ec8: mov    rdi,r14
    0x2232ecb: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2232e80);
}

// XP2 pending 0x227ba60
// XP2 pending 0x227ba90
void Era_XP1::Destruct() {
    /* XP2 assembly
    0x227ba60: push   rbx
    0x227ba61: mov    rbx,rdi
    0x227ba64: mov    rax,QWORD PTR [rip+0x188dba5]        # 3b09610 <vtable for GameCore::Definition::Era_XP1+0xe49a8>
    0x227ba6b: add    rax,0x10
    0x227ba6f: mov    QWORD PTR [rbx],rax
    0x227ba72: lea    rdi,[rbx+0x30]
    0x227ba76: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227ba7b: mov    rdi,rbx
    0x227ba7e: pop    rbx
    0x227ba7f: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227ba90: push   rbx
    0x227ba91: mov    rbx,rdi
    0x227ba94: call   1ed96b0 <GameCore::Definition::Era_XP1::~Era_XP1()@plt>
    0x227ba99: mov    rdi,rbx
    0x227ba9c: pop    rbx
    0x227ba9d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x227ba60);
}

// XP2 pending 0x231bdf0
void Era_XP1::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231bdf0: push   r14
    0x231bdf2: push   rbx
    0x231bdf3: push   rax
    0x231bdf4: mov    r14,rsi
    0x231bdf7: mov    rbx,rdi
    0x231bdfa: call   1ee8650 <GameCore::Definition::Era_XP1::GetTypeName() const@plt>
    0x231bdff: mov    rdi,rbx
    0x231be02: mov    rsi,r14
    0x231be05: mov    rdx,rax
    0x231be08: add    rsp,0x8
    0x231be0c: pop    rbx
    0x231be0d: pop    r14
    0x231be0f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    ::xp2::unimplemented(0x231bdf0);
}

// Linux XP2 RVA 0x231be20
const char* Era_XP1::GetTypeName() const {
    return m_EraType.c_str();
}

} // namespace GameCore::Definition
