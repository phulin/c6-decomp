#include "GameCore/Definition/improvement.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21ff060
void Improvement::SetDescription(const char* description) {
    if (description) m_Description = description;
    else m_Description.reset();
}

// Linux XP2 RVA 0x21ff0d0
void Improvement::SetDomain(const char* domain) {
    m_Domain = domain ? domain : "";
    m_DomainHash = domain ? c6::initialization::MakeHash(domain) : 0;
}

// Linux XP2 RVA 0x21ff110
void Improvement::SetIcon(const char* icon) {
    m_Icon = icon ? icon : "";
}

// Linux XP2 RVA 0x21ff130
void Improvement::SetImprovementOnRemove(const char* improvementOnRemove) {
    if (improvementOnRemove) m_ImprovementOnRemove = improvementOnRemove;
    else m_ImprovementOnRemove.reset();
    m_ImprovementOnRemoveHash = improvementOnRemove ? c6::initialization::MakeHash(improvementOnRemove) : 0;
}

// Linux XP2 RVA 0x21ff1b0
void Improvement::SetImprovementType(const char* improvementType) {
    m_ImprovementType = improvementType ? improvementType : "";
    m_ImprovementTypeHash = improvementType ? c6::initialization::MakeHash(improvementType) : 0;
}

// Linux XP2 RVA 0x21ff1f0
void Improvement::SetName(const char* name) {
    m_Name = name ? name : "";
}

// Linux XP2 RVA 0x21ff210
void Improvement::SetPlunderType(const char* plunderType) {
    m_PlunderType = plunderType ? plunderType : "";
    m_PlunderTypeHash = plunderType ? c6::initialization::MakeHash(plunderType) : 0;
}

// Linux XP2 RVA 0x21ff250
void Improvement::SetPrereqCivic(const char* prereqCivic) {
    if (prereqCivic) m_PrereqCivic = prereqCivic;
    else m_PrereqCivic.reset();
}

// Linux XP2 RVA 0x21ff2c0
void Improvement::SetPrereqTech(const char* prereqTech) {
    if (prereqTech) m_PrereqTech = prereqTech;
    else m_PrereqTech.reset();
}

// Linux XP2 RVA 0x21ff330
void Improvement::SetTraitType(const char* traitType) {
    if (traitType) m_TraitType = traitType;
    else m_TraitType.reset();
}

// Linux XP2 RVA 0x21ff3a0
void Improvement::SetYieldFromAppeal(const char* yieldFromAppeal) {
    if (yieldFromAppeal) m_YieldFromAppeal = yieldFromAppeal;
    else m_YieldFromAppeal.reset();
    m_YieldFromAppealHash = yieldFromAppeal ? c6::initialization::MakeHash(yieldFromAppeal) : 0;
}

