#include "GameCore/Definition/named_ocean.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2203e30
void NamedOcean::SetName(const char* name) {
    m_Name = name ? name : "";
}

// Linux XP2 RVA 0x2203e50
void NamedOcean::SetNamedOceanType(const char* namedOceanType) {
    m_NamedOceanType = namedOceanType ? namedOceanType : "";
    m_NamedOceanTypeHash = namedOceanType ? c6::initialization::MakeHash(namedOceanType) : 0;
}

// XP2 pending 0x2240330
void NamedOcean::Construct() {
    /* XP2 assembly
    0x2240330: push   r15
    0x2240332: push   r14
    0x2240334: push   rbx
    0x2240335: mov    rbx,rdi
    0x2240338: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x224033d: mov    rax,QWORD PTR [rip+0x18d37b4]        # 3b13af8 <vtable for GameCore::Definition::NamedOcean+0xed750>
    0x2240344: add    rax,0x10
    0x2240348: mov    QWORD PTR [rbx],rax
    0x224034b: lea    r14,[rbx+0x20]
    0x224034f: mov    rdi,r14
    0x2240352: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2240357: lea    rdi,[rbx+0x28]
    0x224035b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2240360: add    rbx,0x30
    0x2240364: mov    rdi,rbx
    0x2240367: pop    rbx
    0x2240368: pop    r14
    0x224036a: pop    r15
    0x224036c: jmp    1e71a00 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civilization>::DefinitionReferenceCollection()@plt>
    0x2240371: mov    r15,rax
    0x2240374: mov    rdi,r14
    0x2240377: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x224037c: jmp    2240381
    0x224037e: mov    r15,rax
    0x2240381: mov    rdi,rbx
    0x2240384: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2240389: mov    rdi,r15
    0x224038c: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2240330);
}

// XP2 pending 0x227e430
// XP2 pending 0x227e470
void NamedOcean::Destruct() {
    /* XP2 assembly
    0x227e430: push   rbx
    0x227e431: mov    rbx,rdi
    0x227e434: mov    rax,QWORD PTR [rip+0x18956bd]        # 3b13af8 <vtable for GameCore::Definition::NamedOcean+0xed750>
    0x227e43b: add    rax,0x10
    0x227e43f: mov    QWORD PTR [rbx],rax
    0x227e442: lea    rdi,[rbx+0x30]
    0x227e446: call   1eb4a40 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civilization>::~DefinitionReferenceCollection()@plt>
    0x227e44b: lea    rdi,[rbx+0x28]
    0x227e44f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227e454: lea    rdi,[rbx+0x20]
    0x227e458: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227e45d: mov    rdi,rbx
    0x227e460: pop    rbx
    0x227e461: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227e470: push   rbx
    0x227e471: mov    rbx,rdi
    0x227e474: call   1e115c0 <GameCore::Definition::NamedOcean::~NamedOcean()@plt>
    0x227e479: mov    rdi,rbx
    0x227e47c: pop    rbx
    0x227e47d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x227e430);
}

// XP2 pending 0x231d1e0
void NamedOcean::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231d1e0: push   r14
    0x231d1e2: push   rbx
    0x231d1e3: push   rax
    0x231d1e4: mov    r14,rsi
    0x231d1e7: mov    rbx,rdi
    0x231d1ea: call   1f4ab20 <GameCore::Definition::NamedOcean::GetTypeName() const@plt>
    0x231d1ef: mov    rdi,rbx
    0x231d1f2: mov    rsi,r14
    0x231d1f5: mov    rdx,rax
    0x231d1f8: add    rsp,0x8
    0x231d1fc: pop    rbx
    0x231d1fd: pop    r14
    0x231d1ff: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    ::xp2::unimplemented(0x231d1e0);
}

// Linux XP2 RVA 0x231d210
const char* NamedOcean::GetTypeName() const {
    return m_NamedOceanType.c_str();
}

} // namespace GameCore::Definition
