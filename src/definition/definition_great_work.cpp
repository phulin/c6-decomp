
#if 0 // XP2 scaffold
// GameCore::Definition::GreatWork
// XP2 pending 0x2238860
GameCore::Definition::GreatWork::GreatWork() {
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
    throw "TODO: reconstruct 0x2238860";
}
// XP2 pending 0x227cdb0
GameCore::Definition::GreatWork::~GreatWork() {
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
    throw "TODO: reconstruct 0x227cdb0";
}
// XP2 pending 0x227ce30
GameCore::Definition::GreatWork::~GreatWork() {
    /* XP2 assembly
    0x227ce30: push   rbx
    0x227ce31: mov    rbx,rdi
    0x227ce34: call   1e1b9d0 <GameCore::Definition::GreatWork::~GreatWork()@plt>
    0x227ce39: mov    rdi,rbx
    0x227ce3c: pop    rbx
    0x227ce3d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x227ce30";
}
// XP2 pending 0x2296140
int32 GameCore::Definition::GreatWork::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2296140: mov    eax,DWORD PTR [rdi+0x10]
    0x2296143: ret
    */
    throw "TODO: reconstruct 0x2296140";
}
// XP2 pending 0x22389a0
void GameCore::Definition::GreatWork::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x22389a0: mov    DWORD PTR [rdi+0x10],esi
    0x22389a3: ret
    */
    throw "TODO: reconstruct 0x22389a0";
}
// XP2 pending 0x22d8840
void GameCore::Definition::GreatWork::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22d8840: mov    DWORD PTR [rdi+0x14],esi
    0x22d8843: ret
    */
    throw "TODO: reconstruct 0x22d8840";
}
// XP2 pending 0x21fd440
void GameCore::Definition::GreatWork::SetAudio(const char * audio) {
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
    throw "TODO: reconstruct 0x21fd440";
}
// XP2 pending 0x21fd4a0
void GameCore::Definition::GreatWork::SetEraType(const char * eraType) {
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
    throw "TODO: reconstruct 0x21fd4a0";
}
// XP2 pending 0x21fd500
void GameCore::Definition::GreatWork::SetGreatPersonIndividualType(const char * greatPersonIndividualType) {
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
    throw "TODO: reconstruct 0x21fd500";
}
// XP2 pending 0x21fd560
void GameCore::Definition::GreatWork::SetGreatWorkObjectType(const char * greatWorkObjectType) {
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
    throw "TODO: reconstruct 0x21fd560";
}
// XP2 pending 0x242fb70
const char * GameCore::Definition::GreatWork::GetGreatWorkType() const {
    /* XP2 assembly
    0x242fb70: add    rdi,0x30
    0x242fb74: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x242fb70";
}
// XP2 pending 0x21fd5a0
void GameCore::Definition::GreatWork::SetGreatWorkType(const char * greatWorkType) {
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
    throw "TODO: reconstruct 0x21fd5a0";
}
// XP2 pending 0x21fd5e0
void GameCore::Definition::GreatWork::SetImage(const char * image) {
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
    throw "TODO: reconstruct 0x21fd5e0";
}
// XP2 pending 0x21fd640
void GameCore::Definition::GreatWork::SetName(const char * name) {
    /* XP2 assembly
    0x21fd640: add    rdi,0x38
    0x21fd644: test   rsi,rsi
    0x21fd647: je     21fd64e
    0x21fd649: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21fd64e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x21fd640";
}
// XP2 pending 0x21fd660
void GameCore::Definition::GreatWork::SetQuote(const char * quote) {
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
    throw "TODO: reconstruct 0x21fd660";
}
// XP2 pending 0x22389b0
void GameCore::Definition::GreatWork::SetTourism(int32 tourism) {
    /* XP2 assembly
    0x22389b0: mov    DWORD PTR [rdi+0x20],esi
    0x22389b3: ret
    */
    throw "TODO: reconstruct 0x22389b0";
}
// XP2 pending 0x26d7520
const GameCore::Definition::BuildingReferenceCollection & GameCore::Definition::GreatWork::GetBuildingCollection() const {
    /* XP2 assembly
    0x26d7520: lea    rax,[rdi+0x90]
    0x26d7527: ret
    */
    throw "TODO: reconstruct 0x26d7520";
}
// XP2 pending 0x2296460
void GameCore::Definition::GreatWork::SetBuildingCollection(GameCore::Definition::BuildingReferenceCollection && buildingCollection) {
    /* XP2 assembly
    0x2296460: add    rdi,0x90
    0x2296467: jmp    1e12350 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building>&&)@plt>
    */
    throw "TODO: reconstruct 0x2296460";
}
// XP2 pending 0x2296490
void GameCore::Definition::GreatWork::SetEraReference(const GameCore::Definition::Era * eraReference) {
    /* XP2 assembly
    0x2296490: mov    QWORD PTR [rdi+0xa8],rsi
    0x2296497: ret
    */
    throw "TODO: reconstruct 0x2296490";
}
// XP2 pending 0x20591c0
const GameCore::Definition::GreatPersonIndividual * GameCore::Definition::GreatWork::GetGreatPersonReference() const {
    /* XP2 assembly
    0x20591c0: mov    rax,QWORD PTR [rdi+0xb0]
    0x20591c7: ret
    */
    throw "TODO: reconstruct 0x20591c0";
}
// XP2 pending 0x22964c0
void GameCore::Definition::GreatWork::SetGreatPersonReference(const GameCore::Definition::GreatPersonIndividual * greatPersonReference) {
    /* XP2 assembly
    0x22964c0: mov    QWORD PTR [rdi+0xb0],rsi
    0x22964c7: ret
    */
    throw "TODO: reconstruct 0x22964c0";
}
// XP2 pending 0x22964f0
void GameCore::Definition::GreatWork::SetGreatWorkObjectReference(const GameCore::Definition::GreatWorkObjectType * greatWorkObjectReference) {
    /* XP2 assembly
    0x22964f0: mov    QWORD PTR [rdi+0xb8],rsi
    0x22964f7: ret
    */
    throw "TODO: reconstruct 0x22964f0";
}
// XP2 pending 0x22967e0
void GameCore::Definition::GreatWork::SetYieldChanges(GameCore::Definition::GreatWork_YieldChangeReferenceCollection && yieldChanges) {
    /* XP2 assembly
    0x22967e0: add    rdi,0xc0
    0x22967e7: jmp    1f4e7e0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GreatWork_YieldChange>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GreatWork_YieldChange>&&)@plt>
    */
    throw "TODO: reconstruct 0x22967e0";
}
// XP2 pending 0x231c740
void GameCore::Definition::GreatWork::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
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
    throw "TODO: reconstruct 0x231c740";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::GreatWorkBuildingCollectionPropertyBuilder
