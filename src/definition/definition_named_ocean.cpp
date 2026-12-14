
#if 0 // XP2 scaffold
// GameCore::Definition::NamedOcean
// XP2 pending 0x2240330
GameCore::Definition::NamedOcean::NamedOcean() {
    /* XP2 assembly
    0x2240330: push   r15
    0x2240332: push   r14
    0x2240334: push   rbx
    0x2240335: mov    rbx,rdi
    0x2240338: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x224033d: mov    rax,QWORD PTR [rip+0x18d37b4]        # 3b13af8 <vtable for GameCore::Definition::NamedOcean+0xed750>
    0x2240344: add    rax,0x10
    0x2240348: mov    QWORD PTR [rbx],rax
    0x224034b: lea    r14,[rbx+0x20]
    0x224034f: mov    rdi,r14
    0x2240352: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2240357: lea    rdi,[rbx+0x28]
    0x224035b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2240360: add    rbx,0x30
    0x2240364: mov    rdi,rbx
    0x2240367: pop    rbx
    0x2240368: pop    r14
    0x224036a: pop    r15
    0x224036c: jmp    1e71a00 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civilization>::DefinitionReferenceCollection()@plt>
    0x2240371: mov    r15,rax
    0x2240374: mov    rdi,r14
    0x2240377: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x224037c: jmp    2240381
    0x224037e: mov    r15,rax
    0x2240381: mov    rdi,rbx
    0x2240384: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2240389: mov    rdi,r15
    0x224038c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2240330";
}
// XP2 pending 0x227e430
GameCore::Definition::NamedOcean::~NamedOcean() {
    /* XP2 assembly
    0x227e430: push   rbx
    0x227e431: mov    rbx,rdi
    0x227e434: mov    rax,QWORD PTR [rip+0x18956bd]        # 3b13af8 <vtable for GameCore::Definition::NamedOcean+0xed750>
    0x227e43b: add    rax,0x10
    0x227e43f: mov    QWORD PTR [rbx],rax
    0x227e442: lea    rdi,[rbx+0x30]
    0x227e446: call   1eb4a40 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civilization>::~DefinitionReferenceCollection()@plt>
    0x227e44b: lea    rdi,[rbx+0x28]
    0x227e44f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227e454: lea    rdi,[rbx+0x20]
    0x227e458: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227e45d: mov    rdi,rbx
    0x227e460: pop    rbx
    0x227e461: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x227e430";
}
// XP2 pending 0x227e470
GameCore::Definition::NamedOcean::~NamedOcean() {
    /* XP2 assembly
    0x227e470: push   rbx
    0x227e471: mov    rbx,rdi
    0x227e474: call   1e115c0 <GameCore::Definition::NamedOcean::~NamedOcean()@plt>
    0x227e479: mov    rdi,rbx
    0x227e47c: pop    rbx
    0x227e47d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x227e470";
}
// XP2 pending 0x229a250
int32 GameCore::Definition::NamedOcean::GetDatabaseRowId() const {
    /* XP2 assembly
    0x229a250: mov    eax,DWORD PTR [rdi+0x10]
    0x229a253: ret
    */
    throw "TODO: reconstruct 0x229a250";
}
// XP2 pending 0x22403a0
void GameCore::Definition::NamedOcean::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x22403a0: mov    DWORD PTR [rdi+0x10],esi
    0x22403a3: ret
    */
    throw "TODO: reconstruct 0x22403a0";
}
// XP2 pending 0x22eafe0
void GameCore::Definition::NamedOcean::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22eafe0: mov    DWORD PTR [rdi+0x14],esi
    0x22eafe3: ret
    */
    throw "TODO: reconstruct 0x22eafe0";
}
// XP2 pending 0x231d210
const char * GameCore::Definition::NamedOcean::GetTypeName() const {
    /* XP2 assembly
    0x231d210: add    rdi,0x28
    0x231d214: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x231d210";
}
// XP2 pending 0x2203e30
void GameCore::Definition::NamedOcean::SetName(const char * name) {
    /* XP2 assembly
    0x2203e30: add    rdi,0x20
    0x2203e34: test   rsi,rsi
    0x2203e37: je     2203e3e
    0x2203e39: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2203e3e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x2203e30";
}
// XP2 pending 0x2203e50
void GameCore::Definition::NamedOcean::SetNamedOceanType(const char * namedOceanType) {
    /* XP2 assembly
    0x2203e50: push   r14
    0x2203e52: push   rbx
    0x2203e53: push   rax
    0x2203e54: mov    rbx,rsi
    0x2203e57: mov    r14,rdi
    0x2203e5a: lea    rdi,[r14+0x28]
    0x2203e5e: test   rbx,rbx
    0x2203e61: je     2203e75
    0x2203e63: mov    rsi,rbx
    0x2203e66: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2203e6b: mov    rdi,rbx
    0x2203e6e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2203e73: jmp    2203e7c
    0x2203e75: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x2203e7a: xor    eax,eax
    0x2203e7c: mov    DWORD PTR [r14+0x18],eax
    0x2203e80: add    rsp,0x8
    0x2203e84: pop    rbx
    0x2203e85: pop    r14
    0x2203e87: ret
    */
    throw "TODO: reconstruct 0x2203e50";
}
// XP2 pending 0x229a270
void GameCore::Definition::NamedOcean::SetOceanCivilizations(GameCore::Definition::CivilizationReferenceCollection && oceanCivilizations) {
    /* XP2 assembly
    0x229a270: add    rdi,0x30
    0x229a274: jmp    1ee3520 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civilization>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civilization>&&)@plt>
    */
    throw "TODO: reconstruct 0x229a270";
}
// XP2 pending 0x231d1e0
void GameCore::Definition::NamedOcean::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231d1e0: push   r14
    0x231d1e2: push   rbx
    0x231d1e3: push   rax
    0x231d1e4: mov    r14,rsi
    0x231d1e7: mov    rbx,rdi
    0x231d1ea: call   1f4ab20 <GameCore::Definition::NamedOcean::GetTypeName() const@plt>
    0x231d1ef: mov    rdi,rbx
    0x231d1f2: mov    rsi,r14
    0x231d1f5: mov    rdx,rax
    0x231d1f8: add    rsp,0x8
    0x231d1fc: pop    rbx
    0x231d1fd: pop    r14
    0x231d1ff: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    throw "TODO: reconstruct 0x231d1e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::NamedOceanCollectionBuilder
