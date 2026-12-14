#include "GameCore/Definition/improvement_tourism.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2200270
void Improvement_Tourism::SetImprovementType(const char* improvementType) {
    m_ImprovementType = improvementType ? improvementType : "";
    m_ImprovementTypeHash = improvementType ? c6::initialization::MakeHash(improvementType) : 0;
}

// Linux XP2 RVA 0x22002b0
void Improvement_Tourism::SetPrereqCivic(const char* prereqCivic) {
    if (prereqCivic) m_PrereqCivic = prereqCivic;
    else m_PrereqCivic.reset();
}

// Linux XP2 RVA 0x2200310
void Improvement_Tourism::SetPrereqTech(const char* prereqTech) {
    if (prereqTech) m_PrereqTech = prereqTech;
    else m_PrereqTech.reset();
}

// Linux XP2 RVA 0x2200370
void Improvement_Tourism::SetTourismSource(const char* tourismSource) {
    m_TourismSource = tourismSource ? tourismSource : "";
    m_TourismSourceHash = tourismSource ? c6::initialization::MakeHash(tourismSource) : 0;
}

// XP2 pending 0x223c0c0
void Improvement_Tourism::Construct() {
    /* XP2 assembly
    0x223c0c0: push   r15
    0x223c0c2: push   r14
    0x223c0c4: push   r13
    0x223c0c6: push   r12
    0x223c0c8: push   rbx
    0x223c0c9: mov    rbx,rdi
    0x223c0cc: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x223c0d1: mov    rax,QWORD PTR [rip+0x18d4818]        # 3b108f0 <vtable for GameCore::Definition::Improvement_Tourism+0xeadc8>
    0x223c0d8: add    rax,0x10
    0x223c0dc: mov    QWORD PTR [rbx],rax
    0x223c0df: lea    r14,[rbx+0x28]
    0x223c0e3: mov    rdi,r14
    0x223c0e6: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x223c0eb: lea    r15,[rbx+0x30]
    0x223c0ef: mov    rdi,r15
    0x223c0f2: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x223c0f7: lea    r13,[rbx+0x38]
    0x223c0fb: mov    rdi,r13
    0x223c0fe: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x223c103: lea    rdi,[rbx+0x48]
    0x223c107: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x223c10c: pop    rbx
    0x223c10d: pop    r12
    0x223c10f: pop    r13
    0x223c111: pop    r14
    0x223c113: pop    r15
    0x223c115: ret
    0x223c116: mov    r12,rax
    0x223c119: mov    rdi,r13
    0x223c11c: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x223c121: jmp    223c126
    0x223c123: mov    r12,rax
    0x223c126: mov    rdi,r15
    0x223c129: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x223c12e: jmp    223c133
    0x223c130: mov    r12,rax
    0x223c133: mov    rdi,r14
    0x223c136: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x223c13b: jmp    223c140
    0x223c13d: mov    r12,rax
    0x223c140: mov    rdi,rbx
    0x223c143: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x223c148: mov    rdi,r12
    0x223c14b: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x223c0c0);
}

// XP2 pending 0x227d770
// XP2 pending 0x227d7b0
void Improvement_Tourism::Destruct() {
    /* XP2 assembly
    0x227d770: push   rbx
    0x227d771: mov    rbx,rdi
    0x227d774: mov    rax,QWORD PTR [rip+0x1893175]        # 3b108f0 <vtable for GameCore::Definition::Improvement_Tourism+0xeadc8>
    0x227d77b: add    rax,0x10
    0x227d77f: mov    QWORD PTR [rbx],rax
    0x227d782: lea    rdi,[rbx+0x48]
    0x227d786: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227d78b: lea    rdi,[rbx+0x38]
    0x227d78f: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227d794: lea    rdi,[rbx+0x30]
    0x227d798: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227d79d: lea    rdi,[rbx+0x28]
    0x227d7a1: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227d7a6: mov    rdi,rbx
    0x227d7a9: pop    rbx
    0x227d7aa: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227d7b0: push   rbx
    0x227d7b1: mov    rbx,rdi
    0x227d7b4: call   1eacb10 <GameCore::Definition::Improvement_Tourism::~Improvement_Tourism()@plt>
    0x227d7b9: mov    rdi,rbx
    0x227d7bc: pop    rbx
    0x227d7bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x227d770);
}

// XP2 pending 0x231caf0
void Improvement_Tourism::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231caf0: push   r14
    0x231caf2: push   rbx
    0x231caf3: push   rax
    0x231caf4: mov    r14,rsi
    0x231caf7: mov    rbx,rdi
    0x231cafa: call   1e03d30 <GameCore::Definition::Improvement_Tourism::GetTypeName() const@plt>
    0x231caff: mov    rdi,rbx
    0x231cb02: mov    rsi,r14
    0x231cb05: mov    rdx,rax
    0x231cb08: add    rsp,0x8
    0x231cb0c: pop    rbx
    0x231cb0d: pop    r14
    0x231cb0f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    ::xp2::unimplemented(0x231caf0);
}

// Linux XP2 RVA 0x231cb20
const char* Improvement_Tourism::GetTypeName() const {
    return m_ImprovementType.c_str();
}

} // namespace GameCore::Definition
