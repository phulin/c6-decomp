
#if 0 // XP2 scaffold
// GameCore::Definition::StartingBoostedCivic
// XP2 pending 0x226f0e0
GameCore::Definition::StartingBoostedCivic::StartingBoostedCivic() {
    /* XP2 assembly
    0x226f0e0: push   r15
    0x226f0e2: push   r14
    0x226f0e4: push   rbx
    0x226f0e5: mov    rbx,rdi
    0x226f0e8: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x226f0ed: mov    rax,QWORD PTR [rip+0x18a383c]        # 3b12930 <vtable for GameCore::Definition::StartingBoostedCivic+0xeb148>
    0x226f0f4: add    rax,0x10
    0x226f0f8: mov    QWORD PTR [rbx],rax
    0x226f0fb: lea    r14,[rbx+0x18]
    0x226f0ff: mov    rdi,r14
    0x226f102: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x226f107: lea    rdi,[rbx+0x20]
    0x226f10b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x226f110: pop    rbx
    0x226f111: pop    r14
    0x226f113: pop    r15
    0x226f115: ret
    0x226f116: mov    r15,rax
    0x226f119: mov    rdi,r14
    0x226f11c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x226f121: jmp    226f126
    0x226f123: mov    r15,rax
    0x226f126: mov    rdi,rbx
    0x226f129: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x226f12e: mov    rdi,r15
    0x226f131: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x226f0e0";
}
// XP2 pending 0x2280630
GameCore::Definition::StartingBoostedCivic::~StartingBoostedCivic() {
    /* XP2 assembly
    0x2280630: push   rbx
    0x2280631: mov    rbx,rdi
    0x2280634: mov    rax,QWORD PTR [rip+0x18922f5]        # 3b12930 <vtable for GameCore::Definition::StartingBoostedCivic+0xeb148>
    0x228063b: add    rax,0x10
    0x228063f: mov    QWORD PTR [rbx],rax
    0x2280642: lea    rdi,[rbx+0x20]
    0x2280646: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x228064b: lea    rdi,[rbx+0x18]
    0x228064f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2280654: mov    rdi,rbx
    0x2280657: pop    rbx
    0x2280658: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x2280630";
}
// XP2 pending 0x2280660
GameCore::Definition::StartingBoostedCivic::~StartingBoostedCivic() {
    /* XP2 assembly
    0x2280660: push   rbx
    0x2280661: mov    rbx,rdi
    0x2280664: call   1eb2b60 <GameCore::Definition::StartingBoostedCivic::~StartingBoostedCivic()@plt>
    0x2280669: mov    rdi,rbx
    0x228066c: pop    rbx
    0x228066d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2280660";
}
// XP2 pending 0x2291740
int32 GameCore::Definition::StartingBoostedCivic::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2291740: mov    eax,DWORD PTR [rdi+0x10]
    0x2291743: ret
    */
    throw "TODO: reconstruct 0x2291740";
}
// XP2 pending 0x226f140
void GameCore::Definition::StartingBoostedCivic::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x226f140: mov    DWORD PTR [rdi+0x10],esi
    0x226f143: ret
    */
    throw "TODO: reconstruct 0x226f140";
}
// XP2 pending 0x2307630
void GameCore::Definition::StartingBoostedCivic::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x2307630: mov    DWORD PTR [rdi+0x14],esi
    0x2307633: ret
    */
    throw "TODO: reconstruct 0x2307630";
}
// XP2 pending 0x2218540
void GameCore::Definition::StartingBoostedCivic::SetCivic(const char * civic) {
    /* XP2 assembly
    0x2218540: add    rdi,0x18
    0x2218544: test   rsi,rsi
    0x2218547: je     221854e
    0x2218549: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221854e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x2218540";
}
// XP2 pending 0x2218560
void GameCore::Definition::StartingBoostedCivic::SetEra(const char * era) {
    /* XP2 assembly
    0x2218560: add    rdi,0x20
    0x2218564: test   rsi,rsi
    0x2218567: je     221856e
    0x2218569: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221856e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x2218560";
}
// XP2 pending 0x2321110
void GameCore::Definition::StartingBoostedCivic::SetCivicReference(const GameCore::Definition::Civic * civicReference) {
    /* XP2 assembly
    0x2321110: mov    QWORD PTR [rdi+0x28],rsi
    0x2321114: ret
    */
    throw "TODO: reconstruct 0x2321110";
}
// XP2 pending 0x2321140
void GameCore::Definition::StartingBoostedCivic::SetEraReference(const GameCore::Definition::Era * eraReference) {
    /* XP2 assembly
    0x2321140: mov    QWORD PTR [rdi+0x30],rsi
    0x2321144: ret
    */
    throw "TODO: reconstruct 0x2321140";
}
// XP2 pending 0x231e620
void GameCore::Definition::StartingBoostedCivic::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231e620: ret
    */
    throw "TODO: reconstruct 0x231e620";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::StartingBoostedCivicCivicReferencePropertyBuilder
