
#if 0 // XP2 scaffold
// GameCore::Definition::NamedLake
// XP2 pending 0x223fcf0
GameCore::Definition::NamedLake::NamedLake() {
    /* XP2 assembly
    0x223fcf0: push   r15
    0x223fcf2: push   r14
    0x223fcf4: push   rbx
    0x223fcf5: mov    rbx,rdi
    0x223fcf8: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x223fcfd: mov    rax,QWORD PTR [rip+0x18cb174]        # 3b0ae78 <vtable for GameCore::Definition::NamedLake+0xe4bd0>
    0x223fd04: add    rax,0x10
    0x223fd08: mov    QWORD PTR [rbx],rax
    0x223fd0b: lea    r14,[rbx+0x20]
    0x223fd0f: mov    rdi,r14
    0x223fd12: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x223fd17: lea    rdi,[rbx+0x28]
    0x223fd1b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x223fd20: add    rbx,0x30
    0x223fd24: mov    rdi,rbx
    0x223fd27: pop    rbx
    0x223fd28: pop    r14
    0x223fd2a: pop    r15
    0x223fd2c: jmp    1e71a00 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civilization>::DefinitionReferenceCollection()@plt>
    0x223fd31: mov    r15,rax
    0x223fd34: mov    rdi,r14
    0x223fd37: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x223fd3c: jmp    223fd41
    0x223fd3e: mov    r15,rax
    0x223fd41: mov    rdi,rbx
    0x223fd44: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x223fd49: mov    rdi,r15
    0x223fd4c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x223fcf0";
}
// XP2 pending 0x227e2d0
GameCore::Definition::NamedLake::~NamedLake() {
    /* XP2 assembly
    0x227e2d0: push   rbx
    0x227e2d1: mov    rbx,rdi
    0x227e2d4: mov    rax,QWORD PTR [rip+0x188cb9d]        # 3b0ae78 <vtable for GameCore::Definition::NamedLake+0xe4bd0>
    0x227e2db: add    rax,0x10
    0x227e2df: mov    QWORD PTR [rbx],rax
    0x227e2e2: lea    rdi,[rbx+0x30]
    0x227e2e6: call   1eb4a40 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civilization>::~DefinitionReferenceCollection()@plt>
    0x227e2eb: lea    rdi,[rbx+0x28]
    0x227e2ef: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227e2f4: lea    rdi,[rbx+0x20]
    0x227e2f8: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227e2fd: mov    rdi,rbx
    0x227e300: pop    rbx
    0x227e301: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x227e2d0";
}
// XP2 pending 0x227e310
GameCore::Definition::NamedLake::~NamedLake() {
    /* XP2 assembly
    0x227e310: push   rbx
    0x227e311: mov    rbx,rdi
    0x227e314: call   1e76560 <GameCore::Definition::NamedLake::~NamedLake()@plt>
    0x227e319: mov    rdi,rbx
    0x227e31c: pop    rbx
    0x227e31d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x227e310";
}
// XP2 pending 0x229a030
int32 GameCore::Definition::NamedLake::GetDatabaseRowId() const {
    /* XP2 assembly
    0x229a030: mov    eax,DWORD PTR [rdi+0x10]
    0x229a033: ret
    */
    throw "TODO: reconstruct 0x229a030";
}
// XP2 pending 0x223fd60
void GameCore::Definition::NamedLake::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x223fd60: mov    DWORD PTR [rdi+0x10],esi
    0x223fd63: ret
    */
    throw "TODO: reconstruct 0x223fd60";
}
// XP2 pending 0x22e9980
void GameCore::Definition::NamedLake::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22e9980: mov    DWORD PTR [rdi+0x14],esi
    0x22e9983: ret
    */
    throw "TODO: reconstruct 0x22e9980";
}
// XP2 pending 0x231d170
const char * GameCore::Definition::NamedLake::GetTypeName() const {
    /* XP2 assembly
    0x231d170: add    rdi,0x28
    0x231d174: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x231d170";
}
// XP2 pending 0x2203990
void GameCore::Definition::NamedLake::SetName(const char * name) {
    /* XP2 assembly
    0x2203990: add    rdi,0x20
    0x2203994: test   rsi,rsi
    0x2203997: je     220399e
    0x2203999: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x220399e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x2203990";
}
// XP2 pending 0x22039b0
void GameCore::Definition::NamedLake::SetNamedLakeType(const char * namedLakeType) {
    /* XP2 assembly
    0x22039b0: push   r14
    0x22039b2: push   rbx
    0x22039b3: push   rax
    0x22039b4: mov    rbx,rsi
    0x22039b7: mov    r14,rdi
    0x22039ba: lea    rdi,[r14+0x28]
    0x22039be: test   rbx,rbx
    0x22039c1: je     22039d5
    0x22039c3: mov    rsi,rbx
    0x22039c6: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x22039cb: mov    rdi,rbx
    0x22039ce: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x22039d3: jmp    22039dc
    0x22039d5: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x22039da: xor    eax,eax
    0x22039dc: mov    DWORD PTR [r14+0x18],eax
    0x22039e0: add    rsp,0x8
    0x22039e4: pop    rbx
    0x22039e5: pop    r14
    0x22039e7: ret
    */
    throw "TODO: reconstruct 0x22039b0";
}
// XP2 pending 0x229a050
void GameCore::Definition::NamedLake::SetLakeCivilizations(GameCore::Definition::CivilizationReferenceCollection && lakeCivilizations) {
    /* XP2 assembly
    0x229a050: add    rdi,0x30
    0x229a054: jmp    1ee3520 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civilization>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civilization>&&)@plt>
    */
    throw "TODO: reconstruct 0x229a050";
}
// XP2 pending 0x231d140
void GameCore::Definition::NamedLake::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231d140: push   r14
    0x231d142: push   rbx
    0x231d143: push   rax
    0x231d144: mov    r14,rsi
    0x231d147: mov    rbx,rdi
    0x231d14a: call   1f3a910 <GameCore::Definition::NamedLake::GetTypeName() const@plt>
    0x231d14f: mov    rdi,rbx
    0x231d152: mov    rsi,r14
    0x231d155: mov    rdx,rax
    0x231d158: add    rsp,0x8
    0x231d15c: pop    rbx
    0x231d15d: pop    r14
    0x231d15f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    throw "TODO: reconstruct 0x231d140";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::NamedLakeCollectionBuilder
