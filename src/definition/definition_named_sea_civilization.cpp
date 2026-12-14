
#if 0 // XP2 scaffold
// GameCore::Definition::NamedSeaCivilization
// XP2 pending 0x2240b20
GameCore::Definition::NamedSeaCivilization::NamedSeaCivilization() {
    /* XP2 assembly
    0x2240b20: push   r15
    0x2240b22: push   r14
    0x2240b24: push   rbx
    0x2240b25: mov    rbx,rdi
    0x2240b28: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2240b2d: mov    rax,QWORD PTR [rip+0x18cd784]        # 3b0e2b8 <vtable for GameCore::Definition::NamedSeaCivilization+0xe7dd0>
    0x2240b34: add    rax,0x10
    0x2240b38: mov    QWORD PTR [rbx],rax
    0x2240b3b: lea    r14,[rbx+0x18]
    0x2240b3f: mov    rdi,r14
    0x2240b42: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2240b47: lea    rdi,[rbx+0x20]
    0x2240b4b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2240b50: pop    rbx
    0x2240b51: pop    r14
    0x2240b53: pop    r15
    0x2240b55: ret
    0x2240b56: mov    r15,rax
    0x2240b59: mov    rdi,r14
    0x2240b5c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2240b61: jmp    2240b66
    0x2240b63: mov    r15,rax
    0x2240b66: mov    rdi,rbx
    0x2240b69: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2240b6e: mov    rdi,r15
    0x2240b71: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2240b20";
}
// XP2 pending 0x227e5f0
GameCore::Definition::NamedSeaCivilization::~NamedSeaCivilization() {
    /* XP2 assembly
    0x227e5f0: push   rbx
    0x227e5f1: mov    rbx,rdi
    0x227e5f4: mov    rax,QWORD PTR [rip+0x188fcbd]        # 3b0e2b8 <vtable for GameCore::Definition::NamedSeaCivilization+0xe7dd0>
    0x227e5fb: add    rax,0x10
    0x227e5ff: mov    QWORD PTR [rbx],rax
    0x227e602: lea    rdi,[rbx+0x20]
    0x227e606: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227e60b: lea    rdi,[rbx+0x18]
    0x227e60f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227e614: mov    rdi,rbx
    0x227e617: pop    rbx
    0x227e618: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x227e5f0";
}
// XP2 pending 0x227e620
GameCore::Definition::NamedSeaCivilization::~NamedSeaCivilization() {
    /* XP2 assembly
    0x227e620: push   rbx
    0x227e621: mov    rbx,rdi
    0x227e624: call   1f8ce40 <GameCore::Definition::NamedSeaCivilization::~NamedSeaCivilization()@plt>
    0x227e629: mov    rdi,rbx
    0x227e62c: pop    rbx
    0x227e62d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x227e620";
}
// XP2 pending 0x229a4d0
int32 GameCore::Definition::NamedSeaCivilization::GetDatabaseRowId() const {
    /* XP2 assembly
    0x229a4d0: mov    eax,DWORD PTR [rdi+0x10]
    0x229a4d3: ret
    */
    throw "TODO: reconstruct 0x229a4d0";
}
// XP2 pending 0x2240b80
void GameCore::Definition::NamedSeaCivilization::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x2240b80: mov    DWORD PTR [rdi+0x10],esi
    0x2240b83: ret
    */
    throw "TODO: reconstruct 0x2240b80";
}
// XP2 pending 0x22ece50
void GameCore::Definition::NamedSeaCivilization::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22ece50: mov    DWORD PTR [rdi+0x14],esi
    0x22ece53: ret
    */
    throw "TODO: reconstruct 0x22ece50";
}
// XP2 pending 0x2204410
void GameCore::Definition::NamedSeaCivilization::SetCivilizationType(const char * civilizationType) {
    /* XP2 assembly
    0x2204410: add    rdi,0x18
    0x2204414: test   rsi,rsi
    0x2204417: je     220441e
    0x2204419: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x220441e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x2204410";
}
// XP2 pending 0x2204430
void GameCore::Definition::NamedSeaCivilization::SetNamedSeaType(const char * namedSeaType) {
    /* XP2 assembly
    0x2204430: add    rdi,0x20
    0x2204434: test   rsi,rsi
    0x2204437: je     220443e
    0x2204439: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x220443e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x2204430";
}
// XP2 pending 0x229a540
void GameCore::Definition::NamedSeaCivilization::SetNamedSeaReference(const GameCore::Definition::NamedSea * namedSeaReference) {
    /* XP2 assembly
    0x229a540: mov    QWORD PTR [rdi+0x28],rsi
    0x229a544: ret
    */
    throw "TODO: reconstruct 0x229a540";
}
// XP2 pending 0x231d2c0
void GameCore::Definition::NamedSeaCivilization::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231d2c0: ret
    */
    throw "TODO: reconstruct 0x231d2c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::NamedSeaCivilizationCollectionBuilder