// XP2 pending 0x223a0a0
void Improvement::Construct() {
    /* XP2 assembly
    0x223a0a0: push   rbp
    0x223a0a1: push   r15
    0x223a0a3: push   r14
    0x223a0a5: push   r13
    0x223a0a7: push   r12
    0x223a0a9: push   rbx
    0x223a0aa: sub    rsp,0x38
    0x223a0ae: mov    rbx,rdi
    0x223a0b1: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x223a0b6: mov    rax,QWORD PTR [rip+0x18cc2db]        # 3b06398 <vtable for GameCore::Definition::Improvement+0xe09b0>
    0x223a0bd: add    rax,0x10
    0x223a0c1: mov    QWORD PTR [rbx],rax
    0x223a0c4: lea    rdi,[rbx+0x64]
    0x223a0c8: call   1f3cd60 <GameCore::Optional<int>::Optional()@plt>
    0x223a0cd: lea    rdi,[rbx+0x6c]
    0x223a0d1: call   1f3cd60 <GameCore::Optional<int>::Optional()@plt>
    0x223a0d6: lea    rdi,[rbx+0x74]
    0x223a0da: call   1f3cd60 <GameCore::Optional<int>::Optional()@plt>
    0x223a0df: mov    rbp,rbx
    0x223a0e2: sub    rbp,0xffffffffffffff80
    0x223a0e6: mov    rdi,rbp
    0x223a0e9: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x223a0ee: mov    QWORD PTR [rsp+0x30],rbp
    0x223a0f3: lea    r15,[rbx+0x88]
    0x223a0fa: mov    rdi,r15
    0x223a0fd: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x223a102: lea    r14,[rbx+0x90]
    0x223a109: mov    rdi,r14
    0x223a10c: mov    QWORD PTR [rsp+0x28],r15
    0x223a111: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x223a116: lea    r12,[rbx+0x98]
    0x223a11d: mov    rdi,r12
    0x223a120: mov    QWORD PTR [rsp+0x20],r14
    0x223a125: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x223a12a: lea    rbp,[rbx+0xa0]
    0x223a131: mov    rdi,rbp
    0x223a134: mov    QWORD PTR [rsp+0x18],r12
    0x223a139: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x223a13e: mov    QWORD PTR [rsp+0x10],rbp
    0x223a143: lea    rbp,[rbx+0xa8]
    0x223a14a: mov    rdi,rbp
    0x223a14d: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x223a152: mov    QWORD PTR [rsp+0x8],rbp
    0x223a157: lea    r12,[rbx+0xb8]
    0x223a15e: mov    rdi,r12
    0x223a161: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x223a166: lea    r13,[rbx+0xc8]
    0x223a16d: mov    rdi,r13
    0x223a170: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x223a175: lea    rbp,[rbx+0xd8]
    0x223a17c: mov    rdi,rbp
    0x223a17f: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x223a184: lea    r15,[rbx+0xe8]
    0x223a18b: mov    rdi,r15
    0x223a18e: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x223a193: lea    rdi,[rbx+0xf8]
    0x223a19a: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x223a19f: lea    rdi,[rbx+0x110]
    0x223a1a6: call   1f8e7a0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_Adjacency>::DefinitionReferenceCollection()@plt>
    0x223a1ab: lea    rdi,[rbx+0x128]
    0x223a1b2: call   1f89f40 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_BonusYieldChange>::DefinitionReferenceCollection()@plt>
    0x223a1b7: lea    rdi,[rbx+0x140]
    0x223a1be: call   1e05270 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_InvalidAdjacentFeature>::DefinitionReferenceCollection()@plt>
    0x223a1c3: lea    rdi,[rbx+0x168]
    0x223a1ca: call   1ea21f0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_Tourism>::DefinitionReferenceCollection()@plt>
    0x223a1cf: lea    rdi,[rbx+0x188]
    0x223a1d6: call   1f35970 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidAdjacentResource>::DefinitionReferenceCollection()@plt>
    0x223a1db: lea    rdi,[rbx+0x1a0]
    0x223a1e2: call   1e7eb80 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidAdjacentTerrain>::DefinitionReferenceCollection()@plt>
    0x223a1e7: lea    rdi,[rbx+0x1b8]
    0x223a1ee: call   1e3a580 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidBuildUnit>::DefinitionReferenceCollection()@plt>
    0x223a1f3: lea    rdi,[rbx+0x1d0]
    0x223a1fa: call   1ee2050 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature>::DefinitionReferenceCollection()@plt>
    0x223a1ff: lea    rdi,[rbx+0x1e8]
    0x223a206: call   1f3e900 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidResource>::DefinitionReferenceCollection()@plt>
    0x223a20b: lea    rdi,[rbx+0x200]
    0x223a212: call   1fa5ce0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain>::DefinitionReferenceCollection()@plt>
    0x223a217: add    rbx,0x218
    0x223a21e: mov    rdi,rbx
    0x223a221: add    rsp,0x38
    0x223a225: pop    rbx
    0x223a226: pop    r12
    0x223a228: pop    r13
    0x223a22a: pop    r14
    0x223a22c: pop    r15
    0x223a22e: pop    rbp
    0x223a22f: jmp    1f15960 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_YieldChange>::DefinitionReferenceCollection()@plt>
    0x223a234: mov    r14,rax
    0x223a237: mov    rdi,r15
    0x223a23a: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x223a23f: jmp    223a244
    0x223a241: mov    r14,rax
    0x223a244: mov    rdi,rbp
    0x223a247: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x223a24c: jmp    223a251
    0x223a24e: mov    r14,rax
    0x223a251: mov    rdi,r13
    0x223a254: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x223a259: jmp    223a25e
    0x223a25b: mov    r14,rax
    0x223a25e: mov    rdi,r12
    0x223a261: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x223a266: jmp    223a26b
    0x223a268: mov    r14,rax
    0x223a26b: mov    rdi,QWORD PTR [rsp+0x8]
    0x223a270: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x223a275: mov    rdi,QWORD PTR [rsp+0x10]
    0x223a27a: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x223a27f: mov    rdi,QWORD PTR [rsp+0x18]
    0x223a284: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x223a289: mov    rdi,QWORD PTR [rsp+0x20]
    0x223a28e: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x223a293: mov    rdi,QWORD PTR [rsp+0x28]
    0x223a298: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x223a29d: mov    rdi,QWORD PTR [rsp+0x30]
    0x223a2a2: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x223a2a7: mov    rdi,rbx
    0x223a2aa: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x223a2af: mov    rdi,r14
    0x223a2b2: call   1f76d40 <_Unwind_Resume@plt>
    0x223a2b7: mov    r14,rax
    0x223a2ba: jmp    223a275
    0x223a2bc: mov    r14,rax
    0x223a2bf: jmp    223a27f
    0x223a2c1: mov    r14,rax
    0x223a2c4: jmp    223a289
    0x223a2c6: mov    r14,rax
    0x223a2c9: jmp    223a293
    0x223a2cb: mov    r14,rax
    0x223a2ce: jmp    223a29d
    0x223a2d0: mov    r14,rax
    0x223a2d3: jmp    223a2a7
    */
    ::xp2::unimplemented(0x223a0a0);
}

