
#if 0 // XP2 scaffold
// GameCore::Definition::UnitAiInfo
// XP2 pending 0x2275480
GameCore::Definition::UnitAiInfo::UnitAiInfo() {
    /* XP2 assembly
    0x2275480: push   r15
    0x2275482: push   r14
    0x2275484: push   rbx
    0x2275485: mov    rbx,rdi
    0x2275488: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x227548d: mov    rax,QWORD PTR [rip+0x18a44b4]        # 3b19948 <vtable for GameCore::Definition::UnitAiInfo+0xf1aa0>
    0x2275494: add    rax,0x10
    0x2275498: mov    QWORD PTR [rbx],rax
    0x227549b: lea    r14,[rbx+0x20]
    0x227549f: mov    rdi,r14
    0x22754a2: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x22754a7: lea    rdi,[rbx+0x28]
    0x22754ab: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x22754b0: pop    rbx
    0x22754b1: pop    r14
    0x22754b3: pop    r15
    0x22754b5: ret
    0x22754b6: mov    r15,rax
    0x22754b9: mov    rdi,r14
    0x22754bc: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22754c1: jmp    22754c6
    0x22754c3: mov    r15,rax
    0x22754c6: mov    rdi,rbx
    0x22754c9: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x22754ce: mov    rdi,r15
    0x22754d1: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2275480";
}
// XP2 pending 0x2281530
GameCore::Definition::UnitAiInfo::~UnitAiInfo() {
    /* XP2 assembly
    0x2281530: push   rbx
    0x2281531: mov    rbx,rdi
    0x2281534: mov    rax,QWORD PTR [rip+0x189840d]        # 3b19948 <vtable for GameCore::Definition::UnitAiInfo+0xf1aa0>
    0x228153b: add    rax,0x10
    0x228153f: mov    QWORD PTR [rbx],rax
    0x2281542: lea    rdi,[rbx+0x28]
    0x2281546: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x228154b: lea    rdi,[rbx+0x20]
    0x228154f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2281554: mov    rdi,rbx
    0x2281557: pop    rbx
    0x2281558: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x2281530";
}
// XP2 pending 0x2281560
GameCore::Definition::UnitAiInfo::~UnitAiInfo() {
    /* XP2 assembly
    0x2281560: push   rbx
    0x2281561: mov    rbx,rdi
    0x2281564: call   1e87560 <GameCore::Definition::UnitAiInfo::~UnitAiInfo()@plt>
    0x2281569: mov    rdi,rbx
    0x228156c: pop    rbx
    0x228156d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2281560";
}
// XP2 pending 0x2323900
int32 GameCore::Definition::UnitAiInfo::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2323900: mov    eax,DWORD PTR [rdi+0x10]
    0x2323903: ret
    */
    throw "TODO: reconstruct 0x2323900";
}
// XP2 pending 0x22754e0
void GameCore::Definition::UnitAiInfo::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x22754e0: mov    DWORD PTR [rdi+0x10],esi
    0x22754e3: ret
    */
    throw "TODO: reconstruct 0x22754e0";
}
// XP2 pending 0x2312870
void GameCore::Definition::UnitAiInfo::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x2312870: mov    DWORD PTR [rdi+0x14],esi
    0x2312873: ret
    */
    throw "TODO: reconstruct 0x2312870";
}
// XP2 pending 0x216a5e0
uint32 GameCore::Definition::UnitAiInfo::GetAiTypeHash() const {
    /* XP2 assembly
    0x216a5e0: mov    eax,DWORD PTR [rdi+0x18]
    0x216a5e3: ret
    */
    throw "TODO: reconstruct 0x216a5e0";
}
// XP2 pending 0x221c520
void GameCore::Definition::UnitAiInfo::SetAiType(const char * aiType) {
    /* XP2 assembly
    0x221c520: push   r14
    0x221c522: push   rbx
    0x221c523: push   rax
    0x221c524: mov    rbx,rsi
    0x221c527: mov    r14,rdi
    0x221c52a: lea    rdi,[r14+0x20]
    0x221c52e: test   rbx,rbx
    0x221c531: je     221c545
    0x221c533: mov    rsi,rbx
    0x221c536: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221c53b: mov    rdi,rbx
    0x221c53e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x221c543: jmp    221c54c
    0x221c545: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x221c54a: xor    eax,eax
    0x221c54c: mov    DWORD PTR [r14+0x18],eax
    0x221c550: add    rsp,0x8
    0x221c554: pop    rbx
    0x221c555: pop    r14
    0x221c557: ret
    */
    throw "TODO: reconstruct 0x221c520";
}
// XP2 pending 0x2702be0
const char * GameCore::Definition::UnitAiInfo::GetUnitType() const {
    /* XP2 assembly
    0x2702be0: add    rdi,0x28
    0x2702be4: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x2702be0";
}
// XP2 pending 0x221c560
void GameCore::Definition::UnitAiInfo::SetUnitType(const char * unitType) {
    /* XP2 assembly
    0x221c560: add    rdi,0x28
    0x221c564: test   rsi,rsi
    0x221c567: je     221c56e
    0x221c569: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221c56e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x221c560";
}
// XP2 pending 0x21c0ff0
const GameCore::Definition::UnitAiType * GameCore::Definition::UnitAiInfo::GetUnitAiTypeReference() const {
    /* XP2 assembly
    0x21c0ff0: mov    rax,QWORD PTR [rdi+0x30]
    0x21c0ff4: ret
    */
    throw "TODO: reconstruct 0x21c0ff0";
}
// XP2 pending 0x2324da0
void GameCore::Definition::UnitAiInfo::SetUnitAiTypeReference(const GameCore::Definition::UnitAiType * unitAiTypeReference) {
    /* XP2 assembly
    0x2324da0: mov    QWORD PTR [rdi+0x30],rsi
    0x2324da4: ret
    */
    throw "TODO: reconstruct 0x2324da0";
}
// XP2 pending 0x231eef0
void GameCore::Definition::UnitAiInfo::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231eef0: ret
    */
    throw "TODO: reconstruct 0x231eef0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::UnitAiInfoCollectionBuilder
