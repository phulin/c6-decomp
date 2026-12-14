
#if 0 // XP2 scaffold
// GameCore::Definition::HeroClass
// XP2 pending 0x2239920
GameCore::Definition::HeroClass::HeroClass() {
    /* XP2 assembly
    0x2239920: push   rbp
    0x2239921: push   r15
    0x2239923: push   r14
    0x2239925: push   r13
    0x2239927: push   r12
    0x2239929: push   rbx
    0x223992a: sub    rsp,0x18
    0x223992e: mov    rbx,rdi
    0x2239931: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2239936: mov    rax,QWORD PTR [rip+0x18d7403]        # 3b10d40 <vtable for GameCore::Definition::HeroClass+0xeb418>
    0x223993d: add    rax,0x10
    0x2239941: mov    QWORD PTR [rbx],rax
    0x2239944: lea    r14,[rbx+0x30]
    0x2239948: mov    rdi,r14
    0x223994b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2239950: lea    rbp,[rbx+0x38]
    0x2239954: mov    rdi,rbp
    0x2239957: mov    QWORD PTR [rsp+0x10],r14
    0x223995c: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2239961: lea    r12,[rbx+0x40]
    0x2239965: mov    rdi,r12
    0x2239968: mov    QWORD PTR [rsp+0x8],rbp
    0x223996d: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2239972: lea    r13,[rbx+0x48]
    0x2239976: mov    rdi,r13
    0x2239979: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x223997e: lea    rbp,[rbx+0x58]
    0x2239982: mov    rdi,rbp
    0x2239985: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x223998a: lea    r14,[rbx+0x68]
    0x223998e: mov    rdi,r14
    0x2239991: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2239996: lea    r15,[rbx+0x78]
    0x223999a: mov    rdi,r15
    0x223999d: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x22399a2: mov    rdi,rbx
    0x22399a5: sub    rdi,0xffffffffffffff80
    0x22399a9: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x22399ae: add    rsp,0x18
    0x22399b2: pop    rbx
    0x22399b3: pop    r12
    0x22399b5: pop    r13
    0x22399b7: pop    r14
    0x22399b9: pop    r15
    0x22399bb: pop    rbp
    0x22399bc: ret
    0x22399bd: mov    QWORD PTR [rsp],rax
    0x22399c1: mov    rdi,r15
    0x22399c4: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22399c9: jmp    22399cf
    0x22399cb: mov    QWORD PTR [rsp],rax
    0x22399cf: mov    rdi,r14
    0x22399d2: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22399d7: jmp    22399dd
    0x22399d9: mov    QWORD PTR [rsp],rax
    0x22399dd: mov    rdi,rbp
    0x22399e0: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22399e5: jmp    22399eb
    0x22399e7: mov    QWORD PTR [rsp],rax
    0x22399eb: mov    rdi,r13
    0x22399ee: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22399f3: jmp    22399f9
    0x22399f5: mov    QWORD PTR [rsp],rax
    0x22399f9: mov    rdi,r12
    0x22399fc: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2239a01: mov    rdi,QWORD PTR [rsp+0x8]
    0x2239a06: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2239a0b: mov    rdi,QWORD PTR [rsp+0x10]
    0x2239a10: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2239a15: mov    rdi,rbx
    0x2239a18: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2239a1d: mov    rdi,QWORD PTR [rsp]
    0x2239a21: call   1f76d40 <_Unwind_Resume@plt>
    0x2239a26: mov    QWORD PTR [rsp],rax
    0x2239a2a: jmp    2239a01
    0x2239a2c: mov    QWORD PTR [rsp],rax
    0x2239a30: jmp    2239a0b
    0x2239a32: mov    QWORD PTR [rsp],rax
    0x2239a36: jmp    2239a15
    */
    throw "TODO: reconstruct 0x2239920";
}
// XP2 pending 0x227d1a0
GameCore::Definition::HeroClass::~HeroClass() {
    /* XP2 assembly
    0x227d1a0: push   rbx
    0x227d1a1: mov    rbx,rdi
    0x227d1a4: mov    rax,QWORD PTR [rip+0x1893b95]        # 3b10d40 <vtable for GameCore::Definition::HeroClass+0xeb418>
    0x227d1ab: add    rax,0x10
    0x227d1af: mov    QWORD PTR [rbx],rax
    0x227d1b2: sub    rdi,0xffffffffffffff80
    0x227d1b6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227d1bb: lea    rdi,[rbx+0x78]
    0x227d1bf: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227d1c4: lea    rdi,[rbx+0x68]
    0x227d1c8: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227d1cd: lea    rdi,[rbx+0x58]
    0x227d1d1: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227d1d6: lea    rdi,[rbx+0x48]
    0x227d1da: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227d1df: lea    rdi,[rbx+0x40]
    0x227d1e3: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227d1e8: lea    rdi,[rbx+0x38]
    0x227d1ec: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227d1f1: lea    rdi,[rbx+0x30]
    0x227d1f5: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227d1fa: mov    rdi,rbx
    0x227d1fd: pop    rbx
    0x227d1fe: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x227d1a0";
}
// XP2 pending 0x227d210
GameCore::Definition::HeroClass::~HeroClass() {
    /* XP2 assembly
    0x227d210: push   rbx
    0x227d211: mov    rbx,rdi
    0x227d214: call   1e8d790 <GameCore::Definition::HeroClass::~HeroClass()@plt>
    0x227d219: mov    rdi,rbx
    0x227d21c: pop    rbx
    0x227d21d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x227d210";
}
// XP2 pending 0x2296a70
int32 GameCore::Definition::HeroClass::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2296a70: mov    eax,DWORD PTR [rdi+0x10]
    0x2296a73: ret
    */
    throw "TODO: reconstruct 0x2296a70";
}
// XP2 pending 0x2239a40
void GameCore::Definition::HeroClass::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x2239a40: mov    DWORD PTR [rdi+0x10],esi
    0x2239a43: ret
    */
    throw "TODO: reconstruct 0x2239a40";
}
// XP2 pending 0x20e32f0
uint32 GameCore::Definition::HeroClass::GetCollectionIndex() const {
    /* XP2 assembly
    0x20e32f0: mov    eax,DWORD PTR [rdi+0x14]
    0x20e32f3: ret
    */
    throw "TODO: reconstruct 0x20e32f0";
}
// XP2 pending 0x22dca70
void GameCore::Definition::HeroClass::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22dca70: mov    DWORD PTR [rdi+0x14],esi
    0x22dca73: ret
    */
    throw "TODO: reconstruct 0x22dca70";
}
// XP2 pending 0x22dcfa0
uint32 GameCore::Definition::HeroClass::GetTypeHash() const {
    /* XP2 assembly
    0x22dcfa0: mov    eax,DWORD PTR [rdi+0x1c]
    0x22dcfa3: ret
    */
    throw "TODO: reconstruct 0x22dcfa0";
}
// XP2 pending 0x20e32e0
const char * GameCore::Definition::HeroClass::GetTypeName() const {
    /* XP2 assembly
    0x20e32e0: add    rdi,0x38
    0x20e32e4: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x20e32e0";
}
// XP2 pending 0x265b290
const char * GameCore::Definition::HeroClass::GetArtifactGreatWorkType() const {
    /* XP2 assembly
    0x265b290: push   rbx
    0x265b291: mov    rbx,rdi
    0x265b294: add    rbx,0x48
    0x265b298: mov    rdi,rbx
    0x265b29b: call   1e8df60 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::IsValid() const@plt>
    0x265b2a0: test   al,al
    0x265b2a2: je     265b2b5
    0x265b2a4: mov    rdi,rbx
    0x265b2a7: call   1e63aa0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Get() const@plt>
    0x265b2ac: mov    rdi,rax
    0x265b2af: pop    rbx
    0x265b2b0: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x265b2b5: xor    eax,eax
    0x265b2b7: pop    rbx
    0x265b2b8: ret
    */
    throw "TODO: reconstruct 0x265b290";
}
// XP2 pending 0x265b000
uint32 GameCore::Definition::HeroClass::GetArtifactGreatWorkTypeHash() const {
    /* XP2 assembly
    0x265b000: mov    eax,DWORD PTR [rdi+0x24]
    0x265b003: ret
    */
    throw "TODO: reconstruct 0x265b000";
}
// XP2 pending 0x21fe780
void GameCore::Definition::HeroClass::SetArtifactGreatWorkType(const char * artifactGreatWorkType) {
    /* XP2 assembly
    0x21fe780: push   r15
    0x21fe782: push   r14
    0x21fe784: push   rbx
    0x21fe785: sub    rsp,0x10
    0x21fe789: mov    rbx,rsi
    0x21fe78c: mov    r14,rdi
    0x21fe78f: test   rbx,rbx
    0x21fe792: je     21fe7c4
    0x21fe794: lea    r15,[rsp+0x8]
    0x21fe799: mov    rdi,r15
    0x21fe79c: mov    rsi,rbx
    0x21fe79f: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21fe7a4: lea    rdi,[r14+0x48]
    0x21fe7a8: mov    rsi,r15
    0x21fe7ab: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21fe7b0: lea    rdi,[rsp+0x8]
    0x21fe7b5: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21fe7ba: mov    rdi,rbx
    0x21fe7bd: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21fe7c2: jmp    21fe7cf
    0x21fe7c4: lea    rdi,[r14+0x48]
    0x21fe7c8: call   1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21fe7cd: xor    eax,eax
    0x21fe7cf: mov    DWORD PTR [r14+0x24],eax
    0x21fe7d3: add    rsp,0x10
    0x21fe7d7: pop    rbx
    0x21fe7d8: pop    r14
    0x21fe7da: pop    r15
    0x21fe7dc: ret
    0x21fe7dd: mov    rbx,rax
    0x21fe7e0: lea    rdi,[rsp+0x8]
    0x21fe7e5: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21fe7ea: mov    rdi,rbx
    0x21fe7ed: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21fe780";
}
// XP2 pending 0x265b140
uint32 GameCore::Definition::HeroClass::GetCreationProjectTypeHash() const {
    /* XP2 assembly
    0x265b140: mov    eax,DWORD PTR [rdi+0x18]
    0x265b143: ret
    */
    throw "TODO: reconstruct 0x265b140";
}
// XP2 pending 0x21fe800
void GameCore::Definition::HeroClass::SetCreationProjectType(const char * creationProjectType) {
    /* XP2 assembly
    0x21fe800: push   r14
    0x21fe802: push   rbx
    0x21fe803: push   rax
    0x21fe804: mov    rbx,rsi
    0x21fe807: mov    r14,rdi
    0x21fe80a: lea    rdi,[r14+0x30]
    0x21fe80e: test   rbx,rbx
    0x21fe811: je     21fe825
    0x21fe813: mov    rsi,rbx
    0x21fe816: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21fe81b: mov    rdi,rbx
    0x21fe81e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21fe823: jmp    21fe82c
    0x21fe825: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21fe82a: xor    eax,eax
    0x21fe82c: mov    DWORD PTR [r14+0x18],eax
    0x21fe830: add    rsp,0x8
    0x21fe834: pop    rbx
    0x21fe835: pop    r14
    0x21fe837: ret
    */
    throw "TODO: reconstruct 0x21fe800";
}
// XP2 pending 0x21fe840
void GameCore::Definition::HeroClass::SetDescription(const char * description) {
    /* XP2 assembly
    0x21fe840: add    rdi,0x78
    0x21fe844: test   rsi,rsi
    0x21fe847: je     21fe84e
    0x21fe849: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21fe84e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x21fe840";
}
// XP2 pending 0x21fe860
void GameCore::Definition::HeroClass::SetDiscoveryMinEraType(const char * discoveryMinEraType) {
    /* XP2 assembly
    0x21fe860: push   r15
    0x21fe862: push   r14
    0x21fe864: push   rbx
    0x21fe865: sub    rsp,0x10
    0x21fe869: mov    rbx,rsi
    0x21fe86c: mov    r14,rdi
    0x21fe86f: test   rbx,rbx
    0x21fe872: je     21fe8a4
    0x21fe874: lea    r15,[rsp+0x8]
    0x21fe879: mov    rdi,r15
    0x21fe87c: mov    rsi,rbx
    0x21fe87f: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21fe884: lea    rdi,[r14+0x58]
    0x21fe888: mov    rsi,r15
    0x21fe88b: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21fe890: lea    rdi,[rsp+0x8]
    0x21fe895: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21fe89a: mov    rdi,rbx
    0x21fe89d: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21fe8a2: jmp    21fe8af
    0x21fe8a4: lea    rdi,[r14+0x58]
    0x21fe8a8: call   1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21fe8ad: xor    eax,eax
    0x21fe8af: mov    DWORD PTR [r14+0x28],eax
    0x21fe8b3: add    rsp,0x10
    0x21fe8b7: pop    rbx
    0x21fe8b8: pop    r14
    0x21fe8ba: pop    r15
    0x21fe8bc: ret
    0x21fe8bd: mov    rbx,rax
    0x21fe8c0: lea    rdi,[rsp+0x8]
    0x21fe8c5: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21fe8ca: mov    rdi,rbx
    0x21fe8cd: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21fe860";
}
// XP2 pending 0x265b1e0
const char * GameCore::Definition::HeroClass::GetEpicGreatWorkType() const {
    /* XP2 assembly
    0x265b1e0: push   rbx
    0x265b1e1: mov    rbx,rdi
    0x265b1e4: add    rbx,0x68
    0x265b1e8: mov    rdi,rbx
    0x265b1eb: call   1e8df60 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::IsValid() const@plt>
    0x265b1f0: test   al,al
    0x265b1f2: je     265b205
    0x265b1f4: mov    rdi,rbx
    0x265b1f7: call   1e63aa0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Get() const@plt>
    0x265b1fc: mov    rdi,rax
    0x265b1ff: pop    rbx
    0x265b200: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x265b205: xor    eax,eax
    0x265b207: pop    rbx
    0x265b208: ret
    */
    throw "TODO: reconstruct 0x265b1e0";
}
// XP2 pending 0x265b280
uint32 GameCore::Definition::HeroClass::GetEpicGreatWorkTypeHash() const {
    /* XP2 assembly
    0x265b280: mov    eax,DWORD PTR [rdi+0x2c]
    0x265b283: ret
    */
    throw "TODO: reconstruct 0x265b280";
}
// XP2 pending 0x21fe8e0
void GameCore::Definition::HeroClass::SetEpicGreatWorkType(const char * epicGreatWorkType) {
    /* XP2 assembly
    0x21fe8e0: push   r15
    0x21fe8e2: push   r14
    0x21fe8e4: push   rbx
    0x21fe8e5: sub    rsp,0x10
    0x21fe8e9: mov    rbx,rsi
    0x21fe8ec: mov    r14,rdi
    0x21fe8ef: test   rbx,rbx
    0x21fe8f2: je     21fe924
    0x21fe8f4: lea    r15,[rsp+0x8]
    0x21fe8f9: mov    rdi,r15
    0x21fe8fc: mov    rsi,rbx
    0x21fe8ff: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21fe904: lea    rdi,[r14+0x68]
    0x21fe908: mov    rsi,r15
    0x21fe90b: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21fe910: lea    rdi,[rsp+0x8]
    0x21fe915: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21fe91a: mov    rdi,rbx
    0x21fe91d: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21fe922: jmp    21fe92f
    0x21fe924: lea    rdi,[r14+0x68]
    0x21fe928: call   1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21fe92d: xor    eax,eax
    0x21fe92f: mov    DWORD PTR [r14+0x2c],eax
    0x21fe933: add    rsp,0x10
    0x21fe937: pop    rbx
    0x21fe938: pop    r14
    0x21fe93a: pop    r15
    0x21fe93c: ret
    0x21fe93d: mov    rbx,rax
    0x21fe940: lea    rdi,[rsp+0x8]
    0x21fe945: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21fe94a: mov    rdi,rbx
    0x21fe94d: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21fe8e0";
}
// XP2 pending 0x21fe960
void GameCore::Definition::HeroClass::SetHeroClassType(const char * heroClassType) {
    /* XP2 assembly
    0x21fe960: push   r14
    0x21fe962: push   rbx
    0x21fe963: push   rax
    0x21fe964: mov    rbx,rsi
    0x21fe967: mov    r14,rdi
    0x21fe96a: lea    rdi,[r14+0x38]
    0x21fe96e: test   rbx,rbx
    0x21fe971: je     21fe985
    0x21fe973: mov    rsi,rbx
    0x21fe976: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21fe97b: mov    rdi,rbx
    0x21fe97e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21fe983: jmp    21fe98c
    0x21fe985: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21fe98a: xor    eax,eax
    0x21fe98c: mov    DWORD PTR [r14+0x1c],eax
    0x21fe990: add    rsp,0x8
    0x21fe994: pop    rbx
    0x21fe995: pop    r14
    0x21fe997: ret
    */
    throw "TODO: reconstruct 0x21fe960";
}
// XP2 pending 0x265a750
const char * GameCore::Definition::HeroClass::GetName() const {
    /* XP2 assembly
    0x265a750: sub    rdi,0xffffffffffffff80
    0x265a754: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x265a750";
}
// XP2 pending 0x21fe9a0
void GameCore::Definition::HeroClass::SetName(const char * name) {
    /* XP2 assembly
    0x21fe9a0: sub    rdi,0xffffffffffffff80
    0x21fe9a4: test   rsi,rsi
    0x21fe9a7: je     21fe9ae
    0x21fe9a9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21fe9ae: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x21fe9a0";
}
// XP2 pending 0x2c2c140
uint32 GameCore::Definition::HeroClass::GetUnitTypeHash() const {
    /* XP2 assembly
    0x2c2c140: mov    eax,DWORD PTR [rdi+0x20]
    0x2c2c143: ret
    */
    throw "TODO: reconstruct 0x2c2c140";
}
// XP2 pending 0x21fe9c0
void GameCore::Definition::HeroClass::SetUnitType(const char * unitType) {
    /* XP2 assembly
    0x21fe9c0: push   r14
    0x21fe9c2: push   rbx
    0x21fe9c3: push   rax
    0x21fe9c4: mov    rbx,rsi
    0x21fe9c7: mov    r14,rdi
    0x21fe9ca: lea    rdi,[r14+0x40]
    0x21fe9ce: test   rbx,rbx
    0x21fe9d1: je     21fe9e5
    0x21fe9d3: mov    rsi,rbx
    0x21fe9d6: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21fe9db: mov    rdi,rbx
    0x21fe9de: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21fe9e3: jmp    21fe9ec
    0x21fe9e5: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21fe9ea: xor    eax,eax
    0x21fe9ec: mov    DWORD PTR [r14+0x20],eax
    0x21fe9f0: add    rsp,0x8
    0x21fe9f4: pop    rbx
    0x21fe9f5: pop    r14
    0x21fe9f7: ret
    */
    throw "TODO: reconstruct 0x21fe9c0";
}
// XP2 pending 0x269ed80
const GameCore::Definition::Era * GameCore::Definition::HeroClass::GetDiscoveryMinEraReference() const {
    /* XP2 assembly
    0x269ed80: mov    rax,QWORD PTR [rdi+0x88]
    0x269ed87: ret
    */
    throw "TODO: reconstruct 0x269ed80";
}
// XP2 pending 0x2296a90
void GameCore::Definition::HeroClass::SetDiscoveryMinEraReference(const GameCore::Definition::Era * discoveryMinEraReference) {
    /* XP2 assembly
    0x2296a90: mov    QWORD PTR [rdi+0x88],rsi
    0x2296a97: ret
    */
    throw "TODO: reconstruct 0x2296a90";
}
// XP2 pending 0x265a6a0
const GameCore::Definition::Unit * GameCore::Definition::HeroClass::GetUnitReference() const {
    /* XP2 assembly
    0x265a6a0: mov    rax,QWORD PTR [rdi+0x90]
    0x265a6a7: ret
    */
    throw "TODO: reconstruct 0x265a6a0";
}
// XP2 pending 0x2296ac0
void GameCore::Definition::HeroClass::SetUnitReference(const GameCore::Definition::Unit * unitReference) {
    /* XP2 assembly
    0x2296ac0: mov    QWORD PTR [rdi+0x90],rsi
    0x2296ac7: ret
    */
    throw "TODO: reconstruct 0x2296ac0";
}
// XP2 pending 0x231c9e0
void GameCore::Definition::HeroClass::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231c9e0: push   r14
    0x231c9e2: push   rbx
    0x231c9e3: push   rax
    0x231c9e4: mov    r14,rsi
    0x231c9e7: mov    rbx,rdi
    0x231c9ea: call   1ec2300 <GameCore::Definition::HeroClass::GetTypeName() const@plt>
    0x231c9ef: mov    rdi,rbx
    0x231c9f2: mov    rsi,r14
    0x231c9f5: mov    rdx,rax
    0x231c9f8: add    rsp,0x8
    0x231c9fc: pop    rbx
    0x231c9fd: pop    r14
    0x231c9ff: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    throw "TODO: reconstruct 0x231c9e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::HeroClassCollectionBuilder
