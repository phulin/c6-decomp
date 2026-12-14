#include "GameCore/Definition/era.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21e3c50
const char* Era::GetEraType() const {
    return m_EraType.c_str();
}

// Linux XP2 RVA 0x21f7a10
void Era::SetDescription(const char* description) {
    if (description) m_Description = description;
    else m_Description.reset();
}

// Linux XP2 RVA 0x21f7a70
void Era::SetEraCivicBackgroundTexture(const char* eraCivicBackgroundTexture) {
    if (eraCivicBackgroundTexture) m_EraCivicBackgroundTexture = eraCivicBackgroundTexture;
    else m_EraCivicBackgroundTexture.reset();
}

// Linux XP2 RVA 0x21f7ad0
void Era::SetEraTechBackgroundTexture(const char* eraTechBackgroundTexture) {
    if (eraTechBackgroundTexture) m_EraTechBackgroundTexture = eraTechBackgroundTexture;
    else m_EraTechBackgroundTexture.reset();
}

// Linux XP2 RVA 0x21f7b30
void Era::SetEraType(const char* eraType) {
    m_EraType = eraType ? eraType : "";
    m_EraTypeHash = eraType ? c6::initialization::MakeHash(eraType) : 0;
}

// Linux XP2 RVA 0x21f7b70
void Era::SetName(const char* name) {
    m_Name = name ? name : "";
}

// Linux XP2 RVA 0x21f7b90
void Era::SetWarmongerLevelDescription(const char* warmongerLevelDescription) {
    if (warmongerLevelDescription) m_WarmongerLevelDescription = warmongerLevelDescription;
    else m_WarmongerLevelDescription.reset();
}

// XP2 pending 0x22320c0
void Era::Construct() {
    /* XP2 assembly
    0x22320c0: push   rbp
    0x22320c1: push   r15
    0x22320c3: push   r14
    0x22320c5: push   r13
    0x22320c7: push   r12
    0x22320c9: push   rbx
    0x22320ca: push   rax
    0x22320cb: mov    rbx,rdi
    0x22320ce: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x22320d3: mov    rax,QWORD PTR [rip+0x18de57e]        # 3b10658 <vtable for GameCore::Definition::Era+0xeba30>
    0x22320da: add    rax,0x10
    0x22320de: mov    QWORD PTR [rbx],rax
    0x22320e1: lea    rdi,[rbx+0x34]
    0x22320e5: call   1f3cd60 <GameCore::Optional<int>::Optional()@plt>
    0x22320ea: lea    r14,[rbx+0x40]
    0x22320ee: mov    rdi,r14
    0x22320f1: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x22320f6: lea    r15,[rbx+0x48]
    0x22320fa: mov    rdi,r15
    0x22320fd: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2232102: lea    r12,[rbx+0x50]
    0x2232106: mov    rdi,r12
    0x2232109: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x223210e: lea    rbp,[rbx+0x60]
    0x2232112: mov    rdi,rbp
    0x2232115: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x223211a: lea    r13,[rbx+0x70]
    0x223211e: mov    rdi,r13
    0x2232121: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2232126: mov    rdi,rbx
    0x2232129: sub    rdi,0xffffffffffffff80
    0x223212d: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2232132: lea    rdi,[rbx+0x90]
    0x2232139: call   1f68fe0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::BonusMinorStartingUnit>::DefinitionReferenceCollection()@plt>
    0x223213e: lea    rdi,[rbx+0xa8]
    0x2232145: call   1ea1550 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civic>::DefinitionReferenceCollection()@plt>
    0x223214a: lea    rdi,[rbx+0xc0]
    0x2232151: call   1e65030 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::MajorStartingUnit>::DefinitionReferenceCollection()@plt>
    0x2232156: lea    rdi,[rbx+0xd8]
    0x223215d: call   1f3dfd0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingBuilding>::DefinitionReferenceCollection()@plt>
    0x2232162: lea    rdi,[rbx+0xf0]
    0x2232169: call   1f45e80 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingBoostedCivic>::DefinitionReferenceCollection()@plt>
    0x223216e: lea    rdi,[rbx+0x108]
    0x2232175: call   1dff0d0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingCivic>::DefinitionReferenceCollection()@plt>
    0x223217a: lea    rdi,[rbx+0x120]
    0x2232181: call   1ec8ea0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartEra>::DefinitionReferenceCollection()@plt>
    0x2232186: lea    rdi,[rbx+0x138]
    0x223218d: call   1f12270 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingGovernment>::DefinitionReferenceCollection()@plt>
    0x2232192: lea    rdi,[rbx+0x150]
    0x2232199: call   1ebc380 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingBoostedTechnology>::DefinitionReferenceCollection()@plt>
    0x223219e: add    rbx,0x168
    0x22321a5: mov    rdi,rbx
    0x22321a8: add    rsp,0x8
    0x22321ac: pop    rbx
    0x22321ad: pop    r12
    0x22321af: pop    r13
    0x22321b1: pop    r14
    0x22321b3: pop    r15
    0x22321b5: pop    rbp
    0x22321b6: jmp    1e467e0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Technology>::DefinitionReferenceCollection()@plt>
    0x22321bb: mov    QWORD PTR [rsp],rax
    0x22321bf: mov    rdi,r13
    0x22321c2: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22321c7: jmp    22321cd
    0x22321c9: mov    QWORD PTR [rsp],rax
    0x22321cd: mov    rdi,rbp
    0x22321d0: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22321d5: jmp    22321db
    0x22321d7: mov    QWORD PTR [rsp],rax
    0x22321db: mov    rdi,r12
    0x22321de: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22321e3: jmp    22321e9
    0x22321e5: mov    QWORD PTR [rsp],rax
    0x22321e9: mov    rdi,r15
    0x22321ec: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22321f1: jmp    22321f7
    0x22321f3: mov    QWORD PTR [rsp],rax
    0x22321f7: mov    rdi,r14
    0x22321fa: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22321ff: mov    rdi,rbx
    0x2232202: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2232207: mov    rdi,QWORD PTR [rsp]
    0x223220b: call   1f76d40 <_Unwind_Resume@plt>
    0x2232210: mov    QWORD PTR [rsp],rax
    0x2232214: jmp    22321ff
    */
    ::xp2::unimplemented(0x22320c0);
}

