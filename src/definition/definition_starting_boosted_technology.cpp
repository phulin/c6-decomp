
#if 0 // XP2 scaffold
// GameCore::Definition::StartingBoostedTechnology
// XP2 pending 0x226f350
GameCore::Definition::StartingBoostedTechnology::StartingBoostedTechnology() {
    /* XP2 assembly
    0x226f350: push   r15
    0x226f352: push   r14
    0x226f354: push   rbx
    0x226f355: mov    rbx,rdi
    0x226f358: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x226f35d: mov    rax,QWORD PTR [rip+0x18a1fec]        # 3b11350 <vtable for GameCore::Definition::StartingBoostedTechnology+0xe9b28>
    0x226f364: add    rax,0x10
    0x226f368: mov    QWORD PTR [rbx],rax
    0x226f36b: lea    r14,[rbx+0x18]
    0x226f36f: mov    rdi,r14
    0x226f372: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x226f377: lea    rdi,[rbx+0x20]
    0x226f37b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x226f380: pop    rbx
    0x226f381: pop    r14
    0x226f383: pop    r15
    0x226f385: ret
    0x226f386: mov    r15,rax
    0x226f389: mov    rdi,r14
    0x226f38c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x226f391: jmp    226f396
    0x226f393: mov    r15,rax
    0x226f396: mov    rdi,rbx
    0x226f399: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x226f39e: mov    rdi,r15
    0x226f3a1: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x226f350";
}
// XP2 pending 0x2280680
GameCore::Definition::StartingBoostedTechnology::~StartingBoostedTechnology() {
    /* XP2 assembly
    0x2280680: push   rbx
    0x2280681: mov    rbx,rdi
    0x2280684: mov    rax,QWORD PTR [rip+0x1890cc5]        # 3b11350 <vtable for GameCore::Definition::StartingBoostedTechnology+0xe9b28>
    0x228068b: add    rax,0x10
    0x228068f: mov    QWORD PTR [rbx],rax
    0x2280692: lea    rdi,[rbx+0x20]
    0x2280696: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x228069b: lea    rdi,[rbx+0x18]
    0x228069f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22806a4: mov    rdi,rbx
    0x22806a7: pop    rbx
    0x22806a8: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x2280680";
}
// XP2 pending 0x22806b0
GameCore::Definition::StartingBoostedTechnology::~StartingBoostedTechnology() {
    /* XP2 assembly
    0x22806b0: push   rbx
    0x22806b1: mov    rbx,rdi
    0x22806b4: call   1e99ef0 <GameCore::Definition::StartingBoostedTechnology::~StartingBoostedTechnology()@plt>
    0x22806b9: mov    rdi,rbx
    0x22806bc: pop    rbx
    0x22806bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x22806b0";
}
// XP2 pending 0x22921f0
int32 GameCore::Definition::StartingBoostedTechnology::GetDatabaseRowId() const {
    /* XP2 assembly
    0x22921f0: mov    eax,DWORD PTR [rdi+0x10]
    0x22921f3: ret
    */
    throw "TODO: reconstruct 0x22921f0";
}
// XP2 pending 0x226f3b0
void GameCore::Definition::StartingBoostedTechnology::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x226f3b0: mov    DWORD PTR [rdi+0x10],esi
    0x226f3b3: ret
    */
    throw "TODO: reconstruct 0x226f3b0";
}
// XP2 pending 0x2307930
void GameCore::Definition::StartingBoostedTechnology::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x2307930: mov    DWORD PTR [rdi+0x14],esi
    0x2307933: ret
    */
    throw "TODO: reconstruct 0x2307930";
}
// XP2 pending 0x2218640
void GameCore::Definition::StartingBoostedTechnology::SetEra(const char * era) {
    /* XP2 assembly
    0x2218640: add    rdi,0x18
    0x2218644: test   rsi,rsi
    0x2218647: je     221864e
    0x2218649: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221864e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x2218640";
}
// XP2 pending 0x2218660
void GameCore::Definition::StartingBoostedTechnology::SetTechnology(const char * technology) {
    /* XP2 assembly
    0x2218660: add    rdi,0x20
    0x2218664: test   rsi,rsi
    0x2218667: je     221866e
    0x2218669: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221866e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x2218660";
}
// XP2 pending 0x2321170
void GameCore::Definition::StartingBoostedTechnology::SetEraReference(const GameCore::Definition::Era * eraReference) {
    /* XP2 assembly
    0x2321170: mov    QWORD PTR [rdi+0x28],rsi
    0x2321174: ret
    */
    throw "TODO: reconstruct 0x2321170";
}
// XP2 pending 0x23211a0
void GameCore::Definition::StartingBoostedTechnology::SetTechnologyReference(const GameCore::Definition::Technology * technologyReference) {
    /* XP2 assembly
    0x23211a0: mov    QWORD PTR [rdi+0x30],rsi
    0x23211a4: ret
    */
    throw "TODO: reconstruct 0x23211a0";
}
// XP2 pending 0x231e650
void GameCore::Definition::StartingBoostedTechnology::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231e650: ret
    */
    throw "TODO: reconstruct 0x231e650";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::StartingBoostedTechnologyCollectionBuilder
