#include "GameCore/Definition/named_desert.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2203740
void NamedDesert::SetName(const char* name) {
    m_Name = name ? name : "";
}

// Linux XP2 RVA 0x2203760
void NamedDesert::SetNamedDesertType(const char* namedDesertType) {
    m_NamedDesertType = namedDesertType ? namedDesertType : "";
    m_NamedDesertTypeHash = namedDesertType ? c6::initialization::MakeHash(namedDesertType) : 0;
}

// XP2 pending 0x223f9d0
void NamedDesert::Construct() {
    /* XP2 assembly
    0x223f9d0: push   r15
    0x223f9d2: push   r14
    0x223f9d4: push   rbx
    0x223f9d5: mov    rbx,rdi
    0x223f9d8: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x223f9dd: mov    rax,QWORD PTR [rip+0x18d5c9c]        # 3b15680 <vtable for GameCore::Definition::NamedDesert+0xef458>
    0x223f9e4: add    rax,0x10
    0x223f9e8: mov    QWORD PTR [rbx],rax
    0x223f9eb: lea    r14,[rbx+0x20]
    0x223f9ef: mov    rdi,r14
    0x223f9f2: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x223f9f7: lea    rdi,[rbx+0x28]
    0x223f9fb: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x223fa00: add    rbx,0x30
    0x223fa04: mov    rdi,rbx
    0x223fa07: pop    rbx
    0x223fa08: pop    r14
    0x223fa0a: pop    r15
    0x223fa0c: jmp    1e71a00 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civilization>::DefinitionReferenceCollection()@plt>
    0x223fa11: mov    r15,rax
    0x223fa14: mov    rdi,r14
    0x223fa17: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x223fa1c: jmp    223fa21
    0x223fa1e: mov    r15,rax
    0x223fa21: mov    rdi,rbx
    0x223fa24: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x223fa29: mov    rdi,r15
    0x223fa2c: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x223f9d0);
}

// XP2 pending 0x227e220
// XP2 pending 0x227e260
void NamedDesert::Destruct() {
    /* XP2 assembly
    0x227e220: push   rbx
    0x227e221: mov    rbx,rdi
    0x227e224: mov    rax,QWORD PTR [rip+0x1897455]        # 3b15680 <vtable for GameCore::Definition::NamedDesert+0xef458>
    0x227e22b: add    rax,0x10
    0x227e22f: mov    QWORD PTR [rbx],rax
    0x227e232: lea    rdi,[rbx+0x30]
    0x227e236: call   1eb4a40 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civilization>::~DefinitionReferenceCollection()@plt>
    0x227e23b: lea    rdi,[rbx+0x28]
    0x227e23f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227e244: lea    rdi,[rbx+0x20]
    0x227e248: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227e24d: mov    rdi,rbx
    0x227e250: pop    rbx
    0x227e251: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227e260: push   rbx
    0x227e261: mov    rbx,rdi
    0x227e264: call   1e87c00 <GameCore::Definition::NamedDesert::~NamedDesert()@plt>
    0x227e269: mov    rdi,rbx
    0x227e26c: pop    rbx
    0x227e26d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x227e220);
}

// XP2 pending 0x231d0f0
void NamedDesert::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231d0f0: push   r14
    0x231d0f2: push   rbx
    0x231d0f3: push   rax
    0x231d0f4: mov    r14,rsi
    0x231d0f7: mov    rbx,rdi
    0x231d0fa: call   1f75210 <GameCore::Definition::NamedDesert::GetTypeName() const@plt>
    0x231d0ff: mov    rdi,rbx
    0x231d102: mov    rsi,r14
    0x231d105: mov    rdx,rax
    0x231d108: add    rsp,0x8
    0x231d10c: pop    rbx
    0x231d10d: pop    r14
    0x231d10f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    ::xp2::unimplemented(0x231d0f0);
}

// Linux XP2 RVA 0x231d120
const char* NamedDesert::GetTypeName() const {
    return m_NamedDesertType.c_str();
}

} // namespace GameCore::Definition
