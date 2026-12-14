#include "GameCore/Definition/improvement_bonus_yield_change.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21ffd70
void Improvement_BonusYieldChange::SetImprovementType(const char* improvementType) {
    m_ImprovementType = improvementType ? improvementType : "";
}

// Linux XP2 RVA 0x21ffd90
void Improvement_BonusYieldChange::SetPrereqCivic(const char* prereqCivic) {
    if (prereqCivic) m_PrereqCivic = prereqCivic;
    else m_PrereqCivic.reset();
}

// Linux XP2 RVA 0x21ffdf0
void Improvement_BonusYieldChange::SetPrereqTech(const char* prereqTech) {
    if (prereqTech) m_PrereqTech = prereqTech;
    else m_PrereqTech.reset();
}

// Linux XP2 RVA 0x21ffe50
void Improvement_BonusYieldChange::SetYieldType(const char* yieldType) {
    m_YieldType = yieldType ? yieldType : "";
}

// XP2 pending 0x223b920
void Improvement_BonusYieldChange::Construct() {
    /* XP2 assembly
    0x223b920: push   r15
    0x223b922: push   r14
    0x223b924: push   r13
    0x223b926: push   r12
    0x223b928: push   rbx
    0x223b929: mov    rbx,rdi
    0x223b92c: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x223b931: mov    rax,QWORD PTR [rip+0x18d7108]        # 3b12a40 <vtable for GameCore::Definition::Improvement_BonusYieldChange+0xecfd8>
    0x223b938: add    rax,0x10
    0x223b93c: mov    QWORD PTR [rbx],rax
    0x223b93f: lea    r14,[rbx+0x20]
    0x223b943: mov    rdi,r14
    0x223b946: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x223b94b: lea    r15,[rbx+0x28]
    0x223b94f: mov    rdi,r15
    0x223b952: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x223b957: lea    r13,[rbx+0x30]
    0x223b95b: mov    rdi,r13
    0x223b95e: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x223b963: lea    rdi,[rbx+0x40]
    0x223b967: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x223b96c: pop    rbx
    0x223b96d: pop    r12
    0x223b96f: pop    r13
    0x223b971: pop    r14
    0x223b973: pop    r15
    0x223b975: ret
    0x223b976: mov    r12,rax
    0x223b979: mov    rdi,r13
    0x223b97c: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x223b981: jmp    223b986
    0x223b983: mov    r12,rax
    0x223b986: mov    rdi,r15
    0x223b989: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x223b98e: jmp    223b993
    0x223b990: mov    r12,rax
    0x223b993: mov    rdi,r14
    0x223b996: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x223b99b: jmp    223b9a0
    0x223b99d: mov    r12,rax
    0x223b9a0: mov    rdi,rbx
    0x223b9a3: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x223b9a8: mov    rdi,r12
    0x223b9ab: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x223b920);
}

// XP2 pending 0x227d670
// XP2 pending 0x227d6b0
void Improvement_BonusYieldChange::Destruct() {
    /* XP2 assembly
    0x227d670: push   rbx
    0x227d671: mov    rbx,rdi
    0x227d674: mov    rax,QWORD PTR [rip+0x18953c5]        # 3b12a40 <vtable for GameCore::Definition::Improvement_BonusYieldChange+0xecfd8>
    0x227d67b: add    rax,0x10
    0x227d67f: mov    QWORD PTR [rbx],rax
    0x227d682: lea    rdi,[rbx+0x40]
    0x227d686: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227d68b: lea    rdi,[rbx+0x30]
    0x227d68f: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227d694: lea    rdi,[rbx+0x28]
    0x227d698: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227d69d: lea    rdi,[rbx+0x20]
    0x227d6a1: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227d6a6: mov    rdi,rbx
    0x227d6a9: pop    rbx
    0x227d6aa: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227d6b0: push   rbx
    0x227d6b1: mov    rbx,rdi
    0x227d6b4: call   1e153f0 <GameCore::Definition::Improvement_BonusYieldChange::~Improvement_BonusYieldChange()@plt>
    0x227d6b9: mov    rdi,rbx
    0x227d6bc: pop    rbx
    0x227d6bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x227d670);
}

// XP2 pending 0x231ca70
void Improvement_BonusYieldChange::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231ca70: ret
    */
    ::xp2::unimplemented(0x231ca70);
}

} // namespace GameCore::Definition
