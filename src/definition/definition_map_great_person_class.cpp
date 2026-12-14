
#if 0 // XP2 scaffold
// GameCore::Definition::Map_GreatPersonClass
// XP2 pending 0x223e990
GameCore::Definition::Map_GreatPersonClass::Map_GreatPersonClass() {
    /* XP2 assembly
    0x223e990: push   r15
    0x223e992: push   r14
    0x223e994: push   rbx
    0x223e995: mov    rbx,rdi
    0x223e998: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x223e99d: mov    rax,QWORD PTR [rip+0x18cb7ec]        # 3b0a190 <vtable for GameCore::Definition::Map_GreatPersonClass+0xe41e8>
    0x223e9a4: add    rax,0x10
    0x223e9a8: mov    QWORD PTR [rbx],rax
    0x223e9ab: lea    rdi,[rbx+0x18]
    0x223e9af: call   1f3cd60 <GameCore::Optional<int>::Optional()@plt>
    0x223e9b4: lea    r14,[rbx+0x20]
    0x223e9b8: mov    rdi,r14
    0x223e9bb: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x223e9c0: lea    rdi,[rbx+0x28]
    0x223e9c4: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x223e9c9: pop    rbx
    0x223e9ca: pop    r14
    0x223e9cc: pop    r15
    0x223e9ce: ret
    0x223e9cf: mov    r15,rax
    0x223e9d2: mov    rdi,r14
    0x223e9d5: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x223e9da: jmp    223e9df
    0x223e9dc: mov    r15,rax
    0x223e9df: mov    rdi,rbx
    0x223e9e2: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x223e9e7: mov    rdi,r15
    0x223e9ea: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x223e990";
}
// XP2 pending 0x227de90
GameCore::Definition::Map_GreatPersonClass::~Map_GreatPersonClass() {
    /* XP2 assembly
    0x227de90: push   rbx
    0x227de91: mov    rbx,rdi
    0x227de94: mov    rax,QWORD PTR [rip+0x188c2f5]        # 3b0a190 <vtable for GameCore::Definition::Map_GreatPersonClass+0xe41e8>
    0x227de9b: add    rax,0x10
    0x227de9f: mov    QWORD PTR [rbx],rax
    0x227dea2: lea    rdi,[rbx+0x28]
    0x227dea6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227deab: lea    rdi,[rbx+0x20]
    0x227deaf: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227deb4: mov    rdi,rbx
    0x227deb7: pop    rbx
    0x227deb8: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x227de90";
}
// XP2 pending 0x227dec0
GameCore::Definition::Map_GreatPersonClass::~Map_GreatPersonClass() {
    /* XP2 assembly
    0x227dec0: push   rbx
    0x227dec1: mov    rbx,rdi
    0x227dec4: call   1f824b0 <GameCore::Definition::Map_GreatPersonClass::~Map_GreatPersonClass()@plt>
    0x227dec9: mov    rdi,rbx
    0x227decc: pop    rbx
    0x227decd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x227dec0";
}
// XP2 pending 0x2299950
int32 GameCore::Definition::Map_GreatPersonClass::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2299950: mov    eax,DWORD PTR [rdi+0x10]
    0x2299953: ret
    */
    throw "TODO: reconstruct 0x2299950";
}
// XP2 pending 0x223e9f0
void GameCore::Definition::Map_GreatPersonClass::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x223e9f0: mov    DWORD PTR [rdi+0x10],esi
    0x223e9f3: ret
    */
    throw "TODO: reconstruct 0x223e9f0";
}
// XP2 pending 0x22e4900
void GameCore::Definition::Map_GreatPersonClass::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22e4900: mov    DWORD PTR [rdi+0x14],esi
    0x22e4903: ret
    */
    throw "TODO: reconstruct 0x22e4900";
}
// XP2 pending 0x2202420
void GameCore::Definition::Map_GreatPersonClass::SetGreatPersonClassType(const char * greatPersonClassType) {
    /* XP2 assembly
    0x2202420: add    rdi,0x20
    0x2202424: test   rsi,rsi
    0x2202427: je     220242e
    0x2202429: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x220242e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x2202420";
}
// XP2 pending 0x2202440
void GameCore::Definition::Map_GreatPersonClass::SetMapSizeType(const char * mapSizeType) {
    /* XP2 assembly
    0x2202440: add    rdi,0x28
    0x2202444: test   rsi,rsi
    0x2202447: je     220244e
    0x2202449: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x220244e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x2202440";
}
// XP2 pending 0x223ea00
void GameCore::Definition::Map_GreatPersonClass::SetMaxWorldInstances(const GameCore::Optional<int> & maxWorldInstances) {
    /* XP2 assembly
    0x223ea00: add    rdi,0x18
    0x223ea04: jmp    1faccc0 <GameCore::Optional<int>::operator=(GameCore::Optional<int> const&)@plt>
    */
    throw "TODO: reconstruct 0x223ea00";
}
// XP2 pending 0x2299c70
void GameCore::Definition::Map_GreatPersonClass::SetGreatPersonClassReference(const GameCore::Definition::GreatPersonClass * greatPersonClassReference) {
    /* XP2 assembly
    0x2299c70: mov    QWORD PTR [rdi+0x30],rsi
    0x2299c74: ret
    */
    throw "TODO: reconstruct 0x2299c70";
}
// XP2 pending 0x2299cf0
void GameCore::Definition::Map_GreatPersonClass::SetMapSizeReference(const GameCore::Definition::Map * mapSizeReference) {
    /* XP2 assembly
    0x2299cf0: mov    QWORD PTR [rdi+0x38],rsi
    0x2299cf4: ret
    */
    throw "TODO: reconstruct 0x2299cf0";
}
// XP2 pending 0x231ce10
void GameCore::Definition::Map_GreatPersonClass::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231ce10: ret
    */
    throw "TODO: reconstruct 0x231ce10";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Map_GreatPersonClassCollectionBuilder
