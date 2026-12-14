#include "GameCore/Definition/governor_xp2.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21fc100
void Governor_XP2::SetGovernorType(const char* governorType) {
    m_GovernorType = governorType ? governorType : "";
    m_GovernorTypeHash = governorType ? c6::initialization::MakeHash(governorType) : 0;
}

// XP2 pending 0x2237640
void Governor_XP2::Construct() {
    /* XP2 assembly
    0x2237640: push   r14
    0x2237642: push   rbx
    0x2237643: push   rax
    0x2237644: mov    rbx,rdi
    0x2237647: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x223764c: mov    rax,QWORD PTR [rip+0x18e7c2d]        # 3b1f280 <vtable for GameCore::Definition::Governor_XP2+0xf9c98>
    0x2237653: add    rax,0x10
    0x2237657: mov    QWORD PTR [rbx],rax
    0x223765a: lea    rdi,[rbx+0x20]
    0x223765e: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2237663: add    rsp,0x8
    0x2237667: pop    rbx
    0x2237668: pop    r14
    0x223766a: ret
    0x223766b: mov    r14,rax
    0x223766e: mov    rdi,rbx
    0x2237671: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2237676: mov    rdi,r14
    0x2237679: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2237640);
}

// XP2 pending 0x227cb30
// XP2 pending 0x227cb60
void Governor_XP2::Destruct() {
    /* XP2 assembly
    0x227cb30: push   rbx
    0x227cb31: mov    rbx,rdi
    0x227cb34: mov    rax,QWORD PTR [rip+0x18a2745]        # 3b1f280 <vtable for GameCore::Definition::Governor_XP2+0xf9c98>
    0x227cb3b: add    rax,0x10
    0x227cb3f: mov    QWORD PTR [rbx],rax
    0x227cb42: lea    rdi,[rbx+0x20]
    0x227cb46: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227cb4b: mov    rdi,rbx
    0x227cb4e: pop    rbx
    0x227cb4f: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227cb60: push   rbx
    0x227cb61: mov    rbx,rdi
    0x227cb64: call   1ed9e80 <GameCore::Definition::Governor_XP2::~Governor_XP2()@plt>
    0x227cb69: mov    rdi,rbx
    0x227cb6c: pop    rbx
    0x227cb6d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x227cb30);
}

// Linux XP2 RVA 0x231c500
void Governor_XP2::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231c530
const char* Governor_XP2::GetTypeName() const {
    return m_GovernorType.c_str();
}

} // namespace GameCore::Definition
