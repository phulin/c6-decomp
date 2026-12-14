
#if 0 // XP2 scaffold
// GameCore::Definition::CityName
// XP2 pending 0x2228470
GameCore::Definition::CityName::CityName() {
    /* XP2 assembly
    0x2228470: push   r15
    0x2228472: push   r14
    0x2228474: push   r13
    0x2228476: push   r12
    0x2228478: push   rbx
    0x2228479: mov    rbx,rdi
    0x222847c: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2228481: mov    rax,QWORD PTR [rip+0x18e25d8]        # 3b0aa60 <vtable for GameCore::Definition::CityName+0xe6af8>
    0x2228488: add    rax,0x10
    0x222848c: mov    QWORD PTR [rbx],rax
    0x222848f: lea    rdi,[rbx+0x1c]
    0x2228493: call   1f3cd60 <GameCore::Optional<int>::Optional()@plt>
    0x2228498: lea    r14,[rbx+0x28]
    0x222849c: mov    rdi,r14
    0x222849f: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x22284a4: lea    r15,[rbx+0x30]
    0x22284a8: mov    rdi,r15
    0x22284ab: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x22284b0: lea    r13,[rbx+0x40]
    0x22284b4: mov    rdi,r13
    0x22284b7: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x22284bc: lea    rdi,[rbx+0x50]
    0x22284c0: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x22284c5: pop    rbx
    0x22284c6: pop    r12
    0x22284c8: pop    r13
    0x22284ca: pop    r14
    0x22284cc: pop    r15
    0x22284ce: ret
    0x22284cf: mov    r12,rax
    0x22284d2: mov    rdi,r13
    0x22284d5: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22284da: jmp    22284df
    0x22284dc: mov    r12,rax
    0x22284df: mov    rdi,r15
    0x22284e2: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22284e7: jmp    22284ec
    0x22284e9: mov    r12,rax
    0x22284ec: mov    rdi,r14
    0x22284ef: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22284f4: jmp    22284f9
    0x22284f6: mov    r12,rax
    0x22284f9: mov    rdi,rbx
    0x22284fc: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2228501: mov    rdi,r12
    0x2228504: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2228470";
}
// XP2 pending 0x2279910
GameCore::Definition::CityName::~CityName() {
    /* XP2 assembly
    0x2279910: push   rbx
    0x2279911: mov    rbx,rdi
    0x2279914: mov    rax,QWORD PTR [rip+0x1891145]        # 3b0aa60 <vtable for GameCore::Definition::CityName+0xe6af8>
    0x227991b: add    rax,0x10
    0x227991f: mov    QWORD PTR [rbx],rax
    0x2279922: lea    rdi,[rbx+0x50]
    0x2279926: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227992b: lea    rdi,[rbx+0x40]
    0x227992f: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2279934: lea    rdi,[rbx+0x30]
    0x2279938: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227993d: lea    rdi,[rbx+0x28]
    0x2279941: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2279946: mov    rdi,rbx
    0x2279949: pop    rbx
    0x227994a: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x2279910";
}
// XP2 pending 0x2279950
GameCore::Definition::CityName::~CityName() {
    /* XP2 assembly
    0x2279950: push   rbx
    0x2279951: mov    rbx,rdi
    0x2279954: call   1e59ca0 <GameCore::Definition::CityName::~CityName()@plt>
    0x2279959: mov    rdi,rbx
    0x227995c: pop    rbx
    0x227995d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2279950";
}
// XP2 pending 0x2289b20
int32 GameCore::Definition::CityName::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2289b20: mov    eax,DWORD PTR [rdi+0x10]
    0x2289b23: ret
    */
    throw "TODO: reconstruct 0x2289b20";
}
// XP2 pending 0x2228510
void GameCore::Definition::CityName::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x2228510: mov    DWORD PTR [rdi+0x10],esi
    0x2228513: ret
    */
    throw "TODO: reconstruct 0x2228510";
}
// XP2 pending 0x22b5ba0
void GameCore::Definition::CityName::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22b5ba0: mov    DWORD PTR [rdi+0x14],esi
    0x22b5ba3: ret
    */
    throw "TODO: reconstruct 0x22b5ba0";
}
// XP2 pending 0x21eee20
void GameCore::Definition::CityName::SetCityName(const char * cityName) {
    /* XP2 assembly
    0x21eee20: add    rdi,0x28
    0x21eee24: test   rsi,rsi
    0x21eee27: je     21eee2e
    0x21eee29: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21eee2e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x21eee20";
}
// XP2 pending 0x21eee40
void GameCore::Definition::CityName::SetCivilizationType(const char * civilizationType) {
    /* XP2 assembly
    0x21eee40: push   r14
    0x21eee42: push   rbx
    0x21eee43: push   rax
    0x21eee44: mov    rbx,rdi
    0x21eee47: test   rsi,rsi
    0x21eee4a: je     21eee76
    0x21eee4c: mov    r14,rsp
    0x21eee4f: mov    rdi,r14
    0x21eee52: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21eee57: add    rbx,0x30
    0x21eee5b: mov    rdi,rbx
    0x21eee5e: mov    rsi,r14
    0x21eee61: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21eee66: mov    rdi,rsp
    0x21eee69: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21eee6e: add    rsp,0x8
    0x21eee72: pop    rbx
    0x21eee73: pop    r14
    0x21eee75: ret
    0x21eee76: add    rbx,0x30
    0x21eee7a: mov    rdi,rbx
    0x21eee7d: add    rsp,0x8
    0x21eee81: pop    rbx
    0x21eee82: pop    r14
    0x21eee84: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21eee89: mov    rbx,rax
    0x21eee8c: mov    rdi,rsp
    0x21eee8f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21eee94: mov    rdi,rbx
    0x21eee97: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21eee40";
}
// XP2 pending 0x21eeea0
void GameCore::Definition::CityName::SetContinentType(const char * continentType) {
    /* XP2 assembly
    0x21eeea0: push   r14
    0x21eeea2: push   rbx
    0x21eeea3: push   rax
    0x21eeea4: mov    rbx,rdi
    0x21eeea7: test   rsi,rsi
    0x21eeeaa: je     21eeed6
    0x21eeeac: mov    r14,rsp
    0x21eeeaf: mov    rdi,r14
    0x21eeeb2: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21eeeb7: add    rbx,0x40
    0x21eeebb: mov    rdi,rbx
    0x21eeebe: mov    rsi,r14
    0x21eeec1: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21eeec6: mov    rdi,rsp
    0x21eeec9: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21eeece: add    rsp,0x8
    0x21eeed2: pop    rbx
    0x21eeed3: pop    r14
    0x21eeed5: ret
    0x21eeed6: add    rbx,0x40
    0x21eeeda: mov    rdi,rbx
    0x21eeedd: add    rsp,0x8
    0x21eeee1: pop    rbx
    0x21eeee2: pop    r14
    0x21eeee4: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21eeee9: mov    rbx,rax
    0x21eeeec: mov    rdi,rsp
    0x21eeeef: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21eeef4: mov    rdi,rbx
    0x21eeef7: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21eeea0";
}
// XP2 pending 0x2228520
void GameCore::Definition::CityName::SetID(const GameCore::Optional<int> & iD) {
    /* XP2 assembly
    0x2228520: add    rdi,0x1c
    0x2228524: jmp    1faccc0 <GameCore::Optional<int>::operator=(GameCore::Optional<int> const&)@plt>
    */
    throw "TODO: reconstruct 0x2228520";
}
// XP2 pending 0x21eef00
void GameCore::Definition::CityName::SetLeaderType(const char * leaderType) {
    /* XP2 assembly
    0x21eef00: push   r14
    0x21eef02: push   rbx
    0x21eef03: push   rax
    0x21eef04: mov    rbx,rdi
    0x21eef07: test   rsi,rsi
    0x21eef0a: je     21eef36
    0x21eef0c: mov    r14,rsp
    0x21eef0f: mov    rdi,r14
    0x21eef12: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21eef17: add    rbx,0x50
    0x21eef1b: mov    rdi,rbx
    0x21eef1e: mov    rsi,r14
    0x21eef21: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21eef26: mov    rdi,rsp
    0x21eef29: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21eef2e: add    rsp,0x8
    0x21eef32: pop    rbx
    0x21eef33: pop    r14
    0x21eef35: ret
    0x21eef36: add    rbx,0x50
    0x21eef3a: mov    rdi,rbx
    0x21eef3d: add    rsp,0x8
    0x21eef41: pop    rbx
    0x21eef42: pop    r14
    0x21eef44: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21eef49: mov    rbx,rax
    0x21eef4c: mov    rdi,rsp
    0x21eef4f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21eef54: mov    rdi,rbx
    0x21eef57: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21eef00";
}
// XP2 pending 0x2228530
void GameCore::Definition::CityName::SetSortIndex(int32 sortIndex) {
    /* XP2 assembly
    0x2228530: mov    DWORD PTR [rdi+0x18],esi
    0x2228533: ret
    */
    throw "TODO: reconstruct 0x2228530";
}
// XP2 pending 0x231b260
void GameCore::Definition::CityName::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231b260: ret
    */
    throw "TODO: reconstruct 0x231b260";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CityNameCollectionBuilder
