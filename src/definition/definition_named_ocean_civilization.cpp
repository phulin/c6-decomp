
#if 0 // XP2 scaffold
// GameCore::Definition::NamedOceanCivilization
// XP2 pending 0x22404e0
GameCore::Definition::NamedOceanCivilization::NamedOceanCivilization() {
    /* XP2 assembly
    0x22404e0: push   r15
    0x22404e2: push   r14
    0x22404e4: push   rbx
    0x22404e5: mov    rbx,rdi
    0x22404e8: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x22404ed: mov    rax,QWORD PTR [rip+0x18d69fc]        # 3b16ef0 <vtable for GameCore::Definition::NamedOceanCivilization+0xf0b08>
    0x22404f4: add    rax,0x10
    0x22404f8: mov    QWORD PTR [rbx],rax
    0x22404fb: lea    r14,[rbx+0x18]
    0x22404ff: mov    rdi,r14
    0x2240502: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2240507: lea    rdi,[rbx+0x20]
    0x224050b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2240510: pop    rbx
    0x2240511: pop    r14
    0x2240513: pop    r15
    0x2240515: ret
    0x2240516: mov    r15,rax
    0x2240519: mov    rdi,r14
    0x224051c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2240521: jmp    2240526
    0x2240523: mov    r15,rax
    0x2240526: mov    rdi,rbx
    0x2240529: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x224052e: mov    rdi,r15
    0x2240531: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x22404e0";
}
// XP2 pending 0x227e490
GameCore::Definition::NamedOceanCivilization::~NamedOceanCivilization() {
    /* XP2 assembly
    0x227e490: push   rbx
    0x227e491: mov    rbx,rdi
    0x227e494: mov    rax,QWORD PTR [rip+0x1898a55]        # 3b16ef0 <vtable for GameCore::Definition::NamedOceanCivilization+0xf0b08>
    0x227e49b: add    rax,0x10
    0x227e49f: mov    QWORD PTR [rbx],rax
    0x227e4a2: lea    rdi,[rbx+0x20]
    0x227e4a6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227e4ab: lea    rdi,[rbx+0x18]
    0x227e4af: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227e4b4: mov    rdi,rbx
    0x227e4b7: pop    rbx
    0x227e4b8: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x227e490";
}
// XP2 pending 0x227e4c0
GameCore::Definition::NamedOceanCivilization::~NamedOceanCivilization() {
    /* XP2 assembly
    0x227e4c0: push   rbx
    0x227e4c1: mov    rbx,rdi
    0x227e4c4: call   1e7ee20 <GameCore::Definition::NamedOceanCivilization::~NamedOceanCivilization()@plt>
    0x227e4c9: mov    rdi,rbx
    0x227e4cc: pop    rbx
    0x227e4cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x227e4c0";
}
// XP2 pending 0x229a2b0
int32 GameCore::Definition::NamedOceanCivilization::GetDatabaseRowId() const {
    /* XP2 assembly
    0x229a2b0: mov    eax,DWORD PTR [rdi+0x10]
    0x229a2b3: ret
    */
    throw "TODO: reconstruct 0x229a2b0";
}
// XP2 pending 0x2240540
void GameCore::Definition::NamedOceanCivilization::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x2240540: mov    DWORD PTR [rdi+0x10],esi
    0x2240543: ret
    */
    throw "TODO: reconstruct 0x2240540";
}
// XP2 pending 0x22eb7f0
void GameCore::Definition::NamedOceanCivilization::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22eb7f0: mov    DWORD PTR [rdi+0x14],esi
    0x22eb7f3: ret
    */
    throw "TODO: reconstruct 0x22eb7f0";
}
// XP2 pending 0x2203f70
void GameCore::Definition::NamedOceanCivilization::SetCivilizationType(const char * civilizationType) {
    /* XP2 assembly
    0x2203f70: add    rdi,0x18
    0x2203f74: test   rsi,rsi
    0x2203f77: je     2203f7e
    0x2203f79: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2203f7e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x2203f70";
}
// XP2 pending 0x2203f90
void GameCore::Definition::NamedOceanCivilization::SetNamedOceanType(const char * namedOceanType) {
    /* XP2 assembly
    0x2203f90: add    rdi,0x20
    0x2203f94: test   rsi,rsi
    0x2203f97: je     2203f9e
    0x2203f99: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2203f9e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x2203f90";
}
// XP2 pending 0x229a320
void GameCore::Definition::NamedOceanCivilization::SetNamedOceanReference(const GameCore::Definition::NamedOcean * namedOceanReference) {
    /* XP2 assembly
    0x229a320: mov    QWORD PTR [rdi+0x28],rsi
    0x229a324: ret
    */
    throw "TODO: reconstruct 0x229a320";
}
// XP2 pending 0x231d220
void GameCore::Definition::NamedOceanCivilization::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231d220: ret
    */
    throw "TODO: reconstruct 0x231d220";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::NamedOceanCivilizationCollectionBuilder