// XP2 pending 0x23210f0
const char * GameCore::Definition::StartingBoostedCivicCivicReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x23210f0: lea    rax,[rip+0xb347c3]        # 2e558ba <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1fc9a>
    0x23210f7: ret
    */
    throw "TODO: reconstruct 0x23210f0";
}
// XP2 pending 0x2321100
void GameCore::Definition::StartingBoostedCivicCivicReferencePropertyBuilder::AssignProperty(GameCore::Definition::StartingBoostedCivic * startingBoostedCivic, const GameCore::Definition::Civic * civicReference) {
    /* XP2 assembly
    0x2321100: jmp    1e0c4d0 <GameCore::Definition::StartingBoostedCivic::SetCivicReference(GameCore::Definition::Civic const*)@plt>
    */
    throw "TODO: reconstruct 0x2321100";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::StartingBoostedCivicCollectionBuilder
// XP2 pending 0x2218580
GameCore::Definition::StartingBoostedCivic * GameCore::Definition::StartingBoostedCivicCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2218580: push   r14
    0x2218582: push   rbx
    0x2218583: push   rax
    0x2218584: mov    r14,rdi
    0x2218587: mov    edi,0x38
    0x221858c: call   1e72570 <operator new(unsigned long)@plt>
    0x2218591: mov    rbx,rax
    0x2218594: xorps  xmm0,xmm0
    0x2218597: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x221859b: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x221859f: movaps XMMWORD PTR [rbx],xmm0
    0x22185a2: mov    QWORD PTR [rbx+0x30],0x0
    0x22185aa: mov    rdi,rbx
    0x22185ad: call   1f27c10 <GameCore::Definition::StartingBoostedCivic::StartingBoostedCivic()@plt>
    0x22185b2: mov    rax,QWORD PTR [r14]
    0x22185b5: xor    esi,esi
    0x22185b7: mov    rdi,r14
    0x22185ba: call   QWORD PTR [rax+0xf8]
    0x22185c0: mov    rdi,rbx
    0x22185c3: mov    esi,eax
    0x22185c5: call   1e45d30 <GameCore::Definition::StartingBoostedCivic::SetDatabaseRowId(int)@plt>
    0x22185ca: mov    rax,QWORD PTR [r14]
    0x22185cd: mov    esi,0x1
    0x22185d2: mov    rdi,r14
    0x22185d5: call   QWORD PTR [rax+0xe8]
    0x22185db: mov    rdi,rbx
    0x22185de: mov    rsi,rax
    0x22185e1: call   1e62820 <GameCore::Definition::StartingBoostedCivic::SetCivic(char const*)@plt>
    0x22185e6: mov    rax,QWORD PTR [r14]
    0x22185e9: mov    esi,0x2
    0x22185ee: mov    rdi,r14
    0x22185f1: call   QWORD PTR [rax+0xe8]
    0x22185f7: mov    rdi,rbx
    0x22185fa: mov    rsi,rax
    0x22185fd: call   1e23e50 <GameCore::Definition::StartingBoostedCivic::SetEra(char const*)@plt>
    0x2218602: mov    rax,rbx
    0x2218605: add    rsp,0x8
    0x2218609: pop    rbx
    0x221860a: pop    r14
    0x221860c: ret
    0x221860d: mov    r14,rax
    0x2218610: mov    rdi,rbx
    0x2218613: call   1e79f60 <operator delete(void*)@plt>
    0x2218618: mov    rdi,r14
    0x221861b: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2218580";
}
// XP2 pending 0x2218620
const char * GameCore::Definition::StartingBoostedCivicCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x2218620: lea    rax,[rip+0xc294ba]        # 2e41ae1 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xbec1>
    0x2218627: ret
    */
    throw "TODO: reconstruct 0x2218620";
}
// XP2 pending 0x2218630
const char * GameCore::Definition::StartingBoostedCivicCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x2218630: lea    rax,[rip+0xc294d5]        # 2e41b0c <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xbeec>
    0x2218637: ret
    */
    throw "TODO: reconstruct 0x2218630";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::StartingBoostedCivicEraReferencePropertyBuilder
// XP2 pending 0x2321120
const char * GameCore::Definition::StartingBoostedCivicEraReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2321120: lea    rax,[rip+0xb34828]        # 2e5594f <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1fd2f>
    0x2321127: ret
    */
    throw "TODO: reconstruct 0x2321120";
}
// XP2 pending 0x2321130
void GameCore::Definition::StartingBoostedCivicEraReferencePropertyBuilder::AssignProperty(GameCore::Definition::StartingBoostedCivic * startingBoostedCivic, const GameCore::Definition::Era * eraReference) {
    /* XP2 assembly
    0x2321130: jmp    1f7bc30 <GameCore::Definition::StartingBoostedCivic::SetEraReference(GameCore::Definition::Era const*)@plt>
    */
    throw "TODO: reconstruct 0x2321130";
}
#endif // XP2 scaffold
