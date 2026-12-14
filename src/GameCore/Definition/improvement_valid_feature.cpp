#include "GameCore/Definition/improvement_valid_feature.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x22008d0
void Improvement_ValidFeature::SetFeatureType(const char* featureType) {
    m_FeatureType = featureType ? featureType : "";
}

// Linux XP2 RVA 0x22008f0
void Improvement_ValidFeature::SetImprovementType(const char* improvementType) {
    m_ImprovementType = improvementType ? improvementType : "";
}

// Linux XP2 RVA 0x2200910
void Improvement_ValidFeature::SetPrereqCivic(const char* prereqCivic) {
    if (prereqCivic) m_PrereqCivic = prereqCivic;
    else m_PrereqCivic.reset();
}

// Linux XP2 RVA 0x2200970
void Improvement_ValidFeature::SetPrereqTech(const char* prereqTech) {
    if (prereqTech) m_PrereqTech = prereqTech;
    else m_PrereqTech.reset();
}

// XP2 pending 0x223cae0
void Improvement_ValidFeature::Construct() {
    /* XP2 assembly
    0x223cae0: push   r15
    0x223cae2: push   r14
    0x223cae4: push   r13
    0x223cae6: push   r12
    0x223cae8: push   rbx
    0x223cae9: mov    rbx,rdi
    0x223caec: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x223caf1: mov    rax,QWORD PTR [rip+0x18dc560]        # 3b19058 <vtable for GameCore::Definition::Improvement_ValidFeature+0xf3430>
    0x223caf8: add    rax,0x10
    0x223cafc: mov    QWORD PTR [rbx],rax
    0x223caff: lea    r14,[rbx+0x18]
    0x223cb03: mov    rdi,r14
    0x223cb06: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x223cb0b: lea    r15,[rbx+0x20]
    0x223cb0f: mov    rdi,r15
    0x223cb12: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x223cb17: lea    r13,[rbx+0x28]
    0x223cb1b: mov    rdi,r13
    0x223cb1e: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x223cb23: lea    rdi,[rbx+0x38]
    0x223cb27: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x223cb2c: pop    rbx
    0x223cb2d: pop    r12
    0x223cb2f: pop    r13
    0x223cb31: pop    r14
    0x223cb33: pop    r15
    0x223cb35: ret
    0x223cb36: mov    r12,rax
    0x223cb39: mov    rdi,r13
    0x223cb3c: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x223cb41: jmp    223cb46
    0x223cb43: mov    r12,rax
    0x223cb46: mov    rdi,r15
    0x223cb49: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x223cb4e: jmp    223cb53
    0x223cb50: mov    r12,rax
    0x223cb53: mov    rdi,r14
    0x223cb56: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x223cb5b: jmp    223cb60
    0x223cb5d: mov    r12,rax
    0x223cb60: mov    rdi,rbx
    0x223cb63: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x223cb68: mov    rdi,r12
    0x223cb6b: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x223cae0);
}

// XP2 pending 0x227d8c0
// XP2 pending 0x227d900
void Improvement_ValidFeature::Destruct() {
    /* XP2 assembly
    0x227d8c0: push   rbx
    0x227d8c1: mov    rbx,rdi
    0x227d8c4: mov    rax,QWORD PTR [rip+0x189b78d]        # 3b19058 <vtable for GameCore::Definition::Improvement_ValidFeature+0xf3430>
    0x227d8cb: add    rax,0x10
    0x227d8cf: mov    QWORD PTR [rbx],rax
    0x227d8d2: lea    rdi,[rbx+0x38]
    0x227d8d6: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227d8db: lea    rdi,[rbx+0x28]
    0x227d8df: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227d8e4: lea    rdi,[rbx+0x20]
    0x227d8e8: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227d8ed: lea    rdi,[rbx+0x18]
    0x227d8f1: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227d8f6: mov    rdi,rbx
    0x227d8f9: pop    rbx
    0x227d8fa: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227d900: push   rbx
    0x227d901: mov    rbx,rdi
    0x227d904: call   1e916a0 <GameCore::Definition::Improvement_ValidFeature::~Improvement_ValidFeature()@plt>
    0x227d909: mov    rdi,rbx
    0x227d90c: pop    rbx
    0x227d90d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x227d8c0);
}

// XP2 pending 0x231cb60
void Improvement_ValidFeature::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231cb60: ret
    */
    ::xp2::unimplemented(0x231cb60);
}

} // namespace GameCore::Definition
