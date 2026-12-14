
#if 0 // XP2 scaffold
// GameCore::Definition::Happiness
// XP2 pending 0x22397c0
GameCore::Definition::Happiness::Happiness() {
    /* XP2 assembly
    0x22397c0: push   r15
    0x22397c2: push   r14
    0x22397c4: push   rbx
    0x22397c5: mov    rbx,rdi
    0x22397c8: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x22397cd: mov    rax,QWORD PTR [rip+0x18d4b3c]        # 3b0e310 <vtable for GameCore::Definition::Happiness+0xe8a68>
    0x22397d4: add    rax,0x10
    0x22397d8: mov    QWORD PTR [rbx],rax
    0x22397db: lea    rdi,[rbx+0x20]
    0x22397df: call   1f3cd60 <GameCore::Optional<int>::Optional()@plt>
    0x22397e4: lea    rdi,[rbx+0x28]
    0x22397e8: call   1f3cd60 <GameCore::Optional<int>::Optional()@plt>
    0x22397ed: lea    rdi,[rbx+0x30]
    0x22397f1: call   1f2af20 <GameCore::Optional<float>::Optional()@plt>
    0x22397f6: lea    rdi,[rbx+0x38]
    0x22397fa: call   1f2af20 <GameCore::Optional<float>::Optional()@plt>
    0x22397ff: lea    r14,[rbx+0x40]
    0x2239803: mov    rdi,r14
    0x2239806: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x223980b: lea    rdi,[rbx+0x48]
    0x223980f: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2239814: pop    rbx
    0x2239815: pop    r14
    0x2239817: pop    r15
    0x2239819: ret
    0x223981a: mov    r15,rax
    0x223981d: mov    rdi,r14
    0x2239820: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2239825: jmp    223982a
    0x2239827: mov    r15,rax
    0x223982a: mov    rdi,rbx
    0x223982d: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2239832: mov    rdi,r15
    0x2239835: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x22397c0";
}
// XP2 pending 0x227d0f0
GameCore::Definition::Happiness::~Happiness() {
    /* XP2 assembly
    0x227d0f0: push   rbx
    0x227d0f1: mov    rbx,rdi
    0x227d0f4: mov    rax,QWORD PTR [rip+0x1891215]        # 3b0e310 <vtable for GameCore::Definition::Happiness+0xe8a68>
    0x227d0fb: add    rax,0x10
    0x227d0ff: mov    QWORD PTR [rbx],rax
    0x227d102: lea    rdi,[rbx+0x48]
    0x227d106: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227d10b: lea    rdi,[rbx+0x40]
    0x227d10f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227d114: mov    rdi,rbx
    0x227d117: pop    rbx
    0x227d118: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x227d0f0";
}
// XP2 pending 0x227d120
GameCore::Definition::Happiness::~Happiness() {
    /* XP2 assembly
    0x227d120: push   rbx
    0x227d121: mov    rbx,rdi
    0x227d124: call   1e1c190 <GameCore::Definition::Happiness::~Happiness()@plt>
    0x227d129: mov    rdi,rbx
    0x227d12c: pop    rbx
    0x227d12d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x227d120";
}
// XP2 pending 0x2239840
void GameCore::Definition::Happiness::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x2239840: mov    DWORD PTR [rdi+0x10],esi
    0x2239843: ret
    */
    throw "TODO: reconstruct 0x2239840";
}
// XP2 pending 0x22dba10
void GameCore::Definition::Happiness::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22dba10: mov    DWORD PTR [rdi+0x14],esi
    0x22dba13: ret
    */
    throw "TODO: reconstruct 0x22dba10";
}
// XP2 pending 0x2239850
void GameCore::Definition::Happiness::SetGrowthModifier(const GameCore::Optional<float> & growthModifier) {
    /* XP2 assembly
    0x2239850: add    rdi,0x30
    0x2239854: jmp    1f11640 <GameCore::Optional<float>::operator=(GameCore::Optional<float> const&)@plt>
    */
    throw "TODO: reconstruct 0x2239850";
}
// XP2 pending 0x2907630
const char * GameCore::Definition::Happiness::GetHappinessType() const {
    /* XP2 assembly
    0x2907630: add    rdi,0x40
    0x2907634: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x2907630";
}
// XP2 pending 0x21fe3b0
void GameCore::Definition::Happiness::SetHappinessType(const char * happinessType) {
    /* XP2 assembly
    0x21fe3b0: push   r14
    0x21fe3b2: push   rbx
    0x21fe3b3: push   rax
    0x21fe3b4: mov    rbx,rsi
    0x21fe3b7: mov    r14,rdi
    0x21fe3ba: lea    rdi,[r14+0x40]
    0x21fe3be: test   rbx,rbx
    0x21fe3c1: je     21fe3d5
    0x21fe3c3: mov    rsi,rbx
    0x21fe3c6: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21fe3cb: mov    rdi,rbx
    0x21fe3ce: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21fe3d3: jmp    21fe3dc
    0x21fe3d5: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21fe3da: xor    eax,eax
    0x21fe3dc: mov    DWORD PTR [r14+0x18],eax
    0x21fe3e0: add    rsp,0x8
    0x21fe3e4: pop    rbx
    0x21fe3e5: pop    r14
    0x21fe3e7: ret
    */
    throw "TODO: reconstruct 0x21fe3b0";
}
// XP2 pending 0x2239880
void GameCore::Definition::Happiness::SetMaximumAmenityScore(const GameCore::Optional<int> & maximumAmenityScore) {
    /* XP2 assembly
    0x2239880: add    rdi,0x20
    0x2239884: jmp    1faccc0 <GameCore::Optional<int>::operator=(GameCore::Optional<int> const&)@plt>
    */
    throw "TODO: reconstruct 0x2239880";
}
// XP2 pending 0x2239890
void GameCore::Definition::Happiness::SetMinimumAmenityScore(const GameCore::Optional<int> & minimumAmenityScore) {
    /* XP2 assembly
    0x2239890: add    rdi,0x28
    0x2239894: jmp    1faccc0 <GameCore::Optional<int>::operator=(GameCore::Optional<int> const&)@plt>
    */
    throw "TODO: reconstruct 0x2239890";
}
// XP2 pending 0x295d400
const char * GameCore::Definition::Happiness::GetName() const {
    /* XP2 assembly
    0x295d400: add    rdi,0x48
    0x295d404: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x295d400";
}
// XP2 pending 0x21fe3f0
void GameCore::Definition::Happiness::SetName(const char * name) {
    /* XP2 assembly
    0x21fe3f0: add    rdi,0x48
    0x21fe3f4: test   rsi,rsi
    0x21fe3f7: je     21fe3fe
    0x21fe3f9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21fe3fe: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x21fe3f0";
}
// XP2 pending 0x22398a0
void GameCore::Definition::Happiness::SetNonFoodYieldModifier(const GameCore::Optional<float> & nonFoodYieldModifier) {
    /* XP2 assembly
    0x22398a0: add    rdi,0x38
    0x22398a4: jmp    1f11640 <GameCore::Optional<float>::operator=(GameCore::Optional<float> const&)@plt>
    */
    throw "TODO: reconstruct 0x22398a0";
}
// XP2 pending 0x22398b0
void GameCore::Definition::Happiness::SetRebellionPoints(int32 rebellionPoints) {
    /* XP2 assembly
    0x22398b0: mov    DWORD PTR [rdi+0x1c],esi
    0x22398b3: ret
    */
    throw "TODO: reconstruct 0x22398b0";
}
// XP2 pending 0x231c940
void GameCore::Definition::Happiness::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231c940: push   r14
    0x231c942: push   rbx
    0x231c943: push   rax
    0x231c944: mov    r14,rsi
    0x231c947: mov    rbx,rdi
    0x231c94a: call   1e60fa0 <GameCore::Definition::Happiness::GetTypeName() const@plt>
    0x231c94f: mov    rdi,rbx
    0x231c952: mov    rsi,r14
    0x231c955: mov    rdx,rax
    0x231c958: add    rsp,0x8
    0x231c95c: pop    rbx
    0x231c95d: pop    r14
    0x231c95f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    throw "TODO: reconstruct 0x231c940";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::HappinessCollectionBuilder
