#include "GameCore/Definition/visibility.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x221efb0
void Visibility::SetName(const char* name) {
    m_Name = name ? name : "";
}

// Linux XP2 RVA 0x221efd0
void Visibility::SetVisibilityType(const char* visibilityType) {
    m_VisibilityType = visibilityType ? visibilityType : "";
    m_VisibilityTypeHash = visibilityType ? c6::initialization::MakeHash(visibilityType) : 0;
}

// XP2 pending 0x2277750
void Visibility::Construct() {
    /* XP2 assembly
    0x2277750: push   r15
    0x2277752: push   r14
    0x2277754: push   rbx
    0x2277755: mov    rbx,rdi
    0x2277758: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x227775d: mov    rax,QWORD PTR [rip+0x1897304]        # 3b0ea68 <vtable for GameCore::Definition::Visibility+0xe6740>
    0x2277764: add    rax,0x10
    0x2277768: mov    QWORD PTR [rbx],rax
    0x227776b: lea    r14,[rbx+0x20]
    0x227776f: mov    rdi,r14
    0x2277772: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2277777: lea    rdi,[rbx+0x28]
    0x227777b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2277780: pop    rbx
    0x2277781: pop    r14
    0x2277783: pop    r15
    0x2277785: ret
    0x2277786: mov    r15,rax
    0x2277789: mov    rdi,r14
    0x227778c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2277791: jmp    2277796
    0x2277793: mov    r15,rax
    0x2277796: mov    rdi,rbx
    0x2277799: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x227779e: mov    rdi,r15
    0x22777a1: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2277750);
}

// XP2 pending 0x2281cb0
// XP2 pending 0x2281ce0
void Visibility::Destruct() {
    /* XP2 assembly
    0x2281cb0: push   rbx
    0x2281cb1: mov    rbx,rdi
    0x2281cb4: mov    rax,QWORD PTR [rip+0x188cdad]        # 3b0ea68 <vtable for GameCore::Definition::Visibility+0xe6740>
    0x2281cbb: add    rax,0x10
    0x2281cbf: mov    QWORD PTR [rbx],rax
    0x2281cc2: lea    rdi,[rbx+0x28]
    0x2281cc6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2281ccb: lea    rdi,[rbx+0x20]
    0x2281ccf: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2281cd4: mov    rdi,rbx
    0x2281cd7: pop    rbx
    0x2281cd8: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x2281ce0: push   rbx
    0x2281ce1: mov    rbx,rdi
    0x2281ce4: call   1e7ce60 <GameCore::Definition::Visibility::~Visibility()@plt>
    0x2281ce9: mov    rdi,rbx
    0x2281cec: pop    rbx
    0x2281ced: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2281cb0);
}

// Linux XP2 RVA 0x231f2c0
void Visibility::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231f2f0
const char* Visibility::GetTypeName() const {
    return m_VisibilityType.c_str();
}

} // namespace GameCore::Definition
