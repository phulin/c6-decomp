#include "GameCore/Definition/named_volcano.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2204520
void NamedVolcano::SetName(const char* name) {
    m_Name = name ? name : "";
}

// Linux XP2 RVA 0x2204540
void NamedVolcano::SetNamedVolcanoType(const char* namedVolcanoType) {
    m_NamedVolcanoType = namedVolcanoType ? namedVolcanoType : "";
    m_NamedVolcanoTypeHash = namedVolcanoType ? c6::initialization::MakeHash(namedVolcanoType) : 0;
}

// XP2 pending 0x2240c90
void NamedVolcano::Construct() {
    /* XP2 assembly
    0x2240c90: push   r15
    0x2240c92: push   r14
    0x2240c94: push   rbx
    0x2240c95: mov    rbx,rdi
    0x2240c98: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2240c9d: mov    rax,QWORD PTR [rip+0x18cc204]        # 3b0cea8 <vtable for GameCore::Definition::NamedVolcano+0xe6980>
    0x2240ca4: add    rax,0x10
    0x2240ca8: mov    QWORD PTR [rbx],rax
    0x2240cab: lea    r14,[rbx+0x20]
    0x2240caf: mov    rdi,r14
    0x2240cb2: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2240cb7: lea    rdi,[rbx+0x28]
    0x2240cbb: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2240cc0: add    rbx,0x30
    0x2240cc4: mov    rdi,rbx
    0x2240cc7: pop    rbx
    0x2240cc8: pop    r14
    0x2240cca: pop    r15
    0x2240ccc: jmp    1e71a00 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civilization>::DefinitionReferenceCollection()@plt>
    0x2240cd1: mov    r15,rax
    0x2240cd4: mov    rdi,r14
    0x2240cd7: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2240cdc: jmp    2240ce1
    0x2240cde: mov    r15,rax
    0x2240ce1: mov    rdi,rbx
    0x2240ce4: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2240ce9: mov    rdi,r15
    0x2240cec: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2240c90);
}

// XP2 pending 0x227e640
// XP2 pending 0x227e680
void NamedVolcano::Destruct() {
    /* XP2 assembly
    0x227e640: push   rbx
    0x227e641: mov    rbx,rdi
    0x227e644: mov    rax,QWORD PTR [rip+0x188e85d]        # 3b0cea8 <vtable for GameCore::Definition::NamedVolcano+0xe6980>
    0x227e64b: add    rax,0x10
    0x227e64f: mov    QWORD PTR [rbx],rax
    0x227e652: lea    rdi,[rbx+0x30]
    0x227e656: call   1eb4a40 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civilization>::~DefinitionReferenceCollection()@plt>
    0x227e65b: lea    rdi,[rbx+0x28]
    0x227e65f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227e664: lea    rdi,[rbx+0x20]
    0x227e668: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227e66d: mov    rdi,rbx
    0x227e670: pop    rbx
    0x227e671: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227e680: push   rbx
    0x227e681: mov    rbx,rdi
    0x227e684: call   1f1a2c0 <GameCore::Definition::NamedVolcano::~NamedVolcano()@plt>
    0x227e689: mov    rdi,rbx
    0x227e68c: pop    rbx
    0x227e68d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x227e640);
}

// XP2 pending 0x231d2d0
void NamedVolcano::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231d2d0: push   r14
    0x231d2d2: push   rbx
    0x231d2d3: push   rax
    0x231d2d4: mov    r14,rsi
    0x231d2d7: mov    rbx,rdi
    0x231d2da: call   1e4d600 <GameCore::Definition::NamedVolcano::GetTypeName() const@plt>
    0x231d2df: mov    rdi,rbx
    0x231d2e2: mov    rsi,r14
    0x231d2e5: mov    rdx,rax
    0x231d2e8: add    rsp,0x8
    0x231d2ec: pop    rbx
    0x231d2ed: pop    r14
    0x231d2ef: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    ::xp2::unimplemented(0x231d2d0);
}

// Linux XP2 RVA 0x231d300
const char* NamedVolcano::GetTypeName() const {
    return m_NamedVolcanoType.c_str();
}

} // namespace GameCore::Definition
