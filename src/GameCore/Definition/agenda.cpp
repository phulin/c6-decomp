#include "GameCore/Definition/agenda.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x210b400
int32_t Agenda::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x214f8a0
const char* Agenda::GetOperationList() const {
    return m_OperationList ? m_OperationList->c_str() : nullptr;
}

// Linux XP2 RVA 0x21e7f80
void Agenda::SetAgendaType(const char* agendaType) {
    m_AgendaType = agendaType ? agendaType : "";
    m_AgendaTypeHash = agendaType ? c6::initialization::MakeHash(agendaType) : 0;
}

// Linux XP2 RVA 0x21e7fc0
void Agenda::SetDescription(const char* description) {
    m_Description = description ? description : "";
}

// Linux XP2 RVA 0x21e7fe0
void Agenda::SetName(const char* name) {
    m_Name = name ? name : "";
}

// Linux XP2 RVA 0x21e8000
void Agenda::SetOperationList(const char* operationList) {
    if (operationList) m_OperationList = operationList;
    else m_OperationList.reset();
}

// XP2 pending 0x2220790
void Agenda::Construct() {
    /* XP2 assembly
    0x2220790: push   r15
    0x2220792: push   r14
    0x2220794: push   r13
    0x2220796: push   r12
    0x2220798: push   rbx
    0x2220799: mov    rbx,rdi
    0x222079c: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x22207a1: mov    rax,QWORD PTR [rip+0x18f7400]        # 3b17ba8 <vtable for GameCore::Definition::Agenda+0xf4780>
    0x22207a8: add    rax,0x10
    0x22207ac: mov    QWORD PTR [rbx],rax
    0x22207af: lea    r14,[rbx+0x20]
    0x22207b3: mov    rdi,r14
    0x22207b6: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x22207bb: lea    r15,[rbx+0x28]
    0x22207bf: mov    rdi,r15
    0x22207c2: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x22207c7: lea    r13,[rbx+0x30]
    0x22207cb: mov    rdi,r13
    0x22207ce: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x22207d3: lea    rdi,[rbx+0x38]
    0x22207d7: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x22207dc: lea    rdi,[rbx+0x48]
    0x22207e0: call   1f2ca00 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Agenda>::DefinitionReferenceCollection()@plt>
    0x22207e5: lea    rdi,[rbx+0x60]
    0x22207e9: call   1f32610 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomAgenda>::DefinitionReferenceCollection()@plt>
    0x22207ee: lea    rdi,[rbx+0x78]
    0x22207f2: call   1f2ca00 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Agenda>::DefinitionReferenceCollection()@plt>
    0x22207f7: add    rbx,0x90
    0x22207fe: mov    rdi,rbx
    0x2220801: pop    rbx
    0x2220802: pop    r12
    0x2220804: pop    r13
    0x2220806: pop    r14
    0x2220808: pop    r15
    0x222080a: jmp    1e1f280 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Trait>::DefinitionReferenceCollection()@plt>
    0x222080f: mov    r12,rax
    0x2220812: mov    rdi,r13
    0x2220815: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x222081a: jmp    222081f
    0x222081c: mov    r12,rax
    0x222081f: mov    rdi,r15
    0x2220822: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2220827: jmp    222082c
    0x2220829: mov    r12,rax
    0x222082c: mov    rdi,r14
    0x222082f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2220834: jmp    2220839
    0x2220836: mov    r12,rax
    0x2220839: mov    rdi,rbx
    0x222083c: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2220841: mov    rdi,r12
    0x2220844: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2220790);
}

// Linux XP2 RVA 0x2220850
void Agenda::SetDatabaseRowId(int32_t rowId) {
    m_DatabaseRowId = rowId;
}

// XP2 pending 0x2278180
// XP2 pending 0x22781f0
void Agenda::Destruct() {
    /* XP2 assembly
    0x2278180: push   rbx
    0x2278181: mov    rbx,rdi
    0x2278184: mov    rax,QWORD PTR [rip+0x189fa1d]        # 3b17ba8 <vtable for GameCore::Definition::Agenda+0xf4780>
    0x227818b: add    rax,0x10
    0x227818f: mov    QWORD PTR [rbx],rax
    0x2278192: lea    rdi,[rbx+0x90]
    0x2278199: call   1f6a3a0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Trait>::~DefinitionReferenceCollection()@plt>
    0x227819e: lea    rdi,[rbx+0x78]
    0x22781a2: call   1fa2530 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Agenda>::~DefinitionReferenceCollection()@plt>
    0x22781a7: lea    rdi,[rbx+0x60]
    0x22781ab: call   1ef9460 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomAgenda>::~DefinitionReferenceCollection()@plt>
    0x22781b0: lea    rdi,[rbx+0x48]
    0x22781b4: call   1fa2530 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Agenda>::~DefinitionReferenceCollection()@plt>
    0x22781b9: lea    rdi,[rbx+0x38]
    0x22781bd: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22781c2: lea    rdi,[rbx+0x30]
    0x22781c6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22781cb: lea    rdi,[rbx+0x28]
    0x22781cf: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22781d4: lea    rdi,[rbx+0x20]
    0x22781d8: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22781dd: mov    rdi,rbx
    0x22781e0: pop    rbx
    0x22781e1: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x22781f0: push   rbx
    0x22781f1: mov    rbx,rdi
    0x22781f4: call   1f5a3e0 <GameCore::Definition::Agenda::~Agenda()@plt>
    0x22781f9: mov    rdi,rbx
    0x22781fc: pop    rbx
    0x22781fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2278180);
}

// Linux XP2 RVA 0x2282510
void Agenda::SetFirstExclusions(GameCore::Definition::AgendaReferenceCollection && firstExclusions) {
    m_FirstExclusions = std::move(firstExclusions);
}

// XP2 pending 0x231a990
void Agenda::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231a990: push   r14
    0x231a992: push   rbx
    0x231a993: push   rax
    0x231a994: mov    r14,rsi
    0x231a997: mov    rbx,rdi
    0x231a99a: call   1fa0130 <GameCore::Definition::Agenda::GetTypeName() const@plt>
    0x231a99f: mov    rdi,rbx
    0x231a9a2: mov    rsi,r14
    0x231a9a5: mov    rdx,rax
    0x231a9a8: add    rsp,0x8
    0x231a9ac: pop    rbx
    0x231a9ad: pop    r14
    0x231a9af: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    ::xp2::unimplemented(0x231a990);
}

// Linux XP2 RVA 0x231a9c0
const char* Agenda::GetTypeName() const {
    return m_AgendaType.c_str();
}

// Linux XP2 RVA 0x26ae8e0
const char* Agenda::GetName() const {
    return m_Name.c_str();
}

} // namespace GameCore::Definition
