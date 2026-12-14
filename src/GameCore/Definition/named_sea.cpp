#include "GameCore/Definition/named_sea.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x22042d0
void NamedSea::SetName(const char* name) {
    m_Name = name ? name : "";
}

// Linux XP2 RVA 0x22042f0
void NamedSea::SetNamedSeaType(const char* namedSeaType) {
    m_NamedSeaType = namedSeaType ? namedSeaType : "";
    m_NamedSeaTypeHash = namedSeaType ? c6::initialization::MakeHash(namedSeaType) : 0;
}

// XP2 pending 0x2240970
void NamedSea::Construct() {
    /* XP2 assembly
    0x2240970: push   r15
    0x2240972: push   r14
    0x2240974: push   rbx
    0x2240975: mov    rbx,rdi
    0x2240978: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x224097d: mov    rax,QWORD PTR [rip+0x18cd7ac]        # 3b0e130 <vtable for GameCore::Definition::NamedSea+0xe7c88>
    0x2240984: add    rax,0x10
    0x2240988: mov    QWORD PTR [rbx],rax
    0x224098b: lea    r14,[rbx+0x20]
    0x224098f: mov    rdi,r14
    0x2240992: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2240997: lea    rdi,[rbx+0x28]
    0x224099b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x22409a0: add    rbx,0x30
    0x22409a4: mov    rdi,rbx
    0x22409a7: pop    rbx
    0x22409a8: pop    r14
    0x22409aa: pop    r15
    0x22409ac: jmp    1e71a00 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civilization>::DefinitionReferenceCollection()@plt>
    0x22409b1: mov    r15,rax
    0x22409b4: mov    rdi,r14
    0x22409b7: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22409bc: jmp    22409c1
    0x22409be: mov    r15,rax
    0x22409c1: mov    rdi,rbx
    0x22409c4: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x22409c9: mov    rdi,r15
    0x22409cc: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2240970);
}

// XP2 pending 0x227e590
// XP2 pending 0x227e5d0
void NamedSea::Destruct() {
    /* XP2 assembly
    0x227e590: push   rbx
    0x227e591: mov    rbx,rdi
    0x227e594: mov    rax,QWORD PTR [rip+0x188fb95]        # 3b0e130 <vtable for GameCore::Definition::NamedSea+0xe7c88>
    0x227e59b: add    rax,0x10
    0x227e59f: mov    QWORD PTR [rbx],rax
    0x227e5a2: lea    rdi,[rbx+0x30]
    0x227e5a6: call   1eb4a40 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civilization>::~DefinitionReferenceCollection()@plt>
    0x227e5ab: lea    rdi,[rbx+0x28]
    0x227e5af: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227e5b4: lea    rdi,[rbx+0x20]
    0x227e5b8: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227e5bd: mov    rdi,rbx
    0x227e5c0: pop    rbx
    0x227e5c1: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227e5d0: push   rbx
    0x227e5d1: mov    rbx,rdi
    0x227e5d4: call   1e0a6c0 <GameCore::Definition::NamedSea::~NamedSea()@plt>
    0x227e5d9: mov    rdi,rbx
    0x227e5dc: pop    rbx
    0x227e5dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x227e590);
}

// XP2 pending 0x231d280
void NamedSea::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231d280: push   r14
    0x231d282: push   rbx
    0x231d283: push   rax
    0x231d284: mov    r14,rsi
    0x231d287: mov    rbx,rdi
    0x231d28a: call   1faff70 <GameCore::Definition::NamedSea::GetTypeName() const@plt>
    0x231d28f: mov    rdi,rbx
    0x231d292: mov    rsi,r14
    0x231d295: mov    rdx,rax
    0x231d298: add    rsp,0x8
    0x231d29c: pop    rbx
    0x231d29d: pop    r14
    0x231d29f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    ::xp2::unimplemented(0x231d280);
}

// Linux XP2 RVA 0x231d2b0
const char* NamedSea::GetTypeName() const {
    return m_NamedSeaType.c_str();
}

} // namespace GameCore::Definition