// XP2 pending 0x21fea00
GameCore::Definition::HeroClass * GameCore::Definition::HeroClassCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21fea00: push   r14
    0x21fea02: push   rbx
    0x21fea03: push   rax
    0x21fea04: mov    rbx,rdi
    0x21fea07: mov    edi,0x98
    0x21fea0c: call   1e72570 <operator new(unsigned long)@plt>
    0x21fea11: mov    r14,rax
    0x21fea14: xorps  xmm0,xmm0
    0x21fea17: movaps XMMWORD PTR [r14+0x80],xmm0
    0x21fea1f: movaps XMMWORD PTR [r14+0x70],xmm0
    0x21fea24: movaps XMMWORD PTR [r14+0x60],xmm0
    0x21fea29: movaps XMMWORD PTR [r14+0x50],xmm0
    0x21fea2e: movaps XMMWORD PTR [r14+0x40],xmm0
    0x21fea33: movaps XMMWORD PTR [r14+0x30],xmm0
    0x21fea38: movaps XMMWORD PTR [r14+0x20],xmm0
    0x21fea3d: movaps XMMWORD PTR [r14+0x10],xmm0
    0x21fea42: movaps XMMWORD PTR [r14],xmm0
    0x21fea46: mov    QWORD PTR [r14+0x90],0x0
    0x21fea51: mov    rdi,r14
    0x21fea54: call   1e87b30 <GameCore::Definition::HeroClass::HeroClass()@plt>
    0x21fea59: mov    rax,QWORD PTR [rbx]
    0x21fea5c: xor    esi,esi
    0x21fea5e: mov    rdi,rbx
    0x21fea61: call   QWORD PTR [rax+0xf8]
    0x21fea67: mov    rdi,r14
    0x21fea6a: mov    esi,eax
    0x21fea6c: call   1f77390 <GameCore::Definition::HeroClass::SetDatabaseRowId(int)@plt>
    0x21fea71: mov    rax,QWORD PTR [rbx]
    0x21fea74: mov    esi,0x1
    0x21fea79: mov    rdi,rbx
    0x21fea7c: call   QWORD PTR [rax+0xd0]
    0x21fea82: cmp    eax,0x5
    0x21fea85: jne    21fea8e
    0x21fea87: xor    esi,esi
    0x21fea89: mov    rdi,r14
    0x21fea8c: jmp    21feaa5
    0x21fea8e: mov    rax,QWORD PTR [rbx]
    0x21fea91: mov    esi,0x1
    0x21fea96: mov    rdi,rbx
    0x21fea99: call   QWORD PTR [rax+0xe8]
    0x21fea9f: mov    rdi,r14
    0x21feaa2: mov    rsi,rax
    0x21feaa5: call   1ef31e0 <GameCore::Definition::HeroClass::SetArtifactGreatWorkType(char const*)@plt>
    0x21feaaa: mov    rax,QWORD PTR [rbx]
    0x21feaad: mov    esi,0x2
    0x21feab2: mov    rdi,rbx
    0x21feab5: call   QWORD PTR [rax+0xe8]
    0x21feabb: mov    rdi,r14
    0x21feabe: mov    rsi,rax
    0x21feac1: call   1e44bf0 <GameCore::Definition::HeroClass::SetCreationProjectType(char const*)@plt>
    0x21feac6: mov    rax,QWORD PTR [rbx]
    0x21feac9: mov    esi,0x3
    0x21feace: mov    rdi,rbx
    0x21fead1: call   QWORD PTR [rax+0xe8]
    0x21fead7: mov    rdi,r14
    0x21feada: mov    rsi,rax
    0x21feadd: call   1f4b040 <GameCore::Definition::HeroClass::SetDescription(char const*)@plt>
    0x21feae2: mov    rax,QWORD PTR [rbx]
    0x21feae5: mov    esi,0x4
    0x21feaea: mov    rdi,rbx
    0x21feaed: call   QWORD PTR [rax+0xd0]
    0x21feaf3: cmp    eax,0x5
    0x21feaf6: jne    21feaff
    0x21feaf8: xor    esi,esi
    0x21feafa: mov    rdi,r14
    0x21feafd: jmp    21feb16
    0x21feaff: mov    rax,QWORD PTR [rbx]
    0x21feb02: mov    esi,0x4
    0x21feb07: mov    rdi,rbx
    0x21feb0a: call   QWORD PTR [rax+0xe8]
    0x21feb10: mov    rdi,r14
    0x21feb13: mov    rsi,rax
    0x21feb16: call   1f00a50 <GameCore::Definition::HeroClass::SetDiscoveryMinEraType(char const*)@plt>
    0x21feb1b: mov    rax,QWORD PTR [rbx]
    0x21feb1e: mov    esi,0x5
    0x21feb23: mov    rdi,rbx
    0x21feb26: call   QWORD PTR [rax+0xd0]
    0x21feb2c: cmp    eax,0x5
    0x21feb2f: jne    21feb38
    0x21feb31: xor    esi,esi
    0x21feb33: mov    rdi,r14
    0x21feb36: jmp    21feb4f
    0x21feb38: mov    rax,QWORD PTR [rbx]
    0x21feb3b: mov    esi,0x5
    0x21feb40: mov    rdi,rbx
    0x21feb43: call   QWORD PTR [rax+0xe8]
    0x21feb49: mov    rdi,r14
    0x21feb4c: mov    rsi,rax
    0x21feb4f: call   1fa71d0 <GameCore::Definition::HeroClass::SetEpicGreatWorkType(char const*)@plt>
    0x21feb54: mov    rax,QWORD PTR [rbx]
    0x21feb57: mov    esi,0x6
    0x21feb5c: mov    rdi,rbx
    0x21feb5f: call   QWORD PTR [rax+0xe8]
    0x21feb65: mov    rdi,r14
    0x21feb68: mov    rsi,rax
    0x21feb6b: call   1f75d40 <GameCore::Definition::HeroClass::SetHeroClassType(char const*)@plt>
    0x21feb70: mov    rax,QWORD PTR [rbx]
    0x21feb73: mov    esi,0x7
    0x21feb78: mov    rdi,rbx
    0x21feb7b: call   QWORD PTR [rax+0xe8]
    0x21feb81: mov    rdi,r14
    0x21feb84: mov    rsi,rax
    0x21feb87: call   1f0f010 <GameCore::Definition::HeroClass::SetName(char const*)@plt>
    0x21feb8c: mov    rax,QWORD PTR [rbx]
    0x21feb8f: mov    esi,0x8
    0x21feb94: mov    rdi,rbx
    0x21feb97: call   QWORD PTR [rax+0xe8]
    0x21feb9d: mov    rdi,r14
    0x21feba0: mov    rsi,rax
    0x21feba3: call   1e39090 <GameCore::Definition::HeroClass::SetUnitType(char const*)@plt>
    0x21feba8: mov    rax,r14
    0x21febab: add    rsp,0x8
    0x21febaf: pop    rbx
    0x21febb0: pop    r14
    0x21febb2: ret
    0x21febb3: mov    rbx,rax
    0x21febb6: mov    rdi,r14
    0x21febb9: call   1e79f60 <operator delete(void*)@plt>
    0x21febbe: mov    rdi,rbx
    0x21febc1: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21fea00";
}
// XP2 pending 0x21febd0
const char * GameCore::Definition::HeroClassCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21febd0: lea    rax,[rip+0xc3df8b]        # 2e3cb62 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x6f42>
    0x21febd7: ret
    */
    throw "TODO: reconstruct 0x21febd0";
}
// XP2 pending 0x21febe0
const char * GameCore::Definition::HeroClassCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21febe0: lea    rax,[rip+0xc3df9c]        # 2e3cb83 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x6f63>
    0x21febe7: ret
    */
    throw "TODO: reconstruct 0x21febe0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::HeroClassDiscoveryMinEraReferencePropertyBuilder