// XP2 pending 0x21fe410
GameCore::Definition::Happiness * GameCore::Definition::HappinessCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21fe410: push   r15
    0x21fe412: push   r14
    0x21fe414: push   rbx
    0x21fe415: sub    rsp,0x10
    0x21fe419: mov    rbx,rdi
    0x21fe41c: mov    edi,0x50
    0x21fe421: call   1e72570 <operator new(unsigned long)@plt>
    0x21fe426: mov    r14,rax
    0x21fe429: xorps  xmm0,xmm0
    0x21fe42c: movaps XMMWORD PTR [r14+0x40],xmm0
    0x21fe431: movaps XMMWORD PTR [r14+0x30],xmm0
    0x21fe436: movaps XMMWORD PTR [r14+0x20],xmm0
    0x21fe43b: movaps XMMWORD PTR [r14+0x10],xmm0
    0x21fe440: movaps XMMWORD PTR [r14],xmm0
    0x21fe444: mov    rdi,r14
    0x21fe447: call   1ead9a0 <GameCore::Definition::Happiness::Happiness()@plt>
    0x21fe44c: mov    rax,QWORD PTR [rbx]
    0x21fe44f: xor    esi,esi
    0x21fe451: mov    rdi,rbx
    0x21fe454: call   QWORD PTR [rax+0xf8]
    0x21fe45a: mov    rdi,r14
    0x21fe45d: mov    esi,eax
    0x21fe45f: call   1efb2a0 <GameCore::Definition::Happiness::SetDatabaseRowId(int)@plt>
    0x21fe464: mov    rax,QWORD PTR [rbx]
    0x21fe467: mov    esi,0x1
    0x21fe46c: mov    rdi,rbx
    0x21fe46f: call   QWORD PTR [rax+0xd0]
    0x21fe475: cmp    eax,0x5
    0x21fe478: jne    21fe494
    0x21fe47a: mov    QWORD PTR [rsp],0x0
    0x21fe482: lea    r15,[rsp+0x8]
    0x21fe487: mov    rsi,rsp
    0x21fe48a: mov    rdi,r15
    0x21fe48d: call   1e33100 <GameCore::Optional<float>::Optional(decltype(nullptr) const&)@plt>
    0x21fe492: jmp    21fe4ba
    0x21fe494: mov    rax,QWORD PTR [rbx]
    0x21fe497: mov    esi,0x1
    0x21fe49c: mov    rdi,rbx
    0x21fe49f: call   QWORD PTR [rax+0x118]
    0x21fe4a5: movss  DWORD PTR [rsp],xmm0
    0x21fe4aa: lea    r15,[rsp+0x8]
    0x21fe4af: mov    rsi,rsp
    0x21fe4b2: mov    rdi,r15
    0x21fe4b5: call   1f04080 <GameCore::Optional<float>::Optional(float const&)@plt>
    0x21fe4ba: mov    rdi,r14
    0x21fe4bd: mov    rsi,r15
    0x21fe4c0: call   1e4a2f0 <GameCore::Definition::Happiness::SetGrowthModifier(GameCore::Optional<float> const&)@plt>
    0x21fe4c5: mov    rax,QWORD PTR [rbx]
    0x21fe4c8: mov    esi,0x2
    0x21fe4cd: mov    rdi,rbx
    0x21fe4d0: call   QWORD PTR [rax+0xe8]
    0x21fe4d6: mov    rdi,r14
    0x21fe4d9: mov    rsi,rax
    0x21fe4dc: call   1fa8fa0 <GameCore::Definition::Happiness::SetHappinessType(char const*)@plt>
    0x21fe4e1: mov    rax,QWORD PTR [rbx]
    0x21fe4e4: mov    esi,0x3
    0x21fe4e9: mov    rdi,rbx
    0x21fe4ec: call   QWORD PTR [rax+0xd0]
    0x21fe4f2: cmp    eax,0x5
    0x21fe4f5: jne    21fe511
    0x21fe4f7: mov    QWORD PTR [rsp],0x0
    0x21fe4ff: lea    r15,[rsp+0x8]
    0x21fe504: mov    rsi,rsp
    0x21fe507: mov    rdi,r15
    0x21fe50a: call   1f3f760 <GameCore::Optional<int>::Optional(decltype(nullptr) const&)@plt>
    0x21fe50f: jmp    21fe535
    0x21fe511: mov    rax,QWORD PTR [rbx]
    0x21fe514: mov    esi,0x3
    0x21fe519: mov    rdi,rbx
    0x21fe51c: call   QWORD PTR [rax+0xf8]
    0x21fe522: mov    DWORD PTR [rsp],eax
    0x21fe525: lea    r15,[rsp+0x8]
    0x21fe52a: mov    rsi,rsp
    0x21fe52d: mov    rdi,r15
    0x21fe530: call   1e6a160 <GameCore::Optional<int>::Optional(int const&)@plt>
    0x21fe535: mov    rdi,r14
    0x21fe538: mov    rsi,r15
    0x21fe53b: call   1e89150 <GameCore::Definition::Happiness::SetMaximumAmenityScore(GameCore::Optional<int> const&)@plt>
    0x21fe540: mov    rax,QWORD PTR [rbx]
    0x21fe543: mov    esi,0x4
    0x21fe548: mov    rdi,rbx
    0x21fe54b: call   QWORD PTR [rax+0xd0]
    0x21fe551: cmp    eax,0x5
    0x21fe554: jne    21fe570
    0x21fe556: mov    QWORD PTR [rsp],0x0
    0x21fe55e: lea    r15,[rsp+0x8]
    0x21fe563: mov    rsi,rsp
    0x21fe566: mov    rdi,r15
    0x21fe569: call   1f3f760 <GameCore::Optional<int>::Optional(decltype(nullptr) const&)@plt>
    0x21fe56e: jmp    21fe594
    0x21fe570: mov    rax,QWORD PTR [rbx]
    0x21fe573: mov    esi,0x4
    0x21fe578: mov    rdi,rbx
    0x21fe57b: call   QWORD PTR [rax+0xf8]
    0x21fe581: mov    DWORD PTR [rsp],eax
    0x21fe584: lea    r15,[rsp+0x8]
    0x21fe589: mov    rsi,rsp
    0x21fe58c: mov    rdi,r15
    0x21fe58f: call   1e6a160 <GameCore::Optional<int>::Optional(int const&)@plt>
    0x21fe594: mov    rdi,r14
    0x21fe597: mov    rsi,r15
    0x21fe59a: call   1ece6d0 <GameCore::Definition::Happiness::SetMinimumAmenityScore(GameCore::Optional<int> const&)@plt>
    0x21fe59f: mov    rax,QWORD PTR [rbx]
    0x21fe5a2: mov    esi,0x5
    0x21fe5a7: mov    rdi,rbx
    0x21fe5aa: call   QWORD PTR [rax+0xe8]
    0x21fe5b0: mov    rdi,r14
    0x21fe5b3: mov    rsi,rax
    0x21fe5b6: call   1f3b510 <GameCore::Definition::Happiness::SetName(char const*)@plt>
    0x21fe5bb: mov    rax,QWORD PTR [rbx]
    0x21fe5be: mov    esi,0x6
    0x21fe5c3: mov    rdi,rbx
    0x21fe5c6: call   QWORD PTR [rax+0xd0]
    0x21fe5cc: cmp    eax,0x5
    0x21fe5cf: jne    21fe5eb
    0x21fe5d1: mov    QWORD PTR [rsp],0x0
    0x21fe5d9: lea    r15,[rsp+0x8]
    0x21fe5de: mov    rsi,rsp
    0x21fe5e1: mov    rdi,r15
    0x21fe5e4: call   1e33100 <GameCore::Optional<float>::Optional(decltype(nullptr) const&)@plt>
    0x21fe5e9: jmp    21fe611
    0x21fe5eb: mov    rax,QWORD PTR [rbx]
    0x21fe5ee: mov    esi,0x6
    0x21fe5f3: mov    rdi,rbx
    0x21fe5f6: call   QWORD PTR [rax+0x118]
    0x21fe5fc: movss  DWORD PTR [rsp],xmm0
    0x21fe601: lea    r15,[rsp+0x8]
    0x21fe606: mov    rsi,rsp
    0x21fe609: mov    rdi,r15
    0x21fe60c: call   1f04080 <GameCore::Optional<float>::Optional(float const&)@plt>
    0x21fe611: mov    rdi,r14
    0x21fe614: mov    rsi,r15
    0x21fe617: call   1edf8c0 <GameCore::Definition::Happiness::SetNonFoodYieldModifier(GameCore::Optional<float> const&)@plt>
    0x21fe61c: mov    rax,QWORD PTR [rbx]
    0x21fe61f: mov    esi,0x7
    0x21fe624: mov    rdi,rbx
    0x21fe627: call   QWORD PTR [rax+0xf8]
    0x21fe62d: mov    rdi,r14
    0x21fe630: mov    esi,eax
    0x21fe632: call   1eea570 <GameCore::Definition::Happiness::SetRebellionPoints(int)@plt>
    0x21fe637: mov    rax,r14
    0x21fe63a: add    rsp,0x10
    0x21fe63e: pop    rbx
    0x21fe63f: pop    r14
    0x21fe641: pop    r15
    0x21fe643: ret
    0x21fe644: mov    rbx,rax
    0x21fe647: mov    rdi,r14
    0x21fe64a: call   1e79f60 <operator delete(void*)@plt>
    0x21fe64f: mov    rdi,rbx
    0x21fe652: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21fe410";
}
// XP2 pending 0x21fe660
const char * GameCore::Definition::HappinessCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21fe660: lea    rax,[rip+0xc3e3bb]        # 2e3ca22 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x6e02>
    0x21fe667: ret
    */
    throw "TODO: reconstruct 0x21fe660";
}
// XP2 pending 0x21fe670
const char * GameCore::Definition::HappinessCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21fe670: lea    rax,[rip+0xc3e3cc]        # 2e3ca43 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x6e23>
    0x21fe677: ret
    */
    throw "TODO: reconstruct 0x21fe670";
}
#endif // XP2 scaffold
