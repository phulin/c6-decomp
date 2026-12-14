#include "GameCore/Definition/great_work.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21fd440
void GreatWork::SetAudio(const char* audio) {
    if (audio) m_Audio = audio;
    else m_Audio.reset();
}

// Linux XP2 RVA 0x21fd4a0
void GreatWork::SetEraType(const char* eraType) {
    if (eraType) m_EraType = eraType;
    else m_EraType.reset();
}

// Linux XP2 RVA 0x21fd500
void GreatWork::SetGreatPersonIndividualType(const char* greatPersonIndividualType) {
    if (greatPersonIndividualType) m_GreatPersonIndividualType = greatPersonIndividualType;
    else m_GreatPersonIndividualType.reset();
}

// Linux XP2 RVA 0x21fd560
void GreatWork::SetGreatWorkObjectType(const char* greatWorkObjectType) {
    m_GreatWorkObjectType = greatWorkObjectType ? greatWorkObjectType : "";
    m_GreatWorkObjectTypeHash = greatWorkObjectType ? c6::initialization::MakeHash(greatWorkObjectType) : 0;
}

// Linux XP2 RVA 0x21fd5a0
void GreatWork::SetGreatWorkType(const char* greatWorkType) {
    m_GreatWorkType = greatWorkType ? greatWorkType : "";
    m_GreatWorkTypeHash = greatWorkType ? c6::initialization::MakeHash(greatWorkType) : 0;
}

// Linux XP2 RVA 0x21fd5e0
void GreatWork::SetImage(const char* image) {
    if (image) m_Image = image;
    else m_Image.reset();
}

// Linux XP2 RVA 0x21fd640
void GreatWork::SetName(const char* name) {
    m_Name = name ? name : "";
}

// Linux XP2 RVA 0x21fd660
void GreatWork::SetQuote(const char* quote) {
    if (quote) m_Quote = quote;
    else m_Quote.reset();
}

// XP2 pending 0x2238860
void GreatWork::Construct() {
    /* XP2 assembly
    0x2238860: push   rbp
    0x2238861: push   r15
    0x2238863: push   r14
    0x2238865: push   r13
    0x2238867: push   r12
    0x2238869: push   rbx
    0x223886a: sub    rsp,0x18
    0x223886e: mov    rbx,rdi
    0x2238871: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2238876: mov    rax,QWORD PTR [rip+0x18ddc5b]        # 3b164d8 <vtable for GameCore::Definition::GreatWork+0xf0e30>
    0x223887d: add    rax,0x10
    0x2238881: mov    QWORD PTR [rbx],rax
    0x2238884: lea    r14,[rbx+0x28]
    0x2238888: mov    rdi,r14
    0x223888b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2238890: lea    rbp,[rbx+0x30]
    0x2238894: mov    rdi,rbp
    0x2238897: mov    QWORD PTR [rsp+0x10],r14
    0x223889c: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x22388a1: lea    r12,[rbx+0x38]
    0x22388a5: mov    rdi,r12
    0x22388a8: mov    QWORD PTR [rsp+0x8],rbp
    0x22388ad: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x22388b2: lea    r13,[rbx+0x40]
    0x22388b6: mov    rdi,r13
    0x22388b9: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x22388be: lea    rbp,[rbx+0x50]
    0x22388c2: mov    rdi,rbp
    0x22388c5: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x22388ca: lea    r14,[rbx+0x60]
    0x22388ce: mov    rdi,r14
    0x22388d1: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x22388d6: lea    r15,[rbx+0x70]
    0x22388da: mov    rdi,r15
    0x22388dd: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x22388e2: mov    rdi,rbx
    0x22388e5: sub    rdi,0xffffffffffffff80
    0x22388e9: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x22388ee: lea    rdi,[rbx+0x90]
    0x22388f5: call   1ea83e0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building>::DefinitionReferenceCollection()@plt>
    0x22388fa: add    rbx,0xc0
    0x2238901: mov    rdi,rbx
    0x2238904: add    rsp,0x18
    0x2238908: pop    rbx
    0x2238909: pop    r12
    0x223890b: pop    r13
    0x223890d: pop    r14
    0x223890f: pop    r15
    0x2238911: pop    rbp
    0x2238912: jmp    1f0da50 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GreatWork_YieldChange>::DefinitionReferenceCollection()@plt>
    0x2238917: mov    QWORD PTR [rsp],rax
    0x223891b: mov    rdi,r15
    0x223891e: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2238923: jmp    2238929
    0x2238925: mov    QWORD PTR [rsp],rax
    0x2238929: mov    rdi,r14
    0x223892c: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2238931: jmp    2238937
    0x2238933: mov    QWORD PTR [rsp],rax
    0x2238937: mov    rdi,rbp
    0x223893a: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x223893f: jmp    2238945
    0x2238941: mov    QWORD PTR [rsp],rax
    0x2238945: mov    rdi,r13
    0x2238948: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x223894d: jmp    2238953
    0x223894f: mov    QWORD PTR [rsp],rax
    0x2238953: mov    rdi,r12
    0x2238956: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x223895b: mov    rdi,QWORD PTR [rsp+0x8]
    0x2238960: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2238965: mov    rdi,QWORD PTR [rsp+0x10]
    0x223896a: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x223896f: mov    rdi,rbx
    0x2238972: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2238977: mov    rdi,QWORD PTR [rsp]
    0x223897b: call   1f76d40 <_Unwind_Resume@plt>
    0x2238980: mov    QWORD PTR [rsp],rax
    0x2238984: jmp    223895b
    0x2238986: mov    QWORD PTR [rsp],rax
    0x223898a: jmp    2238965
    0x223898c: mov    QWORD PTR [rsp],rax
    0x2238990: jmp    223896f
    */
    ::xp2::unimplemented(0x2238860);
}

