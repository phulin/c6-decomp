
#if 0 // XP2 scaffold
// GameCore::Definition::NamedDesert
// XP2 pending 0x223f9d0
GameCore::Definition::NamedDesert::NamedDesert() {
    /* XP2 assembly
    0x223f9d0: push   r15
    0x223f9d2: push   r14
    0x223f9d4: push   rbx
    0x223f9d5: mov    rbx,rdi
    0x223f9d8: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x223f9dd: mov    rax,QWORD PTR [rip+0x18d5c9c]        # 3b15680 <vtable for GameCore::Definition::NamedDesert+0xef458>
    0x223f9e4: add    rax,0x10
    0x223f9e8: mov    QWORD PTR [rbx],rax
    0x223f9eb: lea    r14,[rbx+0x20]
    0x223f9ef: mov    rdi,r14
    0x223f9f2: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x223f9f7: lea    rdi,[rbx+0x28]
    0x223f9fb: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x223fa00: add    rbx,0x30
    0x223fa04: mov    rdi,rbx
    0x223fa07: pop    rbx
    0x223fa08: pop    r14
    0x223fa0a: pop    r15
    0x223fa0c: jmp    1e71a00 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civilization>::DefinitionReferenceCollection()@plt>
    0x223fa11: mov    r15,rax
    0x223fa14: mov    rdi,r14
    0x223fa17: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x223fa1c: jmp    223fa21
    0x223fa1e: mov    r15,rax
    0x223fa21: mov    rdi,rbx
    0x223fa24: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x223fa29: mov    rdi,r15
    0x223fa2c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x223f9d0";
}
// XP2 pending 0x227e220
GameCore::Definition::NamedDesert::~NamedDesert() {
    /* XP2 assembly
    0x227e220: push   rbx
    0x227e221: mov    rbx,rdi
    0x227e224: mov    rax,QWORD PTR [rip+0x1897455]        # 3b15680 <vtable for GameCore::Definition::NamedDesert+0xef458>
    0x227e22b: add    rax,0x10
    0x227e22f: mov    QWORD PTR [rbx],rax
    0x227e232: lea    rdi,[rbx+0x30]
    0x227e236: call   1eb4a40 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civilization>::~DefinitionReferenceCollection()@plt>
    0x227e23b: lea    rdi,[rbx+0x28]
    0x227e23f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227e244: lea    rdi,[rbx+0x20]
    0x227e248: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227e24d: mov    rdi,rbx
    0x227e250: pop    rbx
    0x227e251: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x227e220";
}
// XP2 pending 0x227e260
GameCore::Definition::NamedDesert::~NamedDesert() {
    /* XP2 assembly
    0x227e260: push   rbx
    0x227e261: mov    rbx,rdi
    0x227e264: call   1e87c00 <GameCore::Definition::NamedDesert::~NamedDesert()@plt>
    0x227e269: mov    rdi,rbx
    0x227e26c: pop    rbx
    0x227e26d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x227e260";
}
// XP2 pending 0x2299f20
int32 GameCore::Definition::NamedDesert::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2299f20: mov    eax,DWORD PTR [rdi+0x10]
    0x2299f23: ret
    */
    throw "TODO: reconstruct 0x2299f20";
}
// XP2 pending 0x223fa40
void GameCore::Definition::NamedDesert::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x223fa40: mov    DWORD PTR [rdi+0x10],esi
    0x223fa43: ret
    */
    throw "TODO: reconstruct 0x223fa40";
}
// XP2 pending 0x22e8e50
void GameCore::Definition::NamedDesert::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22e8e50: mov    DWORD PTR [rdi+0x14],esi
    0x22e8e53: ret
    */
    throw "TODO: reconstruct 0x22e8e50";
}
// XP2 pending 0x231d120
const char * GameCore::Definition::NamedDesert::GetTypeName() const {
    /* XP2 assembly
    0x231d120: add    rdi,0x28
    0x231d124: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x231d120";
}
// XP2 pending 0x2203740
void GameCore::Definition::NamedDesert::SetName(const char * name) {
    /* XP2 assembly
    0x2203740: add    rdi,0x20
    0x2203744: test   rsi,rsi
    0x2203747: je     220374e
    0x2203749: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x220374e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x2203740";
}
// XP2 pending 0x2203760
void GameCore::Definition::NamedDesert::SetNamedDesertType(const char * namedDesertType) {
    /* XP2 assembly
    0x2203760: push   r14
    0x2203762: push   rbx
    0x2203763: push   rax
    0x2203764: mov    rbx,rsi
    0x2203767: mov    r14,rdi
    0x220376a: lea    rdi,[r14+0x28]
    0x220376e: test   rbx,rbx
    0x2203771: je     2203785
    0x2203773: mov    rsi,rbx
    0x2203776: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x220377b: mov    rdi,rbx
    0x220377e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2203783: jmp    220378c
    0x2203785: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x220378a: xor    eax,eax
    0x220378c: mov    DWORD PTR [r14+0x18],eax
    0x2203790: add    rsp,0x8
    0x2203794: pop    rbx
    0x2203795: pop    r14
    0x2203797: ret
    */
    throw "TODO: reconstruct 0x2203760";
}
// XP2 pending 0x2299f40
void GameCore::Definition::NamedDesert::SetDesertCivilizations(GameCore::Definition::CivilizationReferenceCollection && desertCivilizations) {
    /* XP2 assembly
    0x2299f40: add    rdi,0x30
    0x2299f44: jmp    1ee3520 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civilization>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civilization>&&)@plt>
    */
    throw "TODO: reconstruct 0x2299f40";
}
// XP2 pending 0x231d0f0
void GameCore::Definition::NamedDesert::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231d0f0: push   r14
    0x231d0f2: push   rbx
    0x231d0f3: push   rax
    0x231d0f4: mov    r14,rsi
    0x231d0f7: mov    rbx,rdi
    0x231d0fa: call   1f75210 <GameCore::Definition::NamedDesert::GetTypeName() const@plt>
    0x231d0ff: mov    rdi,rbx
    0x231d102: mov    rsi,r14
    0x231d105: mov    rdx,rax
    0x231d108: add    rsp,0x8
    0x231d10c: pop    rbx
    0x231d10d: pop    r14
    0x231d10f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    throw "TODO: reconstruct 0x231d0f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::NamedDesertCollectionBuilder