// XP2 pending 0x22039f0
GameCore::Definition::NamedLake * GameCore::Definition::NamedLakeCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x22039f0: push   r14
    0x22039f2: push   rbx
    0x22039f3: push   rax
    0x22039f4: mov    r14,rdi
    0x22039f7: mov    edi,0x48
    0x22039fc: call   1e72570 <operator new(unsigned long)@plt>
    0x2203a01: mov    rbx,rax
    0x2203a04: xorps  xmm0,xmm0
    0x2203a07: movaps XMMWORD PTR [rbx+0x30],xmm0
    0x2203a0b: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x2203a0f: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x2203a13: movaps XMMWORD PTR [rbx],xmm0
    0x2203a16: mov    QWORD PTR [rbx+0x40],0x0
    0x2203a1e: mov    rdi,rbx
    0x2203a21: call   1e0f670 <GameCore::Definition::NamedLake::NamedLake()@plt>
    0x2203a26: mov    rax,QWORD PTR [r14]
    0x2203a29: xor    esi,esi
    0x2203a2b: mov    rdi,r14
    0x2203a2e: call   QWORD PTR [rax+0xf8]
    0x2203a34: mov    rdi,rbx
    0x2203a37: mov    esi,eax
    0x2203a39: call   1e4c8a0 <GameCore::Definition::NamedLake::SetDatabaseRowId(int)@plt>
    0x2203a3e: mov    rax,QWORD PTR [r14]
    0x2203a41: mov    esi,0x1
    0x2203a46: mov    rdi,r14
    0x2203a49: call   QWORD PTR [rax+0xe8]
    0x2203a4f: mov    rdi,rbx
    0x2203a52: mov    rsi,rax
    0x2203a55: call   1e05420 <GameCore::Definition::NamedLake::SetName(char const*)@plt>
    0x2203a5a: mov    rax,QWORD PTR [r14]
    0x2203a5d: mov    esi,0x2
    0x2203a62: mov    rdi,r14
    0x2203a65: call   QWORD PTR [rax+0xe8]
    0x2203a6b: mov    rdi,rbx
    0x2203a6e: mov    rsi,rax
    0x2203a71: call   1e60ad0 <GameCore::Definition::NamedLake::SetNamedLakeType(char const*)@plt>
    0x2203a76: mov    rax,rbx
    0x2203a79: add    rsp,0x8
    0x2203a7d: pop    rbx
    0x2203a7e: pop    r14
    0x2203a80: ret
    0x2203a81: mov    r14,rax
    0x2203a84: mov    rdi,rbx
    0x2203a87: call   1e79f60 <operator delete(void*)@plt>
    0x2203a8c: mov    rdi,r14
    0x2203a8f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x22039f0";
}
// XP2 pending 0x2203aa0
const char * GameCore::Definition::NamedLakeCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x2203aa0: lea    rax,[rip+0xc3ab1d]        # 2e3e5c4 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x89a4>
    0x2203aa7: ret
    */
    throw "TODO: reconstruct 0x2203aa0";
}
// XP2 pending 0x2203ab0
const char * GameCore::Definition::NamedLakeCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x2203ab0: lea    rax,[rip+0xc3ab2d]        # 2e3e5e4 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x89c4>
    0x2203ab7: ret
    */
    throw "TODO: reconstruct 0x2203ab0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::NamedLakeLakeCivilizationsPropertyBuilder
// XP2 pending 0x229a000
const char * GameCore::Definition::NamedLakeLakeCivilizationsPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x229a000: lea    rax,[rip+0xbb76f7]        # 2e516fe <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1bade>
    0x229a007: ret
    */
    throw "TODO: reconstruct 0x229a000";
}
// XP2 pending 0x229a040
void GameCore::Definition::NamedLakeLakeCivilizationsPropertyBuilder::AssignProperty(GameCore::Definition::NamedLake * namedLake, GameCore::Definition::CivilizationReferenceCollection && lakeCivilizations) {
    /* XP2 assembly
    0x229a040: jmp    1eceb60 <GameCore::Definition::NamedLake::SetLakeCivilizations(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civilization>&&)@plt>
    */
    throw "TODO: reconstruct 0x229a040";
}
#endif // XP2 scaffold