// XP2 pending 0x2203e90
GameCore::Definition::NamedOcean * GameCore::Definition::NamedOceanCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2203e90: push   r14
    0x2203e92: push   rbx
    0x2203e93: push   rax
    0x2203e94: mov    r14,rdi
    0x2203e97: mov    edi,0x48
    0x2203e9c: call   1e72570 <operator new(unsigned long)@plt>
    0x2203ea1: mov    rbx,rax
    0x2203ea4: xorps  xmm0,xmm0
    0x2203ea7: movaps XMMWORD PTR [rbx+0x30],xmm0
    0x2203eab: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x2203eaf: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x2203eb3: movaps XMMWORD PTR [rbx],xmm0
    0x2203eb6: mov    QWORD PTR [rbx+0x40],0x0
    0x2203ebe: mov    rdi,rbx
    0x2203ec1: call   1f81110 <GameCore::Definition::NamedOcean::NamedOcean()@plt>
    0x2203ec6: mov    rax,QWORD PTR [r14]
    0x2203ec9: xor    esi,esi
    0x2203ecb: mov    rdi,r14
    0x2203ece: call   QWORD PTR [rax+0xf8]
    0x2203ed4: mov    rdi,rbx
    0x2203ed7: mov    esi,eax
    0x2203ed9: call   1f58910 <GameCore::Definition::NamedOcean::SetDatabaseRowId(int)@plt>
    0x2203ede: mov    rax,QWORD PTR [r14]
    0x2203ee1: mov    esi,0x1
    0x2203ee6: mov    rdi,r14
    0x2203ee9: call   QWORD PTR [rax+0xe8]
    0x2203eef: mov    rdi,rbx
    0x2203ef2: mov    rsi,rax
    0x2203ef5: call   1e47a00 <GameCore::Definition::NamedOcean::SetName(char const*)@plt>
    0x2203efa: mov    rax,QWORD PTR [r14]
    0x2203efd: mov    esi,0x2
    0x2203f02: mov    rdi,r14
    0x2203f05: call   QWORD PTR [rax+0xe8]
    0x2203f0b: mov    rdi,rbx
    0x2203f0e: mov    rsi,rax
    0x2203f11: call   1f3f550 <GameCore::Definition::NamedOcean::SetNamedOceanType(char const*)@plt>
    0x2203f16: mov    rax,rbx
    0x2203f19: add    rsp,0x8
    0x2203f1d: pop    rbx
    0x2203f1e: pop    r14
    0x2203f20: ret
    0x2203f21: mov    r14,rax
    0x2203f24: mov    rdi,rbx
    0x2203f27: call   1e79f60 <operator delete(void*)@plt>
    0x2203f2c: mov    rdi,r14
    0x2203f2f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2203e90";
}
// XP2 pending 0x2203f40
const char * GameCore::Definition::NamedOceanCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x2203f40: lea    rax,[rip+0xc3a861]        # 2e3e7a8 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x8b88>
    0x2203f47: ret
    */
    throw "TODO: reconstruct 0x2203f40";
}
// XP2 pending 0x2203f50
const char * GameCore::Definition::NamedOceanCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x2203f50: lea    rax,[rip+0xc3a872]        # 2e3e7c9 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x8ba9>
    0x2203f57: ret
    */
    throw "TODO: reconstruct 0x2203f50";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::NamedOceanOceanCivilizationsPropertyBuilder
// XP2 pending 0x229a220
const char * GameCore::Definition::NamedOceanOceanCivilizationsPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x229a220: lea    rax,[rip+0xbb7817]        # 2e51a3e <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1be1e>
    0x229a227: ret
    */
    throw "TODO: reconstruct 0x229a220";
}
// XP2 pending 0x229a260
void GameCore::Definition::NamedOceanOceanCivilizationsPropertyBuilder::AssignProperty(GameCore::Definition::NamedOcean * namedOcean, GameCore::Definition::CivilizationReferenceCollection && oceanCivilizations) {
    /* XP2 assembly
    0x229a260: jmp    1e4daf0 <GameCore::Definition::NamedOcean::SetOceanCivilizations(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civilization>&&)@plt>
    */
    throw "TODO: reconstruct 0x229a260";
}
#endif // XP2 scaffold