// XP2 pending 0x227cdb0
// XP2 pending 0x227ce30
void GreatWork::Destruct() {
    /* XP2 assembly
    0x227cdb0: push   rbx
    0x227cdb1: mov    rbx,rdi
    0x227cdb4: mov    rax,QWORD PTR [rip+0x189971d]        # 3b164d8 <vtable for GameCore::Definition::GreatWork+0xf0e30>
    0x227cdbb: add    rax,0x10
    0x227cdbf: mov    QWORD PTR [rbx],rax
    0x227cdc2: lea    rdi,[rbx+0xc0]
    0x227cdc9: call   1e7d140 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GreatWork_YieldChange>::~DefinitionReferenceCollection()@plt>
    0x227cdce: lea    rdi,[rbx+0x90]
    0x227cdd5: call   1e0d0b0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building>::~DefinitionReferenceCollection()@plt>
    0x227cdda: mov    rdi,rbx
    0x227cddd: sub    rdi,0xffffffffffffff80
    0x227cde1: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227cde6: lea    rdi,[rbx+0x70]
    0x227cdea: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227cdef: lea    rdi,[rbx+0x60]
    0x227cdf3: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227cdf8: lea    rdi,[rbx+0x50]
    0x227cdfc: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227ce01: lea    rdi,[rbx+0x40]
    0x227ce05: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227ce0a: lea    rdi,[rbx+0x38]
    0x227ce0e: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227ce13: lea    rdi,[rbx+0x30]
    0x227ce17: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227ce1c: lea    rdi,[rbx+0x28]
    0x227ce20: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227ce25: mov    rdi,rbx
    0x227ce28: pop    rbx
    0x227ce29: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227ce30: push   rbx
    0x227ce31: mov    rbx,rdi
    0x227ce34: call   1e1b9d0 <GameCore::Definition::GreatWork::~GreatWork()@plt>
    0x227ce39: mov    rdi,rbx
    0x227ce3c: pop    rbx
    0x227ce3d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x227cdb0);
}

// XP2 pending 0x231c740
void GreatWork::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231c740: push   r14
    0x231c742: push   rbx
    0x231c743: push   rax
    0x231c744: mov    r14,rsi
    0x231c747: mov    rbx,rdi
    0x231c74a: call   1e4ce40 <GameCore::Definition::GreatWork::GetTypeName() const@plt>
    0x231c74f: mov    rdi,rbx
    0x231c752: mov    rsi,r14
    0x231c755: mov    rdx,rax
    0x231c758: add    rsp,0x8
    0x231c75c: pop    rbx
    0x231c75d: pop    r14
    0x231c75f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    ::xp2::unimplemented(0x231c740);
}

// Linux XP2 RVA 0x242fb70
const char* GreatWork::GetGreatWorkType() const {
    return m_GreatWorkType.c_str();
}

} // namespace GameCore::Definition