// XP2 pending 0x22037a0
GameCore::Definition::NamedDesert * GameCore::Definition::NamedDesertCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x22037a0: push   r14
    0x22037a2: push   rbx
    0x22037a3: push   rax
    0x22037a4: mov    r14,rdi
    0x22037a7: mov    edi,0x48
    0x22037ac: call   1e72570 <operator new(unsigned long)@plt>
    0x22037b1: mov    rbx,rax
    0x22037b4: xorps  xmm0,xmm0
    0x22037b7: movaps XMMWORD PTR [rbx+0x30],xmm0
    0x22037bb: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x22037bf: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x22037c3: movaps XMMWORD PTR [rbx],xmm0
    0x22037c6: mov    QWORD PTR [rbx+0x40],0x0
    0x22037ce: mov    rdi,rbx
    0x22037d1: call   1f0a710 <GameCore::Definition::NamedDesert::NamedDesert()@plt>
    0x22037d6: mov    rax,QWORD PTR [r14]
    0x22037d9: xor    esi,esi
    0x22037db: mov    rdi,r14
    0x22037de: call   QWORD PTR [rax+0xf8]
    0x22037e4: mov    rdi,rbx
    0x22037e7: mov    esi,eax
    0x22037e9: call   1ecf680 <GameCore::Definition::NamedDesert::SetDatabaseRowId(int)@plt>
    0x22037ee: mov    rax,QWORD PTR [r14]
    0x22037f1: mov    esi,0x1
    0x22037f6: mov    rdi,r14
    0x22037f9: call   QWORD PTR [rax+0xe8]
    0x22037ff: mov    rdi,rbx
    0x2203802: mov    rsi,rax
    0x2203805: call   1f0ea70 <GameCore::Definition::NamedDesert::SetName(char const*)@plt>
    0x220380a: mov    rax,QWORD PTR [r14]
    0x220380d: mov    esi,0x2
    0x2203812: mov    rdi,r14
    0x2203815: call   QWORD PTR [rax+0xe8]
    0x220381b: mov    rdi,rbx
    0x220381e: mov    rsi,rax
    0x2203821: call   1ea7bc0 <GameCore::Definition::NamedDesert::SetNamedDesertType(char const*)@plt>
    0x2203826: mov    rax,rbx
    0x2203829: add    rsp,0x8
    0x220382d: pop    rbx
    0x220382e: pop    r14
    0x2203830: ret
    0x2203831: mov    r14,rax
    0x2203834: mov    rdi,rbx
    0x2203837: call   1e79f60 <operator delete(void*)@plt>
    0x220383c: mov    rdi,r14
    0x220383f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x22037a0";
}
// XP2 pending 0x2203850
const char * GameCore::Definition::NamedDesertCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x2203850: lea    rax,[rip+0xc3ac7b]        # 2e3e4d2 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x88b2>
    0x2203857: ret
    */
    throw "TODO: reconstruct 0x2203850";
}
// XP2 pending 0x2203860
const char * GameCore::Definition::NamedDesertCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x2203860: lea    rax,[rip+0xc3ac8d]        # 2e3e4f4 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x88d4>
    0x2203867: ret
    */
    throw "TODO: reconstruct 0x2203860";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::NamedDesertDesertCivilizationsPropertyBuilder
// XP2 pending 0x2299ef0
const char * GameCore::Definition::NamedDesertDesertCivilizationsPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2299ef0: lea    rax,[rip+0xbb7667]        # 2e5155e <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1b93e>
    0x2299ef7: ret
    */
    throw "TODO: reconstruct 0x2299ef0";
}
// XP2 pending 0x2299f30
void GameCore::Definition::NamedDesertDesertCivilizationsPropertyBuilder::AssignProperty(GameCore::Definition::NamedDesert * namedDesert, GameCore::Definition::CivilizationReferenceCollection && desertCivilizations) {
    /* XP2 assembly
    0x2299f30: jmp    1ef8990 <GameCore::Definition::NamedDesert::SetDesertCivilizations(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civilization>&&)@plt>
    */
    throw "TODO: reconstruct 0x2299f30";
}
#endif // XP2 scaffold