// XP2 pending 0x2296420
const char * GameCore::Definition::GreatWorkBuildingCollectionPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2296420: lea    rax,[rip+0xbb7de5]        # 2e4e20c <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x185ec>
    0x2296427: ret
    */
    throw "TODO: reconstruct 0x2296420";
}
// XP2 pending 0x2296450
void GameCore::Definition::GreatWorkBuildingCollectionPropertyBuilder::AssignProperty(GameCore::Definition::GreatWork * greatWork, GameCore::Definition::BuildingReferenceCollection && buildingCollection) {
    /* XP2 assembly
    0x2296450: jmp    1e213f0 <GameCore::Definition::GreatWork::SetBuildingCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building>&&)@plt>
    */
    throw "TODO: reconstruct 0x2296450";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::GreatWorkCollectionBuilder
// XP2 pending 0x21fd6c0
GameCore::Definition::GreatWork * GameCore::Definition::GreatWorkCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21fd6c0: push   r14
    0x21fd6c2: push   rbx
    0x21fd6c3: push   rax
    0x21fd6c4: mov    r14,rdi
    0x21fd6c7: mov    edi,0xd8
    0x21fd6cc: call   1e72570 <operator new(unsigned long)@plt>
    0x21fd6d1: mov    rbx,rax
    0x21fd6d4: xorps  xmm0,xmm0
    0x21fd6d7: movaps XMMWORD PTR [rbx+0xc0],xmm0
    0x21fd6de: movaps XMMWORD PTR [rbx+0xb0],xmm0
    0x21fd6e5: movaps XMMWORD PTR [rbx+0xa0],xmm0
    0x21fd6ec: movaps XMMWORD PTR [rbx+0x90],xmm0
    0x21fd6f3: movaps XMMWORD PTR [rbx+0x80],xmm0
    0x21fd6fa: movaps XMMWORD PTR [rbx+0x70],xmm0
    0x21fd6fe: movaps XMMWORD PTR [rbx+0x60],xmm0
    0x21fd702: movaps XMMWORD PTR [rbx+0x50],xmm0
    0x21fd706: movaps XMMWORD PTR [rbx+0x40],xmm0
    0x21fd70a: movaps XMMWORD PTR [rbx+0x30],xmm0
    0x21fd70e: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x21fd712: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x21fd716: movaps XMMWORD PTR [rbx],xmm0
    0x21fd719: mov    QWORD PTR [rbx+0xd0],0x0
    0x21fd724: mov    rdi,rbx
    0x21fd727: call   1e9e2a0 <GameCore::Definition::GreatWork::GreatWork()@plt>
    0x21fd72c: mov    rax,QWORD PTR [r14]
    0x21fd72f: xor    esi,esi
    0x21fd731: mov    rdi,r14
    0x21fd734: call   QWORD PTR [rax+0xf8]
    0x21fd73a: mov    rdi,rbx
    0x21fd73d: mov    esi,eax
    0x21fd73f: call   1e3e6c0 <GameCore::Definition::GreatWork::SetDatabaseRowId(int)@plt>
    0x21fd744: mov    rax,QWORD PTR [r14]
    0x21fd747: mov    esi,0x1
    0x21fd74c: mov    rdi,r14
    0x21fd74f: call   QWORD PTR [rax+0xd0]
    0x21fd755: cmp    eax,0x5
    0x21fd758: jne    21fd761
    0x21fd75a: xor    esi,esi
    0x21fd75c: mov    rdi,rbx
    0x21fd75f: jmp    21fd778
    0x21fd761: mov    rax,QWORD PTR [r14]
    0x21fd764: mov    esi,0x1
    0x21fd769: mov    rdi,r14
    0x21fd76c: call   QWORD PTR [rax+0xe8]
    0x21fd772: mov    rdi,rbx
    0x21fd775: mov    rsi,rax
    0x21fd778: call   1e42bd0 <GameCore::Definition::GreatWork::SetAudio(char const*)@plt>
    0x21fd77d: mov    rax,QWORD PTR [r14]
    0x21fd780: mov    esi,0x2
    0x21fd785: mov    rdi,r14
    0x21fd788: call   QWORD PTR [rax+0xd0]
    0x21fd78e: cmp    eax,0x5
    0x21fd791: jne    21fd79a
    0x21fd793: xor    esi,esi
    0x21fd795: mov    rdi,rbx
    0x21fd798: jmp    21fd7b1
    0x21fd79a: mov    rax,QWORD PTR [r14]
    0x21fd79d: mov    esi,0x2
    0x21fd7a2: mov    rdi,r14
    0x21fd7a5: call   QWORD PTR [rax+0xe8]
    0x21fd7ab: mov    rdi,rbx
    0x21fd7ae: mov    rsi,rax
    0x21fd7b1: call   1efdda0 <GameCore::Definition::GreatWork::SetEraType(char const*)@plt>
    0x21fd7b6: mov    rax,QWORD PTR [r14]
    0x21fd7b9: mov    esi,0x3
    0x21fd7be: mov    rdi,r14
    0x21fd7c1: call   QWORD PTR [rax+0xd0]
    0x21fd7c7: cmp    eax,0x5
    0x21fd7ca: jne    21fd7d3
    0x21fd7cc: xor    esi,esi
    0x21fd7ce: mov    rdi,rbx
    0x21fd7d1: jmp    21fd7ea
    0x21fd7d3: mov    rax,QWORD PTR [r14]
    0x21fd7d6: mov    esi,0x3
    0x21fd7db: mov    rdi,r14
    0x21fd7de: call   QWORD PTR [rax+0xe8]
    0x21fd7e4: mov    rdi,rbx
    0x21fd7e7: mov    rsi,rax
    0x21fd7ea: call   1f54ce0 <GameCore::Definition::GreatWork::SetGreatPersonIndividualType(char const*)@plt>
    0x21fd7ef: mov    rax,QWORD PTR [r14]
    0x21fd7f2: mov    esi,0x4
    0x21fd7f7: mov    rdi,r14
    0x21fd7fa: call   QWORD PTR [rax+0xe8]
    0x21fd800: mov    rdi,rbx
    0x21fd803: mov    rsi,rax
    0x21fd806: call   1f499a0 <GameCore::Definition::GreatWork::SetGreatWorkObjectType(char const*)@plt>
    0x21fd80b: mov    rax,QWORD PTR [r14]
    0x21fd80e: mov    esi,0x5
    0x21fd813: mov    rdi,r14
    0x21fd816: call   QWORD PTR [rax+0xe8]
    0x21fd81c: mov    rdi,rbx
    0x21fd81f: mov    rsi,rax
    0x21fd822: call   1f08ec0 <GameCore::Definition::GreatWork::SetGreatWorkType(char const*)@plt>
    0x21fd827: mov    rax,QWORD PTR [r14]
    0x21fd82a: mov    esi,0x6
    0x21fd82f: mov    rdi,r14
    0x21fd832: call   QWORD PTR [rax+0xd0]
    0x21fd838: cmp    eax,0x5
    0x21fd83b: jne    21fd844
    0x21fd83d: xor    esi,esi
    0x21fd83f: mov    rdi,rbx
    0x21fd842: jmp    21fd85b
    0x21fd844: mov    rax,QWORD PTR [r14]
    0x21fd847: mov    esi,0x6
    0x21fd84c: mov    rdi,r14
    0x21fd84f: call   QWORD PTR [rax+0xe8]
    0x21fd855: mov    rdi,rbx
    0x21fd858: mov    rsi,rax
    0x21fd85b: call   1ea1140 <GameCore::Definition::GreatWork::SetImage(char const*)@plt>
    0x21fd860: mov    rax,QWORD PTR [r14]
    0x21fd863: mov    esi,0x7
    0x21fd868: mov    rdi,r14
    0x21fd86b: call   QWORD PTR [rax+0xe8]
    0x21fd871: mov    rdi,rbx
    0x21fd874: mov    rsi,rax
    0x21fd877: call   1e9d960 <GameCore::Definition::GreatWork::SetName(char const*)@plt>
    0x21fd87c: mov    rax,QWORD PTR [r14]
    0x21fd87f: mov    esi,0x8
    0x21fd884: mov    rdi,r14
    0x21fd887: call   QWORD PTR [rax+0xd0]
    0x21fd88d: cmp    eax,0x5
    0x21fd890: jne    21fd899
    0x21fd892: xor    esi,esi
    0x21fd894: mov    rdi,rbx
    0x21fd897: jmp    21fd8b0
    0x21fd899: mov    rax,QWORD PTR [r14]
    0x21fd89c: mov    esi,0x8
    0x21fd8a1: mov    rdi,r14
    0x21fd8a4: call   QWORD PTR [rax+0xe8]
    0x21fd8aa: mov    rdi,rbx
    0x21fd8ad: mov    rsi,rax
    0x21fd8b0: call   1ec2b30 <GameCore::Definition::GreatWork::SetQuote(char const*)@plt>
    0x21fd8b5: mov    rax,QWORD PTR [r14]
    0x21fd8b8: mov    esi,0x9
    0x21fd8bd: mov    rdi,r14
    0x21fd8c0: call   QWORD PTR [rax+0xf8]
    0x21fd8c6: mov    rdi,rbx
    0x21fd8c9: mov    esi,eax
    0x21fd8cb: call   1e16c10 <GameCore::Definition::GreatWork::SetTourism(int)@plt>
    0x21fd8d0: mov    rax,rbx
    0x21fd8d3: add    rsp,0x8
    0x21fd8d7: pop    rbx
    0x21fd8d8: pop    r14
    0x21fd8da: ret
    0x21fd8db: mov    r14,rax
    0x21fd8de: mov    rdi,rbx
    0x21fd8e1: call   1e79f60 <operator delete(void*)@plt>
    0x21fd8e6: mov    rdi,r14
    0x21fd8e9: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21fd6c0";
}
// XP2 pending 0x21fd8f0
const char * GameCore::Definition::GreatWorkCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21fd8f0: lea    rax,[rip+0xc3ecc4]        # 2e3c5bb <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x699b>
    0x21fd8f7: ret
    */
    throw "TODO: reconstruct 0x21fd8f0";
}
// XP2 pending 0x21fd900
const char * GameCore::Definition::GreatWorkCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21fd900: lea    rax,[rip+0xc3ecd4]        # 2e3c5db <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x69bb>
    0x21fd907: ret
    */
    throw "TODO: reconstruct 0x21fd900";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::GreatWorkEraReferencePropertyBuilder
