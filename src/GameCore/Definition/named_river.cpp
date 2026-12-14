#include "GameCore/Definition/named_river.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2204080
void NamedRiver::SetName(const char* name) {
    m_Name = name ? name : "";
}

// Linux XP2 RVA 0x22040a0
void NamedRiver::SetNamedRiverType(const char* namedRiverType) {
    m_NamedRiverType = namedRiverType ? namedRiverType : "";
    m_NamedRiverTypeHash = namedRiverType ? c6::initialization::MakeHash(namedRiverType) : 0;
}

// XP2 pending 0x2240650
void NamedRiver::Construct() {
    /* XP2 assembly
    0x2240650: push   r15
    0x2240652: push   r14
    0x2240654: push   rbx
    0x2240655: mov    rbx,rdi
    0x2240658: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x224065d: mov    rax,QWORD PTR [rip+0x18dfdac]        # 3b20410 <vtable for GameCore::Definition::NamedRiver+0xf9fe8>
    0x2240664: add    rax,0x10
    0x2240668: mov    QWORD PTR [rbx],rax
    0x224066b: lea    r14,[rbx+0x20]
    0x224066f: mov    rdi,r14
    0x2240672: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2240677: lea    rdi,[rbx+0x28]
    0x224067b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2240680: add    rbx,0x30
    0x2240684: mov    rdi,rbx
    0x2240687: pop    rbx
    0x2240688: pop    r14
    0x224068a: pop    r15
    0x224068c: jmp    1e71a00 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civilization>::DefinitionReferenceCollection()@plt>
    0x2240691: mov    r15,rax
    0x2240694: mov    rdi,r14
    0x2240697: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x224069c: jmp    22406a1
    0x224069e: mov    r15,rax
    0x22406a1: mov    rdi,rbx
    0x22406a4: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x22406a9: mov    rdi,r15
    0x22406ac: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2240650);
}

// XP2 pending 0x227e4e0
// XP2 pending 0x227e520
void NamedRiver::Destruct() {
    /* XP2 assembly
    0x227e4e0: push   rbx
    0x227e4e1: mov    rbx,rdi
    0x227e4e4: mov    rax,QWORD PTR [rip+0x18a1f25]        # 3b20410 <vtable for GameCore::Definition::NamedRiver+0xf9fe8>
    0x227e4eb: add    rax,0x10
    0x227e4ef: mov    QWORD PTR [rbx],rax
    0x227e4f2: lea    rdi,[rbx+0x30]
    0x227e4f6: call   1eb4a40 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civilization>::~DefinitionReferenceCollection()@plt>
    0x227e4fb: lea    rdi,[rbx+0x28]
    0x227e4ff: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227e504: lea    rdi,[rbx+0x20]
    0x227e508: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227e50d: mov    rdi,rbx
    0x227e510: pop    rbx
    0x227e511: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227e520: push   rbx
    0x227e521: mov    rbx,rdi
    0x227e524: call   1fb2a60 <GameCore::Definition::NamedRiver::~NamedRiver()@plt>
    0x227e529: mov    rdi,rbx
    0x227e52c: pop    rbx
    0x227e52d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x227e4e0);
}

// XP2 pending 0x231d230
void NamedRiver::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231d230: push   r14
    0x231d232: push   rbx
    0x231d233: push   rax
    0x231d234: mov    r14,rsi
    0x231d237: mov    rbx,rdi
    0x231d23a: call   1f6d8c0 <GameCore::Definition::NamedRiver::GetTypeName() const@plt>
    0x231d23f: mov    rdi,rbx
    0x231d242: mov    rsi,r14
    0x231d245: mov    rdx,rax
    0x231d248: add    rsp,0x8
    0x231d24c: pop    rbx
    0x231d24d: pop    r14
    0x231d24f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    ::xp2::unimplemented(0x231d230);
}

// Linux XP2 RVA 0x231d260
const char* NamedRiver::GetTypeName() const {
    return m_NamedRiverType.c_str();
}

} // namespace GameCore::Definition
