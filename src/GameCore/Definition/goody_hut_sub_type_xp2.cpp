#include "GameCore/Definition/goody_hut_sub_type_xp2.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21fa560
void GoodyHutSubType_XP2::SetSubTypeGoodyHut(const char* subTypeGoodyHut) {
    m_SubTypeGoodyHut = subTypeGoodyHut ? subTypeGoodyHut : "";
    m_SubTypeGoodyHutHash = subTypeGoodyHut ? c6::initialization::MakeHash(subTypeGoodyHut) : 0;
}

// XP2 pending 0x2235ba0
void GoodyHutSubType_XP2::Construct() {
    /* XP2 assembly
    0x2235ba0: push   r14
    0x2235ba2: push   rbx
    0x2235ba3: push   rax
    0x2235ba4: mov    rbx,rdi
    0x2235ba7: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2235bac: mov    rax,QWORD PTR [rip+0x18d709d]        # 3b0cc50 <vtable for GameCore::Definition::GoodyHutSubType_XP2+0xe7aa8>
    0x2235bb3: add    rax,0x10
    0x2235bb7: mov    QWORD PTR [rbx],rax
    0x2235bba: lea    rdi,[rbx+0x20]
    0x2235bbe: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2235bc3: add    rsp,0x8
    0x2235bc7: pop    rbx
    0x2235bc8: pop    r14
    0x2235bca: ret
    0x2235bcb: mov    r14,rax
    0x2235bce: mov    rdi,rbx
    0x2235bd1: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2235bd6: mov    rdi,r14
    0x2235bd9: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2235ba0);
}

// XP2 pending 0x227c410
// XP2 pending 0x227c440
void GoodyHutSubType_XP2::Destruct() {
    /* XP2 assembly
    0x227c410: push   rbx
    0x227c411: mov    rbx,rdi
    0x227c414: mov    rax,QWORD PTR [rip+0x1890835]        # 3b0cc50 <vtable for GameCore::Definition::GoodyHutSubType_XP2+0xe7aa8>
    0x227c41b: add    rax,0x10
    0x227c41f: mov    QWORD PTR [rbx],rax
    0x227c422: lea    rdi,[rbx+0x20]
    0x227c426: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227c42b: mov    rdi,rbx
    0x227c42e: pop    rbx
    0x227c42f: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227c440: push   rbx
    0x227c441: mov    rbx,rdi
    0x227c444: call   1e682c0 <GameCore::Definition::GoodyHutSubType_XP2::~GoodyHutSubType_XP2()@plt>
    0x227c449: mov    rdi,rbx
    0x227c44c: pop    rbx
    0x227c44d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x227c410);
}

// Linux XP2 RVA 0x231c260
void GoodyHutSubType_XP2::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231c290
const char* GoodyHutSubType_XP2::GetTypeName() const {
    return m_SubTypeGoodyHut.c_str();
}

} // namespace GameCore::Definition