// XP2 pending 0x2296470
const char * GameCore::Definition::GreatWorkEraReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2296470: lea    rax,[rip+0xbb7f80]        # 2e4e3f7 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x187d7>
    0x2296477: ret
    */
    throw "TODO: reconstruct 0x2296470";
}
// XP2 pending 0x2296480
void GameCore::Definition::GreatWorkEraReferencePropertyBuilder::AssignProperty(GameCore::Definition::GreatWork * greatWork, const GameCore::Definition::Era * eraReference) {
    /* XP2 assembly
    0x2296480: jmp    1f0cfc0 <GameCore::Definition::GreatWork::SetEraReference(GameCore::Definition::Era const*)@plt>
    */
    throw "TODO: reconstruct 0x2296480";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::GreatWorkGreatPersonReferencePropertyBuilder
// XP2 pending 0x22964a0
const char * GameCore::Definition::GreatWorkGreatPersonReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x22964a0: lea    rax,[rip+0xbb7fd8]        # 2e4e47f <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1885f>
    0x22964a7: ret
    */
    throw "TODO: reconstruct 0x22964a0";
}
// XP2 pending 0x22964b0
void GameCore::Definition::GreatWorkGreatPersonReferencePropertyBuilder::AssignProperty(GameCore::Definition::GreatWork * greatWork, const GameCore::Definition::GreatPersonIndividual * greatPersonReference) {
    /* XP2 assembly
    0x22964b0: jmp    1ec23a0 <GameCore::Definition::GreatWork::SetGreatPersonReference(GameCore::Definition::GreatPersonIndividual const*)@plt>
    */
    throw "TODO: reconstruct 0x22964b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::GreatWorkGreatWorkObjectReferencePropertyBuilder
// XP2 pending 0x22964d0
const char * GameCore::Definition::GreatWorkGreatWorkObjectReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x22964d0: lea    rax,[rip+0xbb8066]        # 2e4e53d <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1891d>
    0x22964d7: ret
    */
    throw "TODO: reconstruct 0x22964d0";
}
// XP2 pending 0x22964e0
void GameCore::Definition::GreatWorkGreatWorkObjectReferencePropertyBuilder::AssignProperty(GameCore::Definition::GreatWork * greatWork, const GameCore::Definition::GreatWorkObjectType * greatWorkObjectReference) {
    /* XP2 assembly
    0x22964e0: jmp    1e415e0 <GameCore::Definition::GreatWork::SetGreatWorkObjectReference(GameCore::Definition::GreatWorkObjectType const*)@plt>
    */
    throw "TODO: reconstruct 0x22964e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::GreatWorkYieldChangesPropertyBuilder
// XP2 pending 0x2296500
const char * GameCore::Definition::GreatWorkYieldChangesPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2296500: lea    rax,[rip+0xbb80e6]        # 2e4e5ed <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x189cd>
    0x2296507: ret
    */
    throw "TODO: reconstruct 0x2296500";
}
// XP2 pending 0x2296590
void GameCore::Definition::GreatWorkYieldChangesPropertyBuilder::AssignProperty(GameCore::Definition::GreatWork * greatWork, GameCore::Definition::GreatWork_YieldChangeReferenceCollection && yieldChanges) {
    /* XP2 assembly
    0x2296590: jmp    1e91490 <GameCore::Definition::GreatWork::SetYieldChanges(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GreatWork_YieldChange>&&)@plt>
    */
    throw "TODO: reconstruct 0x2296590";
}
#endif // XP2 scaffold
