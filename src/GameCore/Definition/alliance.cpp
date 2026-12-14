#include "GameCore/Definition/alliance.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21e8dd0
void Alliance::SetAllianceType(const char* allianceType) {
    if (allianceType) m_AllianceType = allianceType;
    else m_AllianceType.reset();
    m_AllianceTypeHash = allianceType ? c6::initialization::MakeHash(allianceType) : 0;
}

// Linux XP2 RVA 0x21e8e50
void Alliance::SetDescription(const char* description) {
    m_Description = description ? description : "";
}

// Linux XP2 RVA 0x21e8e70
void Alliance::SetName(const char* name) {
    m_Name = name ? name : "";
}

// XP2 pending 0x2221860
void Alliance::Construct() {
    /* XP2 assembly
    0x2221860: push   r15
    0x2221862: push   r14
    0x2221864: push   r12
    0x2221866: push   rbx
    0x2221867: push   rax
    0x2221868: mov    rbx,rdi
    0x222186b: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2221870: mov    rax,QWORD PTR [rip+0x18ef901]        # 3b11178 <vtable for GameCore::Definition::Alliance+0xedb10>
    0x2221877: add    rax,0x10
    0x222187b: mov    QWORD PTR [rbx],rax
    0x222187e: lea    r14,[rbx+0x20]
    0x2221882: mov    rdi,r14
    0x2221885: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x222188a: lea    r12,[rbx+0x28]
    0x222188e: mov    rdi,r12
    0x2221891: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2221896: lea    rdi,[rbx+0x30]
    0x222189a: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x222189f: add    rbx,0x40
    0x22218a3: mov    rdi,rbx
    0x22218a6: add    rsp,0x8
    0x22218aa: pop    rbx
    0x22218ab: pop    r12
    0x22218ad: pop    r14
    0x22218af: pop    r15
    0x22218b1: jmp    1efd3d0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticAction>::DefinitionReferenceCollection()@plt>
    0x22218b6: mov    r15,rax
    0x22218b9: mov    rdi,r12
    0x22218bc: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22218c1: jmp    22218c6
    0x22218c3: mov    r15,rax
    0x22218c6: mov    rdi,r14
    0x22218c9: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22218ce: jmp    22218d3
    0x22218d0: mov    r15,rax
    0x22218d3: mov    rdi,rbx
    0x22218d6: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x22218db: mov    rdi,r15
    0x22218de: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2221860);
}

// XP2 pending 0x2278570
// XP2 pending 0x22785b0
void Alliance::Destruct() {
    /* XP2 assembly
    0x2278570: push   rbx
    0x2278571: mov    rbx,rdi
    0x2278574: mov    rax,QWORD PTR [rip+0x1898bfd]        # 3b11178 <vtable for GameCore::Definition::Alliance+0xedb10>
    0x227857b: add    rax,0x10
    0x227857f: mov    QWORD PTR [rbx],rax
    0x2278582: lea    rdi,[rbx+0x40]
    0x2278586: call   1eb82e0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticAction>::~DefinitionReferenceCollection()@plt>
    0x227858b: lea    rdi,[rbx+0x30]
    0x227858f: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2278594: lea    rdi,[rbx+0x28]
    0x2278598: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227859d: lea    rdi,[rbx+0x20]
    0x22785a1: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22785a6: mov    rdi,rbx
    0x22785a9: pop    rbx
    0x22785aa: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x22785b0: push   rbx
    0x22785b1: mov    rbx,rdi
    0x22785b4: call   1e17360 <GameCore::Definition::Alliance::~Alliance()@plt>
    0x22785b9: mov    rdi,rbx
    0x22785bc: pop    rbx
    0x22785bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2278570);
}

// XP2 pending 0x231ab90
void Alliance::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231ab90: push   r14
    0x231ab92: push   rbx
    0x231ab93: push   rax
    0x231ab94: mov    r14,rsi
    0x231ab97: mov    rbx,rdi
    0x231ab9a: call   1effde0 <GameCore::Definition::Alliance::GetTypeName() const@plt>
    0x231ab9f: mov    rdi,rbx
    0x231aba2: mov    rsi,r14
    0x231aba5: mov    rdx,rax
    0x231aba8: add    rsp,0x8
    0x231abac: pop    rbx
    0x231abad: pop    r14
    0x231abaf: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    ::xp2::unimplemented(0x231ab90);
}

// Linux XP2 RVA 0x295c0b0
const char* Alliance::GetName() const {
    return m_Name.c_str();
}

} // namespace GameCore::Definition