// XP2 pending 0x2218680
GameCore::Definition::StartingBoostedTechnology * GameCore::Definition::StartingBoostedTechnologyCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2218680: push   r14
    0x2218682: push   rbx
    0x2218683: push   rax
    0x2218684: mov    r14,rdi
    0x2218687: mov    edi,0x38
    0x221868c: call   1e72570 <operator new(unsigned long)@plt>
    0x2218691: mov    rbx,rax
    0x2218694: xorps  xmm0,xmm0
    0x2218697: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x221869b: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x221869f: movaps XMMWORD PTR [rbx],xmm0
    0x22186a2: mov    QWORD PTR [rbx+0x30],0x0
    0x22186aa: mov    rdi,rbx
    0x22186ad: call   1e09930 <GameCore::Definition::StartingBoostedTechnology::StartingBoostedTechnology()@plt>
    0x22186b2: mov    rax,QWORD PTR [r14]
    0x22186b5: xor    esi,esi
    0x22186b7: mov    rdi,r14
    0x22186ba: call   QWORD PTR [rax+0xf8]
    0x22186c0: mov    rdi,rbx
    0x22186c3: mov    esi,eax
    0x22186c5: call   1f85b70 <GameCore::Definition::StartingBoostedTechnology::SetDatabaseRowId(int)@plt>
    0x22186ca: mov    rax,QWORD PTR [r14]
    0x22186cd: mov    esi,0x1
    0x22186d2: mov    rdi,r14
    0x22186d5: call   QWORD PTR [rax+0xe8]
    0x22186db: mov    rdi,rbx
    0x22186de: mov    rsi,rax
    0x22186e1: call   1f45800 <GameCore::Definition::StartingBoostedTechnology::SetEra(char const*)@plt>
    0x22186e6: mov    rax,QWORD PTR [r14]
    0x22186e9: mov    esi,0x2
    0x22186ee: mov    rdi,r14
    0x22186f1: call   QWORD PTR [rax+0xe8]
    0x22186f7: mov    rdi,rbx
    0x22186fa: mov    rsi,rax
    0x22186fd: call   1f46290 <GameCore::Definition::StartingBoostedTechnology::SetTechnology(char const*)@plt>
    0x2218702: mov    rax,rbx
    0x2218705: add    rsp,0x8
    0x2218709: pop    rbx
    0x221870a: pop    r14
    0x221870c: ret
    0x221870d: mov    r14,rax
    0x2218710: mov    rdi,rbx
    0x2218713: call   1e79f60 <operator delete(void*)@plt>
    0x2218718: mov    rdi,r14
    0x221871b: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2218680";
}
// XP2 pending 0x2218720
const char * GameCore::Definition::StartingBoostedTechnologyCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x2218720: lea    rax,[rip+0xc29428]        # 2e41b4f <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xbf2f>
    0x2218727: ret
    */
    throw "TODO: reconstruct 0x2218720";
}
// XP2 pending 0x2218730
const char * GameCore::Definition::StartingBoostedTechnologyCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x2218730: lea    rax,[rip+0xc29449]        # 2e41b80 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xbf60>
    0x2218737: ret
    */
    throw "TODO: reconstruct 0x2218730";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::StartingBoostedTechnologyEraReferencePropertyBuilder
// XP2 pending 0x2321150
const char * GameCore::Definition::StartingBoostedTechnologyEraReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2321150: lea    rax,[rip+0xb34887]        # 2e559de <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1fdbe>
    0x2321157: ret
    */
    throw "TODO: reconstruct 0x2321150";
}
// XP2 pending 0x2321160
void GameCore::Definition::StartingBoostedTechnologyEraReferencePropertyBuilder::AssignProperty(GameCore::Definition::StartingBoostedTechnology * startingBoostedTechnology, const GameCore::Definition::Era * eraReference) {
    /* XP2 assembly
    0x2321160: jmp    1e3bfa0 <GameCore::Definition::StartingBoostedTechnology::SetEraReference(GameCore::Definition::Era const*)@plt>
    */
    throw "TODO: reconstruct 0x2321160";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::StartingBoostedTechnologyTechnologyReferencePropertyBuilder
// XP2 pending 0x2321180
const char * GameCore::Definition::StartingBoostedTechnologyTechnologyReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2321180: lea    rax,[rip+0xb348ec]        # 2e55a73 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1fe53>
    0x2321187: ret
    */
    throw "TODO: reconstruct 0x2321180";
}
// XP2 pending 0x2321190
void GameCore::Definition::StartingBoostedTechnologyTechnologyReferencePropertyBuilder::AssignProperty(GameCore::Definition::StartingBoostedTechnology * startingBoostedTechnology, const GameCore::Definition::Technology * technologyReference) {
    /* XP2 assembly
    0x2321190: jmp    1ebeb50 <GameCore::Definition::StartingBoostedTechnology::SetTechnologyReference(GameCore::Definition::Technology const*)@plt>
    */
    throw "TODO: reconstruct 0x2321190";
}
#endif // XP2 scaffold