// XP2 pending 0x21eef60
GameCore::Definition::CityName * GameCore::Definition::CityNameCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21eef60: push   r15
    0x21eef62: push   r14
    0x21eef64: push   rbx
    0x21eef65: sub    rsp,0x10
    0x21eef69: mov    rbx,rdi
    0x21eef6c: mov    edi,0x60
    0x21eef71: call   1e72570 <operator new(unsigned long)@plt>
    0x21eef76: mov    r14,rax
    0x21eef79: xorps  xmm0,xmm0
    0x21eef7c: movaps XMMWORD PTR [r14+0x50],xmm0
    0x21eef81: movaps XMMWORD PTR [r14+0x40],xmm0
    0x21eef86: movaps XMMWORD PTR [r14+0x30],xmm0
    0x21eef8b: movaps XMMWORD PTR [r14+0x20],xmm0
    0x21eef90: movaps XMMWORD PTR [r14+0x10],xmm0
    0x21eef95: movaps XMMWORD PTR [r14],xmm0
    0x21eef99: mov    rdi,r14
    0x21eef9c: call   1e747f0 <GameCore::Definition::CityName::CityName()@plt>
    0x21eefa1: mov    rax,QWORD PTR [rbx]
    0x21eefa4: xor    esi,esi
    0x21eefa6: mov    rdi,rbx
    0x21eefa9: call   QWORD PTR [rax+0xf8]
    0x21eefaf: mov    rdi,r14
    0x21eefb2: mov    esi,eax
    0x21eefb4: call   1f98e80 <GameCore::Definition::CityName::SetDatabaseRowId(int)@plt>
    0x21eefb9: mov    rax,QWORD PTR [rbx]
    0x21eefbc: mov    esi,0x1
    0x21eefc1: mov    rdi,rbx
    0x21eefc4: call   QWORD PTR [rax+0xe8]
    0x21eefca: mov    rdi,r14
    0x21eefcd: mov    rsi,rax
    0x21eefd0: call   1f00f10 <GameCore::Definition::CityName::SetCityName(char const*)@plt>
    0x21eefd5: mov    rax,QWORD PTR [rbx]
    0x21eefd8: mov    esi,0x2
    0x21eefdd: mov    rdi,rbx
    0x21eefe0: call   QWORD PTR [rax+0xd0]
    0x21eefe6: cmp    eax,0x5
    0x21eefe9: jne    21eeff2
    0x21eefeb: xor    esi,esi
    0x21eefed: mov    rdi,r14
    0x21eeff0: jmp    21ef009
    0x21eeff2: mov    rax,QWORD PTR [rbx]
    0x21eeff5: mov    esi,0x2
    0x21eeffa: mov    rdi,rbx
    0x21eeffd: call   QWORD PTR [rax+0xe8]
    0x21ef003: mov    rdi,r14
    0x21ef006: mov    rsi,rax
    0x21ef009: call   1e532c0 <GameCore::Definition::CityName::SetCivilizationType(char const*)@plt>
    0x21ef00e: mov    rax,QWORD PTR [rbx]
    0x21ef011: mov    esi,0x3
    0x21ef016: mov    rdi,rbx
    0x21ef019: call   QWORD PTR [rax+0xd0]
    0x21ef01f: cmp    eax,0x5
    0x21ef022: jne    21ef02b
    0x21ef024: xor    esi,esi
    0x21ef026: mov    rdi,r14
    0x21ef029: jmp    21ef042
    0x21ef02b: mov    rax,QWORD PTR [rbx]
    0x21ef02e: mov    esi,0x3
    0x21ef033: mov    rdi,rbx
    0x21ef036: call   QWORD PTR [rax+0xe8]
    0x21ef03c: mov    rdi,r14
    0x21ef03f: mov    rsi,rax
    0x21ef042: call   1dff7b0 <GameCore::Definition::CityName::SetContinentType(char const*)@plt>
    0x21ef047: mov    rax,QWORD PTR [rbx]
    0x21ef04a: mov    esi,0x4
    0x21ef04f: mov    rdi,rbx
    0x21ef052: call   QWORD PTR [rax+0xd0]
    0x21ef058: cmp    eax,0x5
    0x21ef05b: jne    21ef077
    0x21ef05d: mov    QWORD PTR [rsp],0x0
    0x21ef065: lea    r15,[rsp+0x8]
    0x21ef06a: mov    rsi,rsp
    0x21ef06d: mov    rdi,r15
    0x21ef070: call   1f3f760 <GameCore::Optional<int>::Optional(decltype(nullptr) const&)@plt>
    0x21ef075: jmp    21ef09b
    0x21ef077: mov    rax,QWORD PTR [rbx]
    0x21ef07a: mov    esi,0x4
    0x21ef07f: mov    rdi,rbx
    0x21ef082: call   QWORD PTR [rax+0xf8]
    0x21ef088: mov    DWORD PTR [rsp],eax
    0x21ef08b: lea    r15,[rsp+0x8]
    0x21ef090: mov    rsi,rsp
    0x21ef093: mov    rdi,r15
    0x21ef096: call   1e6a160 <GameCore::Optional<int>::Optional(int const&)@plt>
    0x21ef09b: mov    rdi,r14
    0x21ef09e: mov    rsi,r15
    0x21ef0a1: call   1e89880 <GameCore::Definition::CityName::SetID(GameCore::Optional<int> const&)@plt>
    0x21ef0a6: mov    rax,QWORD PTR [rbx]
    0x21ef0a9: mov    esi,0x5
    0x21ef0ae: mov    rdi,rbx
    0x21ef0b1: call   QWORD PTR [rax+0xd0]
    0x21ef0b7: cmp    eax,0x5
    0x21ef0ba: jne    21ef0c3
    0x21ef0bc: xor    esi,esi
    0x21ef0be: mov    rdi,r14
    0x21ef0c1: jmp    21ef0da
    0x21ef0c3: mov    rax,QWORD PTR [rbx]
    0x21ef0c6: mov    esi,0x5
    0x21ef0cb: mov    rdi,rbx
    0x21ef0ce: call   QWORD PTR [rax+0xe8]
    0x21ef0d4: mov    rdi,r14
    0x21ef0d7: mov    rsi,rax
    0x21ef0da: call   1eea070 <GameCore::Definition::CityName::SetLeaderType(char const*)@plt>
    0x21ef0df: mov    rax,QWORD PTR [rbx]
    0x21ef0e2: mov    esi,0x6
    0x21ef0e7: mov    rdi,rbx
    0x21ef0ea: call   QWORD PTR [rax+0xf8]
    0x21ef0f0: mov    rdi,r14
    0x21ef0f3: mov    esi,eax
    0x21ef0f5: call   1e2c5f0 <GameCore::Definition::CityName::SetSortIndex(int)@plt>
    0x21ef0fa: mov    rax,r14
    0x21ef0fd: add    rsp,0x10
    0x21ef101: pop    rbx
    0x21ef102: pop    r14
    0x21ef104: pop    r15
    0x21ef106: ret
    0x21ef107: mov    rbx,rax
    0x21ef10a: mov    rdi,r14
    0x21ef10d: call   1e79f60 <operator delete(void*)@plt>
    0x21ef112: mov    rdi,rbx
    0x21ef115: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21eef60";
}
// XP2 pending 0x21ef120
const char * GameCore::Definition::CityNameCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21ef120: lea    rax,[rip+0xc48cca]        # 2e37df1 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x21d1>
    0x21ef127: ret
    */
    throw "TODO: reconstruct 0x21ef120";
}
// XP2 pending 0x21ef130
const char * GameCore::Definition::CityNameCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21ef130: lea    rax,[rip+0xc48cd9]        # 2e37e10 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x21f0>
    0x21ef137: ret
    */
    throw "TODO: reconstruct 0x21ef130";
}
#endif // XP2 scaffold
