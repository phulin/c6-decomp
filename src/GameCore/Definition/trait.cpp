#include "GameCore/Definition/trait.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x221a140
void Trait::SetDescription(const char* description) {
    if (description) m_Description = description;
    else m_Description.reset();
}

// Linux XP2 RVA 0x221a1a0
void Trait::SetName(const char* name) {
    if (name) m_Name = name;
    else m_Name.reset();
}

// Linux XP2 RVA 0x221a200
void Trait::SetTraitType(const char* traitType) {
    m_TraitType = traitType ? traitType : "";
    m_TraitTypeHash = traitType ? c6::initialization::MakeHash(traitType) : 0;
}

// XP2 pending 0x2272960
void Trait::Construct() {
    /* XP2 assembly
    0x2272960: push   r15
    0x2272962: push   r14
    0x2272964: push   r12
    0x2272966: push   rbx
    0x2272967: push   rax
    0x2272968: mov    rbx,rdi
    0x227296b: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2272970: mov    rax,QWORD PTR [rip+0x189cf81]        # 3b0f8f8 <vtable for GameCore::Definition::Trait+0xe7cd0>
    0x2272977: add    rax,0x10
    0x227297b: mov    QWORD PTR [rbx],rax
    0x227297e: lea    r14,[rbx+0x20]
    0x2272982: mov    rdi,r14
    0x2272985: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x227298a: lea    r12,[rbx+0x30]
    0x227298e: mov    rdi,r12
    0x2272991: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2272996: lea    rdi,[rbx+0x40]
    0x227299a: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x227299f: add    rbx,0x50
    0x22729a3: mov    rdi,rbx
    0x22729a6: add    rsp,0x8
    0x22729aa: pop    rbx
    0x22729ab: pop    r12
    0x22729ad: pop    r14
    0x22729af: pop    r15
    0x22729b1: jmp    1ebe3f0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::TraitModifier>::DefinitionReferenceCollection()@plt>
    0x22729b6: mov    r15,rax
    0x22729b9: mov    rdi,r12
    0x22729bc: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22729c1: jmp    22729c6
    0x22729c3: mov    r15,rax
    0x22729c6: mov    rdi,r14
    0x22729c9: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22729ce: jmp    22729d3
    0x22729d0: mov    r15,rax
    0x22729d3: mov    rdi,rbx
    0x22729d6: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x22729db: mov    rdi,r15
    0x22729de: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2272960);
}

// XP2 pending 0x2280ee0
// XP2 pending 0x2280f20
void Trait::Destruct() {
    /* XP2 assembly
    0x2280ee0: push   rbx
    0x2280ee1: mov    rbx,rdi
    0x2280ee4: mov    rax,QWORD PTR [rip+0x188ea0d]        # 3b0f8f8 <vtable for GameCore::Definition::Trait+0xe7cd0>
    0x2280eeb: add    rax,0x10
    0x2280eef: mov    QWORD PTR [rbx],rax
    0x2280ef2: lea    rdi,[rbx+0x50]
    0x2280ef6: call   1f04030 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::TraitModifier>::~DefinitionReferenceCollection()@plt>
    0x2280efb: lea    rdi,[rbx+0x40]
    0x2280eff: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2280f04: lea    rdi,[rbx+0x30]
    0x2280f08: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2280f0d: lea    rdi,[rbx+0x20]
    0x2280f11: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2280f16: mov    rdi,rbx
    0x2280f19: pop    rbx
    0x2280f1a: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x2280f20: push   rbx
    0x2280f21: mov    rbx,rdi
    0x2280f24: call   1e3d510 <GameCore::Definition::Trait::~Trait()@plt>
    0x2280f29: mov    rdi,rbx
    0x2280f2c: pop    rbx
    0x2280f2d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2280ee0);
}

// XP2 pending 0x231ea60
void Trait::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231ea60: push   r14
    0x231ea62: push   rbx
    0x231ea63: push   rax
    0x231ea64: mov    r14,rsi
    0x231ea67: mov    rbx,rdi
    0x231ea6a: call   1f50c40 <GameCore::Definition::Trait::GetTypeName() const@plt>
    0x231ea6f: mov    rdi,rbx
    0x231ea72: mov    rsi,r14
    0x231ea75: mov    rdx,rax
    0x231ea78: add    rsp,0x8
    0x231ea7c: pop    rbx
    0x231ea7d: pop    r14
    0x231ea7f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    ::xp2::unimplemented(0x231ea60);
}

// Linux XP2 RVA 0x231ea90
const char* Trait::GetTypeName() const {
    return m_TraitType.c_str();
}

// Linux XP2 RVA 0x263d5c0
const char* Trait::GetTraitType() const {
    return m_TraitType.c_str();
}

} // namespace GameCore::Definition