// XP2 pending 0x2204450
GameCore::Definition::NamedSeaCivilization * GameCore::Definition::NamedSeaCivilizationCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2204450: push   r14
    0x2204452: push   rbx
    0x2204453: push   rax
    0x2204454: mov    r14,rdi
    0x2204457: mov    edi,0x30
    0x220445c: call   1e72570 <operator new(unsigned long)@plt>
    0x2204461: mov    rbx,rax
    0x2204464: xorps  xmm0,xmm0
    0x2204467: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x220446b: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x220446f: movaps XMMWORD PTR [rbx],xmm0
    0x2204472: mov    rdi,rbx
    0x2204475: call   1f9c450 <GameCore::Definition::NamedSeaCivilization::NamedSeaCivilization()@plt>
    0x220447a: mov    rax,QWORD PTR [r14]
    0x220447d: xor    esi,esi
    0x220447f: mov    rdi,r14
    0x2204482: call   QWORD PTR [rax+0xf8]
    0x2204488: mov    rdi,rbx
    0x220448b: mov    esi,eax
    0x220448d: call   1ecfda0 <GameCore::Definition::NamedSeaCivilization::SetDatabaseRowId(int)@plt>
    0x2204492: mov    rax,QWORD PTR [r14]
    0x2204495: mov    esi,0x1
    0x220449a: mov    rdi,r14
    0x220449d: call   QWORD PTR [rax+0xe8]
    0x22044a3: mov    rdi,rbx
    0x22044a6: mov    rsi,rax
    0x22044a9: call   1f3cde0 <GameCore::Definition::NamedSeaCivilization::SetCivilizationType(char const*)@plt>
    0x22044ae: mov    rax,QWORD PTR [r14]
    0x22044b1: mov    esi,0x2
    0x22044b6: mov    rdi,r14
    0x22044b9: call   QWORD PTR [rax+0xe8]
    0x22044bf: mov    rdi,rbx
    0x22044c2: mov    rsi,rax
    0x22044c5: call   1fa9470 <GameCore::Definition::NamedSeaCivilization::SetNamedSeaType(char const*)@plt>
    0x22044ca: mov    rax,rbx
    0x22044cd: add    rsp,0x8
    0x22044d1: pop    rbx
    0x22044d2: pop    r14
    0x22044d4: ret
    0x22044d5: mov    r14,rax
    0x22044d8: mov    rdi,rbx
    0x22044db: call   1e79f60 <operator delete(void*)@plt>
    0x22044e0: mov    rdi,r14
    0x22044e3: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2204450";
}
// XP2 pending 0x22044f0
const char * GameCore::Definition::NamedSeaCivilizationCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x22044f0: lea    rax,[rip+0xc3a4e7]        # 2e3e9de <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x8dbe>
    0x22044f7: ret
    */
    throw "TODO: reconstruct 0x22044f0";
}
// XP2 pending 0x2204500
const char * GameCore::Definition::NamedSeaCivilizationCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x2204500: lea    rax,[rip+0xc3a502]        # 2e3ea09 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x8de9>
    0x2204507: ret
    */
    throw "TODO: reconstruct 0x2204500";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::NamedSeaCivilizationNamedSeaReferencePropertyBuilder
// XP2 pending 0x229a4a0
const char * GameCore::Definition::NamedSeaCivilizationNamedSeaReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x229a4a0: lea    rax,[rip+0xbb79ad]        # 2e51e54 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1c234>
    0x229a4a7: ret
    */
    throw "TODO: reconstruct 0x229a4a0";
}
// XP2 pending 0x229a530
void GameCore::Definition::NamedSeaCivilizationNamedSeaReferencePropertyBuilder::AssignProperty(GameCore::Definition::NamedSeaCivilization * namedSeaCivilization, const GameCore::Definition::NamedSea * namedSeaReference) {
    /* XP2 assembly
    0x229a530: jmp    1f7d650 <GameCore::Definition::NamedSeaCivilization::SetNamedSeaReference(GameCore::Definition::NamedSea const*)@plt>
    */
    throw "TODO: reconstruct 0x229a530";
}
#endif // XP2 scaffold
