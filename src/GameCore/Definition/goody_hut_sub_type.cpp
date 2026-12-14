#include "GameCore/Definition/goody_hut_sub_type.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21fa260
void GoodyHutSubType::SetDescription(const char* description) {
    if (description) m_Description = description;
    else m_Description.reset();
}

// Linux XP2 RVA 0x21fa2c0
void GoodyHutSubType::SetGoodyHut(const char* goodyHut) {
    m_GoodyHut = goodyHut ? goodyHut : "";
}

// Linux XP2 RVA 0x21fa2e0
void GoodyHutSubType::SetModifierID(const char* modifierID) {
    m_ModifierID = modifierID ? modifierID : "";
}

// Linux XP2 RVA 0x21fa300
void GoodyHutSubType::SetSubTypeGoodyHut(const char* subTypeGoodyHut) {
    m_SubTypeGoodyHut = subTypeGoodyHut ? subTypeGoodyHut : "";
    m_SubTypeGoodyHutHash = subTypeGoodyHut ? c6::initialization::MakeHash(subTypeGoodyHut) : 0;
}

// XP2 pending 0x2235a70
void GoodyHutSubType::Construct() {
    /* XP2 assembly
    0x2235a70: push   r15
    0x2235a72: push   r14
    0x2235a74: push   r13
    0x2235a76: push   r12
    0x2235a78: push   rbx
    0x2235a79: mov    rbx,rdi
    0x2235a7c: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2235a81: mov    rax,QWORD PTR [rip+0x18d22a0]        # 3b07d28 <vtable for GameCore::Definition::GoodyHutSubType+0xe2bc0>
    0x2235a88: add    rax,0x10
    0x2235a8c: mov    QWORD PTR [rbx],rax
    0x2235a8f: lea    r14,[rbx+0x28]
    0x2235a93: mov    rdi,r14
    0x2235a96: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2235a9b: lea    r15,[rbx+0x30]
    0x2235a9f: mov    rdi,r15
    0x2235aa2: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2235aa7: lea    r13,[rbx+0x38]
    0x2235aab: mov    rdi,r13
    0x2235aae: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2235ab3: lea    rdi,[rbx+0x40]
    0x2235ab7: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2235abc: pop    rbx
    0x2235abd: pop    r12
    0x2235abf: pop    r13
    0x2235ac1: pop    r14
    0x2235ac3: pop    r15
    0x2235ac5: ret
    0x2235ac6: mov    r12,rax
    0x2235ac9: mov    rdi,r13
    0x2235acc: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2235ad1: jmp    2235ad6
    0x2235ad3: mov    r12,rax
    0x2235ad6: mov    rdi,r15
    0x2235ad9: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2235ade: jmp    2235ae3
    0x2235ae0: mov    r12,rax
    0x2235ae3: mov    rdi,r14
    0x2235ae6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2235aeb: jmp    2235af0
    0x2235aed: mov    r12,rax
    0x2235af0: mov    rdi,rbx
    0x2235af3: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2235af8: mov    rdi,r12
    0x2235afb: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2235a70);
}

// XP2 pending 0x227c3b0
// XP2 pending 0x227c3f0
void GoodyHutSubType::Destruct() {
    /* XP2 assembly
    0x227c3b0: push   rbx
    0x227c3b1: mov    rbx,rdi
    0x227c3b4: mov    rax,QWORD PTR [rip+0x188b96d]        # 3b07d28 <vtable for GameCore::Definition::GoodyHutSubType+0xe2bc0>
    0x227c3bb: add    rax,0x10
    0x227c3bf: mov    QWORD PTR [rbx],rax
    0x227c3c2: lea    rdi,[rbx+0x40]
    0x227c3c6: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227c3cb: lea    rdi,[rbx+0x38]
    0x227c3cf: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227c3d4: lea    rdi,[rbx+0x30]
    0x227c3d8: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227c3dd: lea    rdi,[rbx+0x28]
    0x227c3e1: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227c3e6: mov    rdi,rbx
    0x227c3e9: pop    rbx
    0x227c3ea: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227c3f0: push   rbx
    0x227c3f1: mov    rbx,rdi
    0x227c3f4: call   1e48180 <GameCore::Definition::GoodyHutSubType::~GoodyHutSubType()@plt>
    0x227c3f9: mov    rdi,rbx
    0x227c3fc: pop    rbx
    0x227c3fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x227c3b0);
}

// XP2 pending 0x231c200
void GoodyHutSubType::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231c200: push   r14
    0x231c202: push   rbx
    0x231c203: push   rax
    0x231c204: mov    r14,rsi
    0x231c207: mov    rbx,rdi
    0x231c20a: call   1fb27a0 <GameCore::Definition::GoodyHutSubType::GetTypeName() const@plt>
    0x231c20f: mov    rdi,rbx
    0x231c212: mov    rsi,r14
    0x231c215: mov    rdx,rax
    0x231c218: add    rsp,0x8
    0x231c21c: pop    rbx
    0x231c21d: pop    r14
    0x231c21f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    ::xp2::unimplemented(0x231c200);
}

// Linux XP2 RVA 0x231c230
const char* GoodyHutSubType::GetTypeName() const {
    return m_SubTypeGoodyHut.c_str();
}

// Linux XP2 RVA 0x2b07dd0
const char* GoodyHutSubType::GetDescription() const {
    return m_Description ? m_Description->c_str() : nullptr;
}

} // namespace GameCore::Definition
