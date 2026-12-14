#include "GameCore/Definition/great_work.hpp"

namespace GameCore::Definition {

// XP2 pending 0x20591c0
const GameCore::Definition::GreatPersonIndividual * GreatWork::GetGreatPersonReference() const {
    /* XP2 assembly
    0x20591c0: mov    rax,QWORD PTR [rdi+0xb0]
    0x20591c7: ret
    */
    ::xp2::unimplemented(0x20591c0);
}

// XP2 pending 0x21fd440
void GreatWork::SetAudio(const char * audio) {
    /* XP2 assembly
    0x21fd440: push   r14
    0x21fd442: push   rbx
    0x21fd443: push   rax
    0x21fd444: mov    rbx,rdi
    0x21fd447: test   rsi,rsi
    0x21fd44a: je     21fd476
    0x21fd44c: mov    r14,rsp
    0x21fd44f: mov    rdi,r14
    0x21fd452: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21fd457: add    rbx,0x40
    0x21fd45b: mov    rdi,rbx
    0x21fd45e: mov    rsi,r14
    0x21fd461: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21fd466: mov    rdi,rsp
    0x21fd469: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21fd46e: add    rsp,0x8
    0x21fd472: pop    rbx
    0x21fd473: pop    r14
    0x21fd475: ret
    0x21fd476: add    rbx,0x40
    0x21fd47a: mov    rdi,rbx
    0x21fd47d: add    rsp,0x8
    0x21fd481: pop    rbx
    0x21fd482: pop    r14
    0x21fd484: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21fd489: mov    rbx,rax
    0x21fd48c: mov    rdi,rsp
    0x21fd48f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21fd494: mov    rdi,rbx
    0x21fd497: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x21fd440);
}

// XP2 pending 0x21fd4a0
void GreatWork::SetEraType(const char * eraType) {
    /* XP2 assembly
    0x21fd4a0: push   r14
    0x21fd4a2: push   rbx
    0x21fd4a3: push   rax
    0x21fd4a4: mov    rbx,rdi
    0x21fd4a7: test   rsi,rsi
    0x21fd4aa: je     21fd4d6
    0x21fd4ac: mov    r14,rsp
    0x21fd4af: mov    rdi,r14
    0x21fd4b2: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21fd4b7: add    rbx,0x50
    0x21fd4bb: mov    rdi,rbx
    0x21fd4be: mov    rsi,r14
    0x21fd4c1: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21fd4c6: mov    rdi,rsp
    0x21fd4c9: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21fd4ce: add    rsp,0x8
    0x21fd4d2: pop    rbx
    0x21fd4d3: pop    r14
    0x21fd4d5: ret
    0x21fd4d6: add    rbx,0x50
    0x21fd4da: mov    rdi,rbx
    0x21fd4dd: add    rsp,0x8
    0x21fd4e1: pop    rbx
    0x21fd4e2: pop    r14
    0x21fd4e4: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21fd4e9: mov    rbx,rax
    0x21fd4ec: mov    rdi,rsp
    0x21fd4ef: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21fd4f4: mov    rdi,rbx
    0x21fd4f7: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x21fd4a0);
}

// XP2 pending 0x21fd500
void GreatWork::SetGreatPersonIndividualType(const char * greatPersonIndividualType) {
    /* XP2 assembly
    0x21fd500: push   r14
    0x21fd502: push   rbx
    0x21fd503: push   rax
    0x21fd504: mov    rbx,rdi
    0x21fd507: test   rsi,rsi
    0x21fd50a: je     21fd536
    0x21fd50c: mov    r14,rsp
    0x21fd50f: mov    rdi,r14
    0x21fd512: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21fd517: add    rbx,0x60
    0x21fd51b: mov    rdi,rbx
    0x21fd51e: mov    rsi,r14
    0x21fd521: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21fd526: mov    rdi,rsp
    0x21fd529: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21fd52e: add    rsp,0x8
    0x21fd532: pop    rbx
    0x21fd533: pop    r14
    0x21fd535: ret
    0x21fd536: add    rbx,0x60
    0x21fd53a: mov    rdi,rbx
    0x21fd53d: add    rsp,0x8
    0x21fd541: pop    rbx
    0x21fd542: pop    r14
    0x21fd544: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21fd549: mov    rbx,rax
    0x21fd54c: mov    rdi,rsp
    0x21fd54f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21fd554: mov    rdi,rbx
    0x21fd557: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x21fd500);
}

// XP2 pending 0x21fd560
void GreatWork::SetGreatWorkObjectType(const char * greatWorkObjectType) {
    /* XP2 assembly
    0x21fd560: push   r14
    0x21fd562: push   rbx
    0x21fd563: push   rax
    0x21fd564: mov    rbx,rsi
    0x21fd567: mov    r14,rdi
    0x21fd56a: lea    rdi,[r14+0x28]
    0x21fd56e: test   rbx,rbx
    0x21fd571: je     21fd585
    0x21fd573: mov    rsi,rbx
    0x21fd576: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21fd57b: mov    rdi,rbx
    0x21fd57e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21fd583: jmp    21fd58c
    0x21fd585: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21fd58a: xor    eax,eax
    0x21fd58c: mov    DWORD PTR [r14+0x18],eax
    0x21fd590: add    rsp,0x8
    0x21fd594: pop    rbx
    0x21fd595: pop    r14
    0x21fd597: ret
    */
    ::xp2::unimplemented(0x21fd560);
}

// XP2 pending 0x21fd5a0
void GreatWork::SetGreatWorkType(const char * greatWorkType) {
    /* XP2 assembly
    0x21fd5a0: push   r14
    0x21fd5a2: push   rbx
    0x21fd5a3: push   rax
    0x21fd5a4: mov    rbx,rsi
    0x21fd5a7: mov    r14,rdi
    0x21fd5aa: lea    rdi,[r14+0x30]
    0x21fd5ae: test   rbx,rbx
    0x21fd5b1: je     21fd5c5
    0x21fd5b3: mov    rsi,rbx
    0x21fd5b6: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21fd5bb: mov    rdi,rbx
    0x21fd5be: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21fd5c3: jmp    21fd5cc
    0x21fd5c5: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21fd5ca: xor    eax,eax
    0x21fd5cc: mov    DWORD PTR [r14+0x1c],eax
    0x21fd5d0: add    rsp,0x8
    0x21fd5d4: pop    rbx
    0x21fd5d5: pop    r14
    0x21fd5d7: ret
    */
    ::xp2::unimplemented(0x21fd5a0);
}

// XP2 pending 0x21fd5e0
void GreatWork::SetImage(const char * image) {
    /* XP2 assembly
    0x21fd5e0: push   r14
    0x21fd5e2: push   rbx
    0x21fd5e3: push   rax
    0x21fd5e4: mov    rbx,rdi
    0x21fd5e7: test   rsi,rsi
    0x21fd5ea: je     21fd616
    0x21fd5ec: mov    r14,rsp
    0x21fd5ef: mov    rdi,r14
    0x21fd5f2: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21fd5f7: add    rbx,0x70
    0x21fd5fb: mov    rdi,rbx
    0x21fd5fe: mov    rsi,r14
    0x21fd601: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21fd606: mov    rdi,rsp
    0x21fd609: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21fd60e: add    rsp,0x8
    0x21fd612: pop    rbx
    0x21fd613: pop    r14
    0x21fd615: ret
    0x21fd616: add    rbx,0x70
    0x21fd61a: mov    rdi,rbx
    0x21fd61d: add    rsp,0x8
    0x21fd621: pop    rbx
    0x21fd622: pop    r14
    0x21fd624: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21fd629: mov    rbx,rax
    0x21fd62c: mov    rdi,rsp
    0x21fd62f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21fd634: mov    rdi,rbx
    0x21fd637: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x21fd5e0);
}

// XP2 pending 0x21fd640
void GreatWork::SetName(const char * name) {
    /* XP2 assembly
    0x21fd640: add    rdi,0x38
    0x21fd644: test   rsi,rsi
    0x21fd647: je     21fd64e
    0x21fd649: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21fd64e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    ::xp2::unimplemented(0x21fd640);
}

// XP2 pending 0x21fd660
void GreatWork::SetQuote(const char * quote) {
    /* XP2 assembly
    0x21fd660: push   r14
    0x21fd662: push   rbx
    0x21fd663: push   rax
    0x21fd664: mov    rbx,rdi
    0x21fd667: test   rsi,rsi
    0x21fd66a: je     21fd696
    0x21fd66c: mov    r14,rsp
    0x21fd66f: mov    rdi,r14
    0x21fd672: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21fd677: sub    rbx,0xffffffffffffff80
    0x21fd67b: mov    rdi,rbx
    0x21fd67e: mov    rsi,r14
    0x21fd681: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21fd686: mov    rdi,rsp
    0x21fd689: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21fd68e: add    rsp,0x8
    0x21fd692: pop    rbx
    0x21fd693: pop    r14
    0x21fd695: ret
    0x21fd696: sub    rbx,0xffffffffffffff80
    0x21fd69a: mov    rdi,rbx
    0x21fd69d: add    rsp,0x8
    0x21fd6a1: pop    rbx
    0x21fd6a2: pop    r14
    0x21fd6a4: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21fd6a9: mov    rbx,rax
    0x21fd6ac: mov    rdi,rsp
    0x21fd6af: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21fd6b4: mov    rdi,rbx
    0x21fd6b7: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x21fd660);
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

// XP2 pending 0x22389a0
void GreatWork::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x22389a0: mov    DWORD PTR [rdi+0x10],esi
    0x22389a3: ret
    */
    ::xp2::unimplemented(0x22389a0);
}

// XP2 pending 0x22389b0
void GreatWork::SetTourism(int32_t tourism) {
    /* XP2 assembly
    0x22389b0: mov    DWORD PTR [rdi+0x20],esi
    0x22389b3: ret
    */
    ::xp2::unimplemented(0x22389b0);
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

// XP2 pending 0x2296140
int32_t GreatWork::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2296140: mov    eax,DWORD PTR [rdi+0x10]
    0x2296143: ret
    */
    ::xp2::unimplemented(0x2296140);
}

// XP2 pending 0x2296460
void GreatWork::SetBuildingCollection(GameCore::Definition::BuildingReferenceCollection && buildingCollection) {
    /* XP2 assembly
    0x2296460: add    rdi,0x90
    0x2296467: jmp    1e12350 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building>&&)@plt>
    */
    ::xp2::unimplemented(0x2296460);
}

// XP2 pending 0x2296490
void GreatWork::SetEraReference(const GameCore::Definition::Era * eraReference) {
    /* XP2 assembly
    0x2296490: mov    QWORD PTR [rdi+0xa8],rsi
    0x2296497: ret
    */
    ::xp2::unimplemented(0x2296490);
}

// XP2 pending 0x22964c0
void GreatWork::SetGreatPersonReference(const GameCore::Definition::GreatPersonIndividual * greatPersonReference) {
    /* XP2 assembly
    0x22964c0: mov    QWORD PTR [rdi+0xb0],rsi
    0x22964c7: ret
    */
    ::xp2::unimplemented(0x22964c0);
}

// XP2 pending 0x22964f0
void GreatWork::SetGreatWorkObjectReference(const GameCore::Definition::GreatWorkObjectType * greatWorkObjectReference) {
    /* XP2 assembly
    0x22964f0: mov    QWORD PTR [rdi+0xb8],rsi
    0x22964f7: ret
    */
    ::xp2::unimplemented(0x22964f0);
}

// XP2 pending 0x22967e0
void GreatWork::SetYieldChanges(GameCore::Definition::GreatWork_YieldChangeReferenceCollection && yieldChanges) {
    /* XP2 assembly
    0x22967e0: add    rdi,0xc0
    0x22967e7: jmp    1f4e7e0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GreatWork_YieldChange>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GreatWork_YieldChange>&&)@plt>
    */
    ::xp2::unimplemented(0x22967e0);
}

// XP2 pending 0x22d8840
void GreatWork::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22d8840: mov    DWORD PTR [rdi+0x14],esi
    0x22d8843: ret
    */
    ::xp2::unimplemented(0x22d8840);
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

// XP2 pending 0x242fb70
const char * GreatWork::GetGreatWorkType() const {
    /* XP2 assembly
    0x242fb70: add    rdi,0x30
    0x242fb74: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    ::xp2::unimplemented(0x242fb70);
}

// XP2 pending 0x26d7520
const GameCore::Definition::BuildingReferenceCollection & GreatWork::GetBuildingCollection() const {
    /* XP2 assembly
    0x26d7520: lea    rax,[rdi+0x90]
    0x26d7527: ret
    */
    ::xp2::unimplemented(0x26d7520);
}

} // namespace GameCore::Definition
