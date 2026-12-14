#include "GameCore/Definition/district_replace.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f5320
void DistrictReplace::SetCivUniqueDistrictType(const char* civUniqueDistrictType) {
    m_CivUniqueDistrictType = civUniqueDistrictType ? civUniqueDistrictType : "";
    m_CivUniqueDistrictTypeHash = civUniqueDistrictType ? c6::initialization::MakeHash(civUniqueDistrictType) : 0;
}

// Linux XP2 RVA 0x21f5360
void DistrictReplace::SetReplacesDistrictType(const char* replacesDistrictType) {
    m_ReplacesDistrictType = replacesDistrictType ? replacesDistrictType : "";
}

// XP2 pending 0x222ffb0
void DistrictReplace::Construct() {
    /* XP2 assembly
    0x222ffb0: push   r15
    0x222ffb2: push   r14
    0x222ffb4: push   rbx
    0x222ffb5: mov    rbx,rdi
    0x222ffb8: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x222ffbd: mov    rax,QWORD PTR [rip+0x18e7dd4]        # 3b17d98 <vtable for GameCore::Definition::DistrictReplace+0xf3530>
    0x222ffc4: add    rax,0x10
    0x222ffc8: mov    QWORD PTR [rbx],rax
    0x222ffcb: lea    r14,[rbx+0x20]
    0x222ffcf: mov    rdi,r14
    0x222ffd2: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x222ffd7: lea    rdi,[rbx+0x28]
    0x222ffdb: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x222ffe0: pop    rbx
    0x222ffe1: pop    r14
    0x222ffe3: pop    r15
    0x222ffe5: ret
    0x222ffe6: mov    r15,rax
    0x222ffe9: mov    rdi,r14
    0x222ffec: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x222fff1: jmp    222fff6
    0x222fff3: mov    r15,rax
    0x222fff6: mov    rdi,rbx
    0x222fff9: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x222fffe: mov    rdi,r15
    0x2230001: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x222ffb0);
}

// XP2 pending 0x227b0a0
// XP2 pending 0x227b0d0
void DistrictReplace::Destruct() {
    /* XP2 assembly
    0x227b0a0: push   rbx
    0x227b0a1: mov    rbx,rdi
    0x227b0a4: mov    rax,QWORD PTR [rip+0x189cced]        # 3b17d98 <vtable for GameCore::Definition::DistrictReplace+0xf3530>
    0x227b0ab: add    rax,0x10
    0x227b0af: mov    QWORD PTR [rbx],rax
    0x227b0b2: lea    rdi,[rbx+0x28]
    0x227b0b6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227b0bb: lea    rdi,[rbx+0x20]
    0x227b0bf: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227b0c4: mov    rdi,rbx
    0x227b0c7: pop    rbx
    0x227b0c8: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227b0d0: push   rbx
    0x227b0d1: mov    rbx,rdi
    0x227b0d4: call   1e51b30 <GameCore::Definition::DistrictReplace::~DistrictReplace()@plt>
    0x227b0d9: mov    rdi,rbx
    0x227b0dc: pop    rbx
    0x227b0dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x227b0a0);
}

// XP2 pending 0x231bb40
void DistrictReplace::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231bb40: push   r14
    0x231bb42: push   rbx
    0x231bb43: push   rax
    0x231bb44: mov    r14,rsi
    0x231bb47: mov    rbx,rdi
    0x231bb4a: call   1f32cd0 <GameCore::Definition::DistrictReplace::GetTypeName() const@plt>
    0x231bb4f: mov    rdi,rbx
    0x231bb52: mov    rsi,r14
    0x231bb55: mov    rdx,rax
    0x231bb58: add    rsp,0x8
    0x231bb5c: pop    rbx
    0x231bb5d: pop    r14
    0x231bb5f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    ::xp2::unimplemented(0x231bb40);
}

// Linux XP2 RVA 0x231bb70
const char* DistrictReplace::GetTypeName() const {
    return m_CivUniqueDistrictType.c_str();
}

} // namespace GameCore::Definition