// XP2 pending 0x2202460
GameCore::Definition::Map_GreatPersonClass * GameCore::Definition::Map_GreatPersonClassCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2202460: push   r14
    0x2202462: push   rbx
    0x2202463: sub    rsp,0x18
    0x2202467: mov    rbx,rdi
    0x220246a: mov    edi,0x40
    0x220246f: call   1e72570 <operator new(unsigned long)@plt>
    0x2202474: mov    r14,rax
    0x2202477: xorps  xmm0,xmm0
    0x220247a: movaps XMMWORD PTR [r14+0x30],xmm0
    0x220247f: movaps XMMWORD PTR [r14+0x20],xmm0
    0x2202484: movaps XMMWORD PTR [r14+0x10],xmm0
    0x2202489: movaps XMMWORD PTR [r14],xmm0
    0x220248d: mov    rdi,r14
    0x2202490: call   1eff580 <GameCore::Definition::Map_GreatPersonClass::Map_GreatPersonClass()@plt>
    0x2202495: mov    rax,QWORD PTR [rbx]
    0x2202498: xor    esi,esi
    0x220249a: mov    rdi,rbx
    0x220249d: call   QWORD PTR [rax+0xf8]
    0x22024a3: mov    rdi,r14
    0x22024a6: mov    esi,eax
    0x22024a8: call   1f8d830 <GameCore::Definition::Map_GreatPersonClass::SetDatabaseRowId(int)@plt>
    0x22024ad: mov    rax,QWORD PTR [rbx]
    0x22024b0: mov    esi,0x1
    0x22024b5: mov    rdi,rbx
    0x22024b8: call   QWORD PTR [rax+0xe8]
    0x22024be: mov    rdi,r14
    0x22024c1: mov    rsi,rax
    0x22024c4: call   1f37120 <GameCore::Definition::Map_GreatPersonClass::SetGreatPersonClassType(char const*)@plt>
    0x22024c9: mov    rax,QWORD PTR [rbx]
    0x22024cc: mov    esi,0x2
    0x22024d1: mov    rdi,rbx
    0x22024d4: call   QWORD PTR [rax+0xe8]
    0x22024da: mov    rdi,r14
    0x22024dd: mov    rsi,rax
    0x22024e0: call   1e7a5a0 <GameCore::Definition::Map_GreatPersonClass::SetMapSizeType(char const*)@plt>
    0x22024e5: mov    rax,QWORD PTR [rbx]
    0x22024e8: mov    esi,0x3
    0x22024ed: mov    rdi,rbx
    0x22024f0: call   QWORD PTR [rax+0xd0]
    0x22024f6: cmp    eax,0x5
    0x22024f9: jne    2202518
    0x22024fb: mov    QWORD PTR [rsp+0x8],0x0
    0x2202504: lea    rbx,[rsp+0x10]
    0x2202509: lea    rsi,[rsp+0x8]
    0x220250e: mov    rdi,rbx
    0x2202511: call   1f3f760 <GameCore::Optional<int>::Optional(decltype(nullptr) const&)@plt>
    0x2202516: jmp    220253f
    0x2202518: mov    rax,QWORD PTR [rbx]
    0x220251b: mov    esi,0x3
    0x2202520: mov    rdi,rbx
    0x2202523: call   QWORD PTR [rax+0xf8]
    0x2202529: mov    DWORD PTR [rsp+0x8],eax
    0x220252d: lea    rbx,[rsp+0x10]
    0x2202532: lea    rsi,[rsp+0x8]
    0x2202537: mov    rdi,rbx
    0x220253a: call   1e6a160 <GameCore::Optional<int>::Optional(int const&)@plt>
    0x220253f: mov    rdi,r14
    0x2202542: mov    rsi,rbx
    0x2202545: call   1e52780 <GameCore::Definition::Map_GreatPersonClass::SetMaxWorldInstances(GameCore::Optional<int> const&)@plt>
    0x220254a: mov    rax,r14
    0x220254d: add    rsp,0x18
    0x2202551: pop    rbx
    0x2202552: pop    r14
    0x2202554: ret
    0x2202555: mov    rbx,rax
    0x2202558: mov    rdi,r14
    0x220255b: call   1e79f60 <operator delete(void*)@plt>
    0x2202560: mov    rdi,rbx
    0x2202563: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2202460";
}
// XP2 pending 0x2202570
const char * GameCore::Definition::Map_GreatPersonClassCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x2202570: lea    rax,[rip+0xc3b94e]        # 2e3dec5 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x82a5>
    0x2202577: ret
    */
    throw "TODO: reconstruct 0x2202570";
}
// XP2 pending 0x2202580
const char * GameCore::Definition::Map_GreatPersonClassCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x2202580: lea    rax,[rip+0xc3b96a]        # 2e3def1 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x82d1>
    0x2202587: ret
    */
    throw "TODO: reconstruct 0x2202580";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Map_GreatPersonClassGreatPersonClassReferencePropertyBuilder
