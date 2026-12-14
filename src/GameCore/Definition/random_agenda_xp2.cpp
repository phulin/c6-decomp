#include "GameCore/Definition/random_agenda_xp2.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x22083b0
void RandomAgenda_XP2::SetAgendaTag(const char* agendaTag) {
    m_AgendaTag = agendaTag ? agendaTag : "";
}

// Linux XP2 RVA 0x22083d0
void RandomAgenda_XP2::SetAgendaType(const char* agendaType) {
    m_AgendaType = agendaType ? agendaType : "";
    m_AgendaTypeHash = agendaType ? c6::initialization::MakeHash(agendaType) : 0;
}

// XP2 pending 0x2244e40
void RandomAgenda_XP2::Construct() {
    /* XP2 assembly
    0x2244e40: push   r15
    0x2244e42: push   r14
    0x2244e44: push   rbx
    0x2244e45: mov    rbx,rdi
    0x2244e48: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2244e4d: mov    rax,QWORD PTR [rip+0x18cc4dc]        # 3b11330 <vtable for GameCore::Definition::RandomAgenda_XP2+0xea6c8>
    0x2244e54: add    rax,0x10
    0x2244e58: mov    QWORD PTR [rbx],rax
    0x2244e5b: lea    r14,[rbx+0x20]
    0x2244e5f: mov    rdi,r14
    0x2244e62: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2244e67: lea    rdi,[rbx+0x28]
    0x2244e6b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2244e70: add    rbx,0x40
    0x2244e74: mov    rdi,rbx
    0x2244e77: pop    rbx
    0x2244e78: pop    r14
    0x2244e7a: pop    r15
    0x2244e7c: jmp    1f32610 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomAgenda>::DefinitionReferenceCollection()@plt>
    0x2244e81: mov    r15,rax
    0x2244e84: mov    rdi,r14
    0x2244e87: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2244e8c: jmp    2244e91
    0x2244e8e: mov    r15,rax
    0x2244e91: mov    rdi,rbx
    0x2244e94: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2244e99: mov    rdi,r15
    0x2244e9c: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2244e40);
}

// XP2 pending 0x227f310
// XP2 pending 0x227f350
void RandomAgenda_XP2::Destruct() {
    /* XP2 assembly
    0x227f310: push   rbx
    0x227f311: mov    rbx,rdi
    0x227f314: mov    rax,QWORD PTR [rip+0x1892015]        # 3b11330 <vtable for GameCore::Definition::RandomAgenda_XP2+0xea6c8>
    0x227f31b: add    rax,0x10
    0x227f31f: mov    QWORD PTR [rbx],rax
    0x227f322: lea    rdi,[rbx+0x40]
    0x227f326: call   1ef9460 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomAgenda>::~DefinitionReferenceCollection()@plt>
    0x227f32b: lea    rdi,[rbx+0x28]
    0x227f32f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227f334: lea    rdi,[rbx+0x20]
    0x227f338: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227f33d: mov    rdi,rbx
    0x227f340: pop    rbx
    0x227f341: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227f350: push   rbx
    0x227f351: mov    rbx,rdi
    0x227f354: call   1dff4e0 <GameCore::Definition::RandomAgenda_XP2::~RandomAgenda_XP2()@plt>
    0x227f359: mov    rdi,rbx
    0x227f35c: pop    rbx
    0x227f35d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x227f310);
}

// XP2 pending 0x231d8c0
void RandomAgenda_XP2::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231d8c0: push   r14
    0x231d8c2: push   rbx
    0x231d8c3: push   rax
    0x231d8c4: mov    r14,rsi
    0x231d8c7: mov    rbx,rdi
    0x231d8ca: call   1e49ce0 <GameCore::Definition::RandomAgenda_XP2::GetTypeName() const@plt>
    0x231d8cf: mov    rdi,rbx
    0x231d8d2: mov    rsi,r14
    0x231d8d5: mov    rdx,rax
    0x231d8d8: add    rsp,0x8
    0x231d8dc: pop    rbx
    0x231d8dd: pop    r14
    0x231d8df: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    ::xp2::unimplemented(0x231d8c0);
}

// Linux XP2 RVA 0x231d8f0
const char* RandomAgenda_XP2::GetTypeName() const {
    return m_AgendaType.c_str();
}

} // namespace GameCore::Definition