// XP2 pending 0x2203fb0
GameCore::Definition::NamedOceanCivilization * GameCore::Definition::NamedOceanCivilizationCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2203fb0: push   r14
    0x2203fb2: push   rbx
    0x2203fb3: push   rax
    0x2203fb4: mov    r14,rdi
    0x2203fb7: mov    edi,0x30
    0x2203fbc: call   1e72570 <operator new(unsigned long)@plt>
    0x2203fc1: mov    rbx,rax
    0x2203fc4: xorps  xmm0,xmm0
    0x2203fc7: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x2203fcb: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x2203fcf: movaps XMMWORD PTR [rbx],xmm0
    0x2203fd2: mov    rdi,rbx
    0x2203fd5: call   1ecb040 <GameCore::Definition::NamedOceanCivilization::NamedOceanCivilization()@plt>
    0x2203fda: mov    rax,QWORD PTR [r14]
    0x2203fdd: xor    esi,esi
    0x2203fdf: mov    rdi,r14
    0x2203fe2: call   QWORD PTR [rax+0xf8]
    0x2203fe8: mov    rdi,rbx
    0x2203feb: mov    esi,eax
    0x2203fed: call   1f3bd60 <GameCore::Definition::NamedOceanCivilization::SetDatabaseRowId(int)@plt>
    0x2203ff2: mov    rax,QWORD PTR [r14]
    0x2203ff5: mov    esi,0x1
    0x2203ffa: mov    rdi,r14
    0x2203ffd: call   QWORD PTR [rax+0xe8]
    0x2204003: mov    rdi,rbx
    0x2204006: mov    rsi,rax
    0x2204009: call   1eacc50 <GameCore::Definition::NamedOceanCivilization::SetCivilizationType(char const*)@plt>
    0x220400e: mov    rax,QWORD PTR [r14]
    0x2204011: mov    esi,0x2
    0x2204016: mov    rdi,r14
    0x2204019: call   QWORD PTR [rax+0xe8]
    0x220401f: mov    rdi,rbx
    0x2204022: mov    rsi,rax
    0x2204025: call   1ec8b30 <GameCore::Definition::NamedOceanCivilization::SetNamedOceanType(char const*)@plt>
    0x220402a: mov    rax,rbx
    0x220402d: add    rsp,0x8
    0x2204031: pop    rbx
    0x2204032: pop    r14
    0x2204034: ret
    0x2204035: mov    r14,rax
    0x2204038: mov    rdi,rbx
    0x220403b: call   1e79f60 <operator delete(void*)@plt>
    0x2204040: mov    rdi,r14
    0x2204043: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2203fb0";
}
// XP2 pending 0x2204050
const char * GameCore::Definition::NamedOceanCivilizationCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x2204050: lea    rax,[rip+0xc3a7b5]        # 2e3e80c <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x8bec>
    0x2204057: ret
    */
    throw "TODO: reconstruct 0x2204050";
}
// XP2 pending 0x2204060
const char * GameCore::Definition::NamedOceanCivilizationCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x2204060: lea    rax,[rip+0xc3a7d2]        # 2e3e839 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x8c19>
    0x2204067: ret
    */
    throw "TODO: reconstruct 0x2204060";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::NamedOceanCivilizationNamedOceanReferencePropertyBuilder
// XP2 pending 0x229a280
const char * GameCore::Definition::NamedOceanCivilizationNamedOceanReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x229a280: lea    rax,[rip+0xbb78a5]        # 2e51b2c <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1bf0c>
    0x229a287: ret
    */
    throw "TODO: reconstruct 0x229a280";
}
// XP2 pending 0x229a310
void GameCore::Definition::NamedOceanCivilizationNamedOceanReferencePropertyBuilder::AssignProperty(GameCore::Definition::NamedOceanCivilization * namedOceanCivilization, const GameCore::Definition::NamedOcean * namedOceanReference) {
    /* XP2 assembly
    0x229a310: jmp    1e80380 <GameCore::Definition::NamedOceanCivilization::SetNamedOceanReference(GameCore::Definition::NamedOcean const*)@plt>
    */
    throw "TODO: reconstruct 0x229a310";
}
#endif // XP2 scaffold
