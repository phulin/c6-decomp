#include "GameCore/Definition/random_agenda.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2207d80
void RandomAgenda::SetAgendaType(const char* agendaType) {
    m_AgendaType = agendaType ? agendaType : "";
    m_AgendaTypeHash = agendaType ? c6::initialization::MakeHash(agendaType) : 0;
}

// XP2 pending 0x2244340
void RandomAgenda::Construct() {
    /* XP2 assembly
    0x2244340: push   r14
    0x2244342: push   rbx
    0x2244343: push   rax
    0x2244344: mov    rbx,rdi
    0x2244347: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x224434c: mov    rax,QWORD PTR [rip+0x18ca71d]        # 3b0ea70 <vtable for GameCore::Definition::RandomAgenda+0xe7f48>
    0x2244353: add    rax,0x10
    0x2244357: mov    QWORD PTR [rbx],rax
    0x224435a: lea    rdi,[rbx+0x20]
    0x224435e: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2244363: add    rbx,0x30
    0x2244367: mov    rdi,rbx
    0x224436a: add    rsp,0x8
    0x224436e: pop    rbx
    0x224436f: pop    r14
    0x2244371: jmp    1f16160 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Leader>::DefinitionReferenceCollection()@plt>
    0x2244376: mov    r14,rax
    0x2244379: mov    rdi,rbx
    0x224437c: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2244381: mov    rdi,r14
    0x2244384: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2244340);
}

// XP2 pending 0x227f0f0
// XP2 pending 0x227f120
void RandomAgenda::Destruct() {
    /* XP2 assembly
    0x227f0f0: push   rbx
    0x227f0f1: mov    rbx,rdi
    0x227f0f4: mov    rax,QWORD PTR [rip+0x188f975]        # 3b0ea70 <vtable for GameCore::Definition::RandomAgenda+0xe7f48>
    0x227f0fb: add    rax,0x10
    0x227f0ff: mov    QWORD PTR [rbx],rax
    0x227f102: lea    rdi,[rbx+0x30]
    0x227f106: call   1e06f80 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Leader>::~DefinitionReferenceCollection()@plt>
    0x227f10b: lea    rdi,[rbx+0x20]
    0x227f10f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227f114: mov    rdi,rbx
    0x227f117: pop    rbx
    0x227f118: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227f120: push   rbx
    0x227f121: mov    rbx,rdi
    0x227f124: call   1f920d0 <GameCore::Definition::RandomAgenda::~RandomAgenda()@plt>
    0x227f129: mov    rdi,rbx
    0x227f12c: pop    rbx
    0x227f12d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x227f0f0);
}

// XP2 pending 0x231d880
void RandomAgenda::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231d880: push   r14
    0x231d882: push   rbx
    0x231d883: push   rax
    0x231d884: mov    r14,rsi
    0x231d887: mov    rbx,rdi
    0x231d88a: call   1e95ef0 <GameCore::Definition::RandomAgenda::GetTypeName() const@plt>
    0x231d88f: mov    rdi,rbx
    0x231d892: mov    rsi,r14
    0x231d895: mov    rdx,rax
    0x231d898: add    rsp,0x8
    0x231d89c: pop    rbx
    0x231d89d: pop    r14
    0x231d89f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    ::xp2::unimplemented(0x231d880);
}

// Linux XP2 RVA 0x231d8b0
const char* RandomAgenda::GetTypeName() const {
    return m_AgendaType.c_str();
}

} // namespace GameCore::Definition
