
#if 0 // XP2 scaffold
// GameCore::Definition::ExcludedGreatPersonClass
// XP2 pending 0x2233290
GameCore::Definition::ExcludedGreatPersonClass::ExcludedGreatPersonClass() {
    /* XP2 assembly
    0x2233290: push   r15
    0x2233292: push   r14
    0x2233294: push   rbx
    0x2233295: mov    rbx,rdi
    0x2233298: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x223329d: mov    rax,QWORD PTR [rip+0x18e261c]        # 3b158c0 <vtable for GameCore::Definition::ExcludedGreatPersonClass+0xf0b58>
    0x22332a4: add    rax,0x10
    0x22332a8: mov    QWORD PTR [rbx],rax
    0x22332ab: lea    r14,[rbx+0x18]
    0x22332af: mov    rdi,r14
    0x22332b2: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x22332b7: lea    rdi,[rbx+0x20]
    0x22332bb: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x22332c0: pop    rbx
    0x22332c1: pop    r14
    0x22332c3: pop    r15
    0x22332c5: ret
    0x22332c6: mov    r15,rax
    0x22332c9: mov    rdi,r14
    0x22332cc: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22332d1: jmp    22332d6
    0x22332d3: mov    r15,rax
    0x22332d6: mov    rdi,rbx
    0x22332d9: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x22332de: mov    rdi,r15
    0x22332e1: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2233290";
}
// XP2 pending 0x227bba0
GameCore::Definition::ExcludedGreatPersonClass::~ExcludedGreatPersonClass() {
    /* XP2 assembly
    0x227bba0: push   rbx
    0x227bba1: mov    rbx,rdi
    0x227bba4: mov    rax,QWORD PTR [rip+0x1899d15]        # 3b158c0 <vtable for GameCore::Definition::ExcludedGreatPersonClass+0xf0b58>
    0x227bbab: add    rax,0x10
    0x227bbaf: mov    QWORD PTR [rbx],rax
    0x227bbb2: lea    rdi,[rbx+0x20]
    0x227bbb6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227bbbb: lea    rdi,[rbx+0x18]
    0x227bbbf: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227bbc4: mov    rdi,rbx
    0x227bbc7: pop    rbx
    0x227bbc8: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x227bba0";
}
// XP2 pending 0x227bbd0
GameCore::Definition::ExcludedGreatPersonClass::~ExcludedGreatPersonClass() {
    /* XP2 assembly
    0x227bbd0: push   rbx
    0x227bbd1: mov    rbx,rdi
    0x227bbd4: call   1fac900 <GameCore::Definition::ExcludedGreatPersonClass::~ExcludedGreatPersonClass()@plt>
    0x227bbd9: mov    rdi,rbx
    0x227bbdc: pop    rbx
    0x227bbdd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x227bbd0";
}
// XP2 pending 0x22928d0
int32 GameCore::Definition::ExcludedGreatPersonClass::GetDatabaseRowId() const {
    /* XP2 assembly
    0x22928d0: mov    eax,DWORD PTR [rdi+0x10]
    0x22928d3: ret
    */
    throw "TODO: reconstruct 0x22928d0";
}
// XP2 pending 0x22332f0
void GameCore::Definition::ExcludedGreatPersonClass::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x22332f0: mov    DWORD PTR [rdi+0x10],esi
    0x22332f3: ret
    */
    throw "TODO: reconstruct 0x22332f0";
}
// XP2 pending 0x22ca2e0
void GameCore::Definition::ExcludedGreatPersonClass::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22ca2e0: mov    DWORD PTR [rdi+0x14],esi
    0x22ca2e3: ret
    */
    throw "TODO: reconstruct 0x22ca2e0";
}
// XP2 pending 0x21f8510
void GameCore::Definition::ExcludedGreatPersonClass::SetGreatPersonClassType(const char * greatPersonClassType) {
    /* XP2 assembly
    0x21f8510: add    rdi,0x18
    0x21f8514: test   rsi,rsi
    0x21f8517: je     21f851e
    0x21f8519: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f851e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x21f8510";
}
// XP2 pending 0x21f8530
void GameCore::Definition::ExcludedGreatPersonClass::SetTraitType(const char * traitType) {
    /* XP2 assembly
    0x21f8530: add    rdi,0x20
    0x21f8534: test   rsi,rsi
    0x21f8537: je     21f853e
    0x21f8539: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f853e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x21f8530";
}
// XP2 pending 0x22928f0
void GameCore::Definition::ExcludedGreatPersonClass::SetTraitReference(const GameCore::Definition::Trait * traitReference) {
    /* XP2 assembly
    0x22928f0: mov    QWORD PTR [rdi+0x28],rsi
    0x22928f4: ret
    */
    throw "TODO: reconstruct 0x22928f0";
}
// XP2 pending 0x231beb0
void GameCore::Definition::ExcludedGreatPersonClass::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231beb0: ret
    */
    throw "TODO: reconstruct 0x231beb0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ExcludedGreatPersonClassCollectionBuilder