// XP2 pending 0x2296a40
const char * GameCore::Definition::HeroClassDiscoveryMinEraReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2296a40: lea    rax,[rip+0xbb8098]        # 2e4eadf <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x18ebf>
    0x2296a47: ret
    */
    throw "TODO: reconstruct 0x2296a40";
}
// XP2 pending 0x2296a80
void GameCore::Definition::HeroClassDiscoveryMinEraReferencePropertyBuilder::AssignProperty(GameCore::Definition::HeroClass * heroClass, const GameCore::Definition::Era * discoveryMinEraReference) {
    /* XP2 assembly
    0x2296a80: jmp    1f6b250 <GameCore::Definition::HeroClass::SetDiscoveryMinEraReference(GameCore::Definition::Era const*)@plt>
    */
    throw "TODO: reconstruct 0x2296a80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::HeroClassUnitReferencePropertyBuilder
// XP2 pending 0x2296aa0
const char * GameCore::Definition::HeroClassUnitReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2296aa0: lea    rax,[rip+0xbb80cd]        # 2e4eb74 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x18f54>
    0x2296aa7: ret
    */
    throw "TODO: reconstruct 0x2296aa0";
}
// XP2 pending 0x2296ab0
void GameCore::Definition::HeroClassUnitReferencePropertyBuilder::AssignProperty(GameCore::Definition::HeroClass * heroClass, const GameCore::Definition::Unit * unitReference) {
    /* XP2 assembly
    0x2296ab0: jmp    1ed5e20 <GameCore::Definition::HeroClass::SetUnitReference(GameCore::Definition::Unit const*)@plt>
    */
    throw "TODO: reconstruct 0x2296ab0";
}
#endif // XP2 scaffold
