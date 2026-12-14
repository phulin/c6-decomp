#include "GameCore/Definition/unit_ability.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x221c1a0
void UnitAbility::SetDescription(const char* description) {
    if (description) m_Description = description;
    else m_Description.reset();
}

// Linux XP2 RVA 0x221c200
void UnitAbility::SetName(const char* name) {
    if (name) m_Name = name;
    else m_Name.reset();
}

// Linux XP2 RVA 0x221c260
void UnitAbility::SetUnitAbilityType(const char* unitAbilityType) {
    m_UnitAbilityType = unitAbilityType ? unitAbilityType : "";
    m_UnitAbilityTypeHash = unitAbilityType ? c6::initialization::MakeHash(unitAbilityType) : 0;
}

// XP2 pending 0x2275210
void UnitAbility::Construct() {
    /* XP2 assembly
    0x2275210: push   r15
    0x2275212: push   r14
    0x2275214: push   r12
    0x2275216: push   rbx
    0x2275217: push   rax
    0x2275218: mov    rbx,rdi
    0x227521b: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2275220: mov    rax,QWORD PTR [rip+0x18950d1]        # 3b0a2f8 <vtable for GameCore::Definition::UnitAbility+0xe24d0>
    0x2275227: add    rax,0x10
    0x227522b: mov    QWORD PTR [rbx],rax
    0x227522e: lea    r14,[rbx+0x20]
    0x2275232: mov    rdi,r14
    0x2275235: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x227523a: lea    r12,[rbx+0x30]
    0x227523e: mov    rdi,r12
    0x2275241: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2275246: lea    rdi,[rbx+0x40]
    0x227524a: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x227524f: add    rbx,0x50
    0x2275253: mov    rdi,rbx
    0x2275256: add    rsp,0x8
    0x227525a: pop    rbx
    0x227525b: pop    r12
    0x227525d: pop    r14
    0x227525f: pop    r15
    0x2275261: jmp    1f3a730 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitAbilityModifier>::DefinitionReferenceCollection()@plt>
    0x2275266: mov    r15,rax
    0x2275269: mov    rdi,r12
    0x227526c: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2275271: jmp    2275276
    0x2275273: mov    r15,rax
    0x2275276: mov    rdi,r14
    0x2275279: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227527e: jmp    2275283
    0x2275280: mov    r15,rax
    0x2275283: mov    rdi,rbx
    0x2275286: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x227528b: mov    rdi,r15
    0x227528e: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2275210);
}

// XP2 pending 0x2281450
// XP2 pending 0x2281490
void UnitAbility::Destruct() {
    /* XP2 assembly
    0x2281450: push   rbx
    0x2281451: mov    rbx,rdi
    0x2281454: mov    rax,QWORD PTR [rip+0x1888e9d]        # 3b0a2f8 <vtable for GameCore::Definition::UnitAbility+0xe24d0>
    0x228145b: add    rax,0x10
    0x228145f: mov    QWORD PTR [rbx],rax
    0x2281462: lea    rdi,[rbx+0x50]
    0x2281466: call   1eed420 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitAbilityModifier>::~DefinitionReferenceCollection()@plt>
    0x228146b: lea    rdi,[rbx+0x40]
    0x228146f: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2281474: lea    rdi,[rbx+0x30]
    0x2281478: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x228147d: lea    rdi,[rbx+0x20]
    0x2281481: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2281486: mov    rdi,rbx
    0x2281489: pop    rbx
    0x228148a: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x2281490: push   rbx
    0x2281491: mov    rbx,rdi
    0x2281494: call   1f3c7a0 <GameCore::Definition::UnitAbility::~UnitAbility()@plt>
    0x2281499: mov    rdi,rbx
    0x228149c: pop    rbx
    0x228149d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2281450);
}

// XP2 pending 0x231ee70
void UnitAbility::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231ee70: push   r14
    0x231ee72: push   rbx
    0x231ee73: push   rax
    0x231ee74: mov    r14,rsi
    0x231ee77: mov    rbx,rdi
    0x231ee7a: call   1efe5d0 <GameCore::Definition::UnitAbility::GetTypeName() const@plt>
    0x231ee7f: mov    rdi,rbx
    0x231ee82: mov    rsi,r14
    0x231ee85: mov    rdx,rax
    0x231ee88: add    rsp,0x8
    0x231ee8c: pop    rbx
    0x231ee8d: pop    r14
    0x231ee8f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    ::xp2::unimplemented(0x231ee70);
}

// Linux XP2 RVA 0x295b9e0
const char* UnitAbility::GetName() const {
    return m_Name ? m_Name->c_str() : nullptr;
}

} // namespace GameCore::Definition