// XP2 pending 0x227b7f0
// XP2 pending 0x227b8c0
void Era::Destruct() {
    /* XP2 assembly
    0x227b7f0: push   rbx
    0x227b7f1: mov    rbx,rdi
    0x227b7f4: mov    rax,QWORD PTR [rip+0x1894e5d]        # 3b10658 <vtable for GameCore::Definition::Era+0xeba30>
    0x227b7fb: add    rax,0x10
    0x227b7ff: mov    QWORD PTR [rbx],rax
    0x227b802: lea    rdi,[rbx+0x168]
    0x227b809: call   1f6cab0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Technology>::~DefinitionReferenceCollection()@plt>
    0x227b80e: lea    rdi,[rbx+0x150]
    0x227b815: call   1f27350 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingBoostedTechnology>::~DefinitionReferenceCollection()@plt>
    0x227b81a: lea    rdi,[rbx+0x138]
    0x227b821: call   1faf8f0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingGovernment>::~DefinitionReferenceCollection()@plt>
    0x227b826: lea    rdi,[rbx+0x120]
    0x227b82d: call   1e1b940 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartEra>::~DefinitionReferenceCollection()@plt>
    0x227b832: lea    rdi,[rbx+0x108]
    0x227b839: call   1f92f00 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingCivic>::~DefinitionReferenceCollection()@plt>
    0x227b83e: lea    rdi,[rbx+0xf0]
    0x227b845: call   1e788a0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingBoostedCivic>::~DefinitionReferenceCollection()@plt>
    0x227b84a: lea    rdi,[rbx+0xd8]
    0x227b851: call   1eb9380 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingBuilding>::~DefinitionReferenceCollection()@plt>
    0x227b856: lea    rdi,[rbx+0xc0]
    0x227b85d: call   1f2e5d0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::MajorStartingUnit>::~DefinitionReferenceCollection()@plt>
    0x227b862: lea    rdi,[rbx+0xa8]
    0x227b869: call   1f7d3f0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civic>::~DefinitionReferenceCollection()@plt>
    0x227b86e: lea    rdi,[rbx+0x90]
    0x227b875: call   1e7e760 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::BonusMinorStartingUnit>::~DefinitionReferenceCollection()@plt>
    0x227b87a: mov    rdi,rbx
    0x227b87d: sub    rdi,0xffffffffffffff80
    0x227b881: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227b886: lea    rdi,[rbx+0x70]
    0x227b88a: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227b88f: lea    rdi,[rbx+0x60]
    0x227b893: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227b898: lea    rdi,[rbx+0x50]
    0x227b89c: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227b8a1: lea    rdi,[rbx+0x48]
    0x227b8a5: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227b8aa: lea    rdi,[rbx+0x40]
    0x227b8ae: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227b8b3: mov    rdi,rbx
    0x227b8b6: pop    rbx
    0x227b8b7: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227b8c0: push   rbx
    0x227b8c1: mov    rbx,rdi
    0x227b8c4: call   1f588d0 <GameCore::Definition::Era::~Era()@plt>
    0x227b8c9: mov    rdi,rbx
    0x227b8cc: pop    rbx
    0x227b8cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x227b7f0);
}

// XP2 pending 0x231bda0
void Era::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231bda0: push   r14
    0x231bda2: push   rbx
    0x231bda3: push   rax
    0x231bda4: mov    r14,rsi
    0x231bda7: mov    rbx,rdi
    0x231bdaa: call   1f0a1c0 <GameCore::Definition::Era::GetTypeName() const@plt>
    0x231bdaf: mov    rdi,rbx
    0x231bdb2: mov    rsi,r14
    0x231bdb5: mov    rdx,rax
    0x231bdb8: add    rsp,0x8
    0x231bdbc: pop    rbx
    0x231bdbd: pop    r14
    0x231bdbf: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    ::xp2::unimplemented(0x231bda0);
}

// Linux XP2 RVA 0x2bf1ea0
const char* Era::GetWarmongerLevelDescription() const {
    return m_WarmongerLevelDescription ? m_WarmongerLevelDescription->c_str() : nullptr;
}

} // namespace GameCore::Definition