// XP2 pending 0x21f8550
GameCore::Definition::ExcludedGreatPersonClass * GameCore::Definition::ExcludedGreatPersonClassCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21f8550: push   r14
    0x21f8552: push   rbx
    0x21f8553: push   rax
    0x21f8554: mov    r14,rdi
    0x21f8557: mov    edi,0x30
    0x21f855c: call   1e72570 <operator new(unsigned long)@plt>
    0x21f8561: mov    rbx,rax
    0x21f8564: xorps  xmm0,xmm0
    0x21f8567: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x21f856b: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x21f856f: movaps XMMWORD PTR [rbx],xmm0
    0x21f8572: mov    rdi,rbx
    0x21f8575: call   1ecf970 <GameCore::Definition::ExcludedGreatPersonClass::ExcludedGreatPersonClass()@plt>
    0x21f857a: mov    rax,QWORD PTR [r14]
    0x21f857d: xor    esi,esi
    0x21f857f: mov    rdi,r14
    0x21f8582: call   QWORD PTR [rax+0xf8]
    0x21f8588: mov    rdi,rbx
    0x21f858b: mov    esi,eax
    0x21f858d: call   1efb7a0 <GameCore::Definition::ExcludedGreatPersonClass::SetDatabaseRowId(int)@plt>
    0x21f8592: mov    rax,QWORD PTR [r14]
    0x21f8595: mov    esi,0x1
    0x21f859a: mov    rdi,r14
    0x21f859d: call   QWORD PTR [rax+0xe8]
    0x21f85a3: mov    rdi,rbx
    0x21f85a6: mov    rsi,rax
    0x21f85a9: call   1fa8640 <GameCore::Definition::ExcludedGreatPersonClass::SetGreatPersonClassType(char const*)@plt>
    0x21f85ae: mov    rax,QWORD PTR [r14]
    0x21f85b1: mov    esi,0x2
    0x21f85b6: mov    rdi,r14
    0x21f85b9: call   QWORD PTR [rax+0xe8]
    0x21f85bf: mov    rdi,rbx
    0x21f85c2: mov    rsi,rax
    0x21f85c5: call   1f7b860 <GameCore::Definition::ExcludedGreatPersonClass::SetTraitType(char const*)@plt>
    0x21f85ca: mov    rax,rbx
    0x21f85cd: add    rsp,0x8
    0x21f85d1: pop    rbx
    0x21f85d2: pop    r14
    0x21f85d4: ret
    0x21f85d5: mov    r14,rax
    0x21f85d8: mov    rdi,rbx
    0x21f85db: call   1e79f60 <operator delete(void*)@plt>
    0x21f85e0: mov    rdi,r14
    0x21f85e3: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21f8550";
}
// XP2 pending 0x21f85f0
const char * GameCore::Definition::ExcludedGreatPersonClassCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21f85f0: lea    rax,[rip+0xc42441]        # 2e3aa38 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x4e18>
    0x21f85f7: ret
    */
    throw "TODO: reconstruct 0x21f85f0";
}
// XP2 pending 0x21f8600
const char * GameCore::Definition::ExcludedGreatPersonClassCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21f8600: lea    rax,[rip+0xc42461]        # 2e3aa68 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x4e48>
    0x21f8607: ret
    */
    throw "TODO: reconstruct 0x21f8600";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ExcludedGreatPersonClassTraitReferencePropertyBuilder
// XP2 pending 0x22928a0
const char * GameCore::Definition::ExcludedGreatPersonClassTraitReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x22928a0: lea    rax,[rip+0xbb9731]        # 2e4bfd8 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x163b8>
    0x22928a7: ret
    */
    throw "TODO: reconstruct 0x22928a0";
}
// XP2 pending 0x22928e0
void GameCore::Definition::ExcludedGreatPersonClassTraitReferencePropertyBuilder::AssignProperty(GameCore::Definition::ExcludedGreatPersonClass * excludedGreatPersonClass, const GameCore::Definition::Trait * traitReference) {
    /* XP2 assembly
    0x22928e0: jmp    1f61a60 <GameCore::Definition::ExcludedGreatPersonClass::SetTraitReference(GameCore::Definition::Trait const*)@plt>
    */
    throw "TODO: reconstruct 0x22928e0";
}
#endif // XP2 scaffold