// XP2 pending 0x2299c30
const char * GameCore::Definition::Map_GreatPersonClassGreatPersonClassReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2299c30: lea    rax,[rip+0xbb72d9]        # 2e50f10 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1b2f0>
    0x2299c37: ret
    */
    throw "TODO: reconstruct 0x2299c30";
}
// XP2 pending 0x2299c60
void GameCore::Definition::Map_GreatPersonClassGreatPersonClassReferencePropertyBuilder::AssignProperty(GameCore::Definition::Map_GreatPersonClass * map_GreatPersonClass, const GameCore::Definition::GreatPersonClass * greatPersonClassReference) {
    /* XP2 assembly
    0x2299c60: jmp    1eb4710 <GameCore::Definition::Map_GreatPersonClass::SetGreatPersonClassReference(GameCore::Definition::GreatPersonClass const*)@plt>
    */
    throw "TODO: reconstruct 0x2299c60";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Map_GreatPersonClassMapSizeReferencePropertyBuilder
// XP2 pending 0x2299c80
const char * GameCore::Definition::Map_GreatPersonClassMapSizeReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2299c80: lea    rax,[rip+0xbb7345]        # 2e50fcc <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1b3ac>
    0x2299c87: ret
    */
    throw "TODO: reconstruct 0x2299c80";
}
// XP2 pending 0x2299ce0
void GameCore::Definition::Map_GreatPersonClassMapSizeReferencePropertyBuilder::AssignProperty(GameCore::Definition::Map_GreatPersonClass * map_GreatPersonClass, const GameCore::Definition::Map * mapSizeReference) {
    /* XP2 assembly
    0x2299ce0: jmp    1e3b400 <GameCore::Definition::Map_GreatPersonClass::SetMapSizeReference(GameCore::Definition::Map const*)@plt>
    */
    throw "TODO: reconstruct 0x2299ce0";
}
#endif // XP2 scaffold