// XP2 pending 0x221c580
GameCore::Definition::UnitAiInfo * GameCore::Definition::UnitAiInfoCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x221c580: push   r14
    0x221c582: push   rbx
    0x221c583: push   rax
    0x221c584: mov    r14,rdi
    0x221c587: mov    edi,0x38
    0x221c58c: call   1e72570 <operator new(unsigned long)@plt>
    0x221c591: mov    rbx,rax
    0x221c594: xorps  xmm0,xmm0
    0x221c597: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x221c59b: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x221c59f: movaps XMMWORD PTR [rbx],xmm0
    0x221c5a2: mov    QWORD PTR [rbx+0x30],0x0
    0x221c5aa: mov    rdi,rbx
    0x221c5ad: call   1f93400 <GameCore::Definition::UnitAiInfo::UnitAiInfo()@plt>
    0x221c5b2: mov    rax,QWORD PTR [r14]
    0x221c5b5: xor    esi,esi
    0x221c5b7: mov    rdi,r14
    0x221c5ba: call   QWORD PTR [rax+0xf8]
    0x221c5c0: mov    rdi,rbx
    0x221c5c3: mov    esi,eax
    0x221c5c5: call   1ee7320 <GameCore::Definition::UnitAiInfo::SetDatabaseRowId(int)@plt>
    0x221c5ca: mov    rax,QWORD PTR [r14]
    0x221c5cd: mov    esi,0x1
    0x221c5d2: mov    rdi,r14
    0x221c5d5: call   QWORD PTR [rax+0xe8]
    0x221c5db: mov    rdi,rbx
    0x221c5de: mov    rsi,rax
    0x221c5e1: call   1e9f110 <GameCore::Definition::UnitAiInfo::SetAiType(char const*)@plt>
    0x221c5e6: mov    rax,QWORD PTR [r14]
    0x221c5e9: mov    esi,0x2
    0x221c5ee: mov    rdi,r14
    0x221c5f1: call   QWORD PTR [rax+0xe8]
    0x221c5f7: mov    rdi,rbx
    0x221c5fa: mov    rsi,rax
    0x221c5fd: call   1f364b0 <GameCore::Definition::UnitAiInfo::SetUnitType(char const*)@plt>
    0x221c602: mov    rax,rbx
    0x221c605: add    rsp,0x8
    0x221c609: pop    rbx
    0x221c60a: pop    r14
    0x221c60c: ret
    0x221c60d: mov    r14,rax
    0x221c610: mov    rdi,rbx
    0x221c613: call   1e79f60 <operator delete(void*)@plt>
    0x221c618: mov    rdi,r14
    0x221c61b: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x221c580";
}
// XP2 pending 0x221c620
const char * GameCore::Definition::UnitAiInfoCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x221c620: lea    rax,[rip+0xc26704]        # 2e42d2b <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xd10b>
    0x221c627: ret
    */
    throw "TODO: reconstruct 0x221c620";
}
// XP2 pending 0x221c630
const char * GameCore::Definition::UnitAiInfoCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x221c630: lea    rax,[rip+0xc26715]        # 2e42d4c <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xd12c>
    0x221c637: ret
    */
    throw "TODO: reconstruct 0x221c630";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::UnitAiInfoUnitAiTypeReferencePropertyBuilder
// XP2 pending 0x2324d20
const char * GameCore::Definition::UnitAiInfoUnitAiTypeReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2324d20: lea    rax,[rip+0xb33508]        # 2e5822f <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x2260f>
    0x2324d27: ret
    */
    throw "TODO: reconstruct 0x2324d20";
}
// XP2 pending 0x2324d80
void GameCore::Definition::UnitAiInfoUnitAiTypeReferencePropertyBuilder::AssignProperty(GameCore::Definition::UnitAiInfo * unitAiInfo, const GameCore::Definition::UnitAiType * unitAiTypeReference) {
    /* XP2 assembly
    0x2324d80: jmp    1f084c0 <GameCore::Definition::UnitAiInfo::SetUnitAiTypeReference(GameCore::Definition::UnitAiType const*)@plt>
    */
    throw "TODO: reconstruct 0x2324d80";
}
#endif // XP2 scaffold