// XP2 pending 0x227d350
// XP2 pending 0x227d480
void Improvement::Destruct() {
    /* XP2 assembly
    0x227d350: push   rbx
    0x227d351: mov    rbx,rdi
    0x227d354: mov    rax,QWORD PTR [rip+0x188903d]        # 3b06398 <vtable for GameCore::Definition::Improvement+0xe09b0>
    0x227d35b: add    rax,0x10
    0x227d35f: mov    QWORD PTR [rbx],rax
    0x227d362: lea    rdi,[rbx+0x218]
    0x227d369: call   1f334c0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_YieldChange>::~DefinitionReferenceCollection()@plt>
    0x227d36e: lea    rdi,[rbx+0x200]
    0x227d375: call   1e5b120 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain>::~DefinitionReferenceCollection()@plt>
    0x227d37a: lea    rdi,[rbx+0x1e8]
    0x227d381: call   1e18170 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidResource>::~DefinitionReferenceCollection()@plt>
    0x227d386: lea    rdi,[rbx+0x1d0]
    0x227d38d: call   1eaf8d0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature>::~DefinitionReferenceCollection()@plt>
    0x227d392: lea    rdi,[rbx+0x1b8]
    0x227d399: call   1ee7f50 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidBuildUnit>::~DefinitionReferenceCollection()@plt>
    0x227d39e: lea    rdi,[rbx+0x1a0]
    0x227d3a5: call   1e4ef10 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidAdjacentTerrain>::~DefinitionReferenceCollection()@plt>
    0x227d3aa: lea    rdi,[rbx+0x188]
    0x227d3b1: call   1e3a320 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidAdjacentResource>::~DefinitionReferenceCollection()@plt>
    0x227d3b6: lea    rdi,[rbx+0x168]
    0x227d3bd: call   1e83130 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_Tourism>::~DefinitionReferenceCollection()@plt>
    0x227d3c2: lea    rdi,[rbx+0x140]
    0x227d3c9: call   1fb0500 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_InvalidAdjacentFeature>::~DefinitionReferenceCollection()@plt>
    0x227d3ce: lea    rdi,[rbx+0x128]
    0x227d3d5: call   1e0ead0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_BonusYieldChange>::~DefinitionReferenceCollection()@plt>
    0x227d3da: lea    rdi,[rbx+0x110]
    0x227d3e1: call   1e465f0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_Adjacency>::~DefinitionReferenceCollection()@plt>
    0x227d3e6: lea    rdi,[rbx+0xf8]
    0x227d3ed: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227d3f2: lea    rdi,[rbx+0xe8]
    0x227d3f9: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227d3fe: lea    rdi,[rbx+0xd8]
    0x227d405: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227d40a: lea    rdi,[rbx+0xc8]
    0x227d411: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227d416: lea    rdi,[rbx+0xb8]
    0x227d41d: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227d422: lea    rdi,[rbx+0xa8]
    0x227d429: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227d42e: lea    rdi,[rbx+0xa0]
    0x227d435: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227d43a: lea    rdi,[rbx+0x98]
    0x227d441: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227d446: lea    rdi,[rbx+0x90]
    0x227d44d: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227d452: lea    rdi,[rbx+0x88]
    0x227d459: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227d45e: mov    rdi,rbx
    0x227d461: sub    rdi,0xffffffffffffff80
    0x227d465: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227d46a: mov    rdi,rbx
    0x227d46d: pop    rbx
    0x227d46e: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227d480: push   rbx
    0x227d481: mov    rbx,rdi
    0x227d484: call   1e6d770 <GameCore::Definition::Improvement::~Improvement()@plt>
    0x227d489: mov    rdi,rbx
    0x227d48c: pop    rbx
    0x227d48d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x227d350);
}

// XP2 pending 0x231ca30
void Improvement::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231ca30: push   r14
    0x231ca32: push   rbx
    0x231ca33: push   rax
    0x231ca34: mov    r14,rsi
    0x231ca37: mov    rbx,rdi
    0x231ca3a: call   1f95a00 <GameCore::Definition::Improvement::GetTypeName() const@plt>
    0x231ca3f: mov    rdi,rbx
    0x231ca42: mov    rsi,r14
    0x231ca45: mov    rdx,rax
    0x231ca48: add    rsp,0x8
    0x231ca4c: pop    rbx
    0x231ca4d: pop    r14
    0x231ca4f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    ::xp2::unimplemented(0x231ca30);
}

} // namespace GameCore::Definition
