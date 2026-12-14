
#if 0 // XP2 scaffold
// GameCore::Definition::TerrainClass
// XP2 pending 0x2272630
GameCore::Definition::TerrainClass::TerrainClass() {
    /* XP2 assembly
    0x2272630: push   r15
    0x2272632: push   r14
    0x2272634: push   rbx
    0x2272635: mov    rbx,rdi
    0x2272638: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x227263d: mov    rax,QWORD PTR [rip+0x18a2384]        # 3b149c8 <vtable for GameCore::Definition::TerrainClass+0xece20>
    0x2272644: add    rax,0x10
    0x2272648: mov    QWORD PTR [rbx],rax
    0x227264b: lea    r14,[rbx+0x20]
    0x227264f: mov    rdi,r14
    0x2272652: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2272657: lea    rdi,[rbx+0x28]
    0x227265b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2272660: add    rbx,0x30
    0x2272664: mov    rdi,rbx
    0x2272667: pop    rbx
    0x2272668: pop    r14
    0x227266a: pop    r15
    0x227266c: jmp    1fa5ce0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain>::DefinitionReferenceCollection()@plt>
    0x2272671: mov    r15,rax
    0x2272674: mov    rdi,r14
    0x2272677: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227267c: jmp    2272681
    0x227267e: mov    r15,rax
    0x2272681: mov    rdi,rbx
    0x2272684: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2272689: mov    rdi,r15
    0x227268c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2272630";
}
// XP2 pending 0x2280e20
GameCore::Definition::TerrainClass::~TerrainClass() {
    /* XP2 assembly
    0x2280e20: push   rbx
    0x2280e21: mov    rbx,rdi
    0x2280e24: mov    rax,QWORD PTR [rip+0x1893b9d]        # 3b149c8 <vtable for GameCore::Definition::TerrainClass+0xece20>
    0x2280e2b: add    rax,0x10
    0x2280e2f: mov    QWORD PTR [rbx],rax
    0x2280e32: lea    rdi,[rbx+0x30]
    0x2280e36: call   1e5b120 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain>::~DefinitionReferenceCollection()@plt>
    0x2280e3b: lea    rdi,[rbx+0x28]
    0x2280e3f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2280e44: lea    rdi,[rbx+0x20]
    0x2280e48: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2280e4d: mov    rdi,rbx
    0x2280e50: pop    rbx
    0x2280e51: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x2280e20";
}
// XP2 pending 0x2280e60
GameCore::Definition::TerrainClass::~TerrainClass() {
    /* XP2 assembly
    0x2280e60: push   rbx
    0x2280e61: mov    rbx,rdi
    0x2280e64: call   1ee60d0 <GameCore::Definition::TerrainClass::~TerrainClass()@plt>
    0x2280e69: mov    rdi,rbx
    0x2280e6c: pop    rbx
    0x2280e6d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2280e60";
}
// XP2 pending 0x2322c90
int32 GameCore::Definition::TerrainClass::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2322c90: mov    eax,DWORD PTR [rdi+0x10]
    0x2322c93: ret
    */
    throw "TODO: reconstruct 0x2322c90";
}
// XP2 pending 0x22726a0
void GameCore::Definition::TerrainClass::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x22726a0: mov    DWORD PTR [rdi+0x10],esi
    0x22726a3: ret
    */
    throw "TODO: reconstruct 0x22726a0";
}
// XP2 pending 0x230bfc0
void GameCore::Definition::TerrainClass::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x230bfc0: mov    DWORD PTR [rdi+0x14],esi
    0x230bfc3: ret
    */
    throw "TODO: reconstruct 0x230bfc0";
}
// XP2 pending 0x295bc90
const char * GameCore::Definition::TerrainClass::GetName() const {
    /* XP2 assembly
    0x295bc90: add    rdi,0x20
    0x295bc94: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x295bc90";
}
// XP2 pending 0x2219e90
void GameCore::Definition::TerrainClass::SetName(const char * name) {
    /* XP2 assembly
    0x2219e90: push   r14
    0x2219e92: push   rbx
    0x2219e93: push   rax
    0x2219e94: mov    rbx,rsi
    0x2219e97: mov    r14,rdi
    0x2219e9a: lea    rdi,[r14+0x20]
    0x2219e9e: test   rbx,rbx
    0x2219ea1: je     2219eb5
    0x2219ea3: mov    rsi,rbx
    0x2219ea6: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2219eab: mov    rdi,rbx
    0x2219eae: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2219eb3: jmp    2219ebc
    0x2219eb5: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x2219eba: xor    eax,eax
    0x2219ebc: mov    DWORD PTR [r14+0x18],eax
    0x2219ec0: add    rsp,0x8
    0x2219ec4: pop    rbx
    0x2219ec5: pop    r14
    0x2219ec7: ret
    */
    throw "TODO: reconstruct 0x2219e90";
}
// XP2 pending 0x2219ed0
void GameCore::Definition::TerrainClass::SetTerrainClassType(const char * terrainClassType) {
    /* XP2 assembly
    0x2219ed0: push   r14
    0x2219ed2: push   rbx
    0x2219ed3: push   rax
    0x2219ed4: mov    rbx,rsi
    0x2219ed7: mov    r14,rdi
    0x2219eda: lea    rdi,[r14+0x28]
    0x2219ede: test   rbx,rbx
    0x2219ee1: je     2219ef5
    0x2219ee3: mov    rsi,rbx
    0x2219ee6: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2219eeb: mov    rdi,rbx
    0x2219eee: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2219ef3: jmp    2219efc
    0x2219ef5: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x2219efa: xor    eax,eax
    0x2219efc: mov    DWORD PTR [r14+0x1c],eax
    0x2219f00: add    rsp,0x8
    0x2219f04: pop    rbx
    0x2219f05: pop    r14
    0x2219f07: ret
    */
    throw "TODO: reconstruct 0x2219ed0";
}
// XP2 pending 0x23232b0
void GameCore::Definition::TerrainClass::SetTerrains(GameCore::Definition::TerrainReferenceCollection && terrains) {
    /* XP2 assembly
    0x23232b0: add    rdi,0x30
    0x23232b4: jmp    1f3af90 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain>&&)@plt>
    */
    throw "TODO: reconstruct 0x23232b0";
}
// XP2 pending 0x231ea00
void GameCore::Definition::TerrainClass::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231ea00: push   r14
    0x231ea02: push   rbx
    0x231ea03: push   rax
    0x231ea04: mov    r14,rsi
    0x231ea07: mov    rbx,rdi
    0x231ea0a: call   1f163c0 <GameCore::Definition::TerrainClass::GetTypeName() const@plt>
    0x231ea0f: mov    rdi,rbx
    0x231ea12: mov    rsi,r14
    0x231ea15: mov    rdx,rax
    0x231ea18: add    rsp,0x8
    0x231ea1c: pop    rbx
    0x231ea1d: pop    r14
    0x231ea1f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    throw "TODO: reconstruct 0x231ea00";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::TerrainClassCollectionBuilder
// XP2 pending 0x2219f10
GameCore::Definition::TerrainClass * GameCore::Definition::TerrainClassCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2219f10: push   r14
    0x2219f12: push   rbx
    0x2219f13: push   rax
    0x2219f14: mov    r14,rdi
    0x2219f17: mov    edi,0x48
    0x2219f1c: call   1e72570 <operator new(unsigned long)@plt>
    0x2219f21: mov    rbx,rax
    0x2219f24: xorps  xmm0,xmm0
    0x2219f27: movaps XMMWORD PTR [rbx+0x30],xmm0
    0x2219f2b: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x2219f2f: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x2219f33: movaps XMMWORD PTR [rbx],xmm0
    0x2219f36: mov    QWORD PTR [rbx+0x40],0x0
    0x2219f3e: mov    rdi,rbx
    0x2219f41: call   1ede6e0 <GameCore::Definition::TerrainClass::TerrainClass()@plt>
    0x2219f46: mov    rax,QWORD PTR [r14]
    0x2219f49: xor    esi,esi
    0x2219f4b: mov    rdi,r14
    0x2219f4e: call   QWORD PTR [rax+0xf8]
    0x2219f54: mov    rdi,rbx
    0x2219f57: mov    esi,eax
    0x2219f59: call   1fa8aa0 <GameCore::Definition::TerrainClass::SetDatabaseRowId(int)@plt>
    0x2219f5e: mov    rax,QWORD PTR [r14]
    0x2219f61: mov    esi,0x1
    0x2219f66: mov    rdi,r14
    0x2219f69: call   QWORD PTR [rax+0xe8]
    0x2219f6f: mov    rdi,rbx
    0x2219f72: mov    rsi,rax
    0x2219f75: call   1f31730 <GameCore::Definition::TerrainClass::SetName(char const*)@plt>
    0x2219f7a: mov    rax,QWORD PTR [r14]
    0x2219f7d: mov    esi,0x2
    0x2219f82: mov    rdi,r14
    0x2219f85: call   QWORD PTR [rax+0xe8]
    0x2219f8b: mov    rdi,rbx
    0x2219f8e: mov    rsi,rax
    0x2219f91: call   1e5ea40 <GameCore::Definition::TerrainClass::SetTerrainClassType(char const*)@plt>
    0x2219f96: mov    rax,rbx
    0x2219f99: add    rsp,0x8
    0x2219f9d: pop    rbx
    0x2219f9e: pop    r14
    0x2219fa0: ret
    0x2219fa1: mov    r14,rax
    0x2219fa4: mov    rdi,rbx
    0x2219fa7: call   1e79f60 <operator delete(void*)@plt>
    0x2219fac: mov    rdi,r14
    0x2219faf: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2219f10";
}
// XP2 pending 0x2219fc0
const char * GameCore::Definition::TerrainClassCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x2219fc0: lea    rax,[rip+0xc28369]        # 2e42330 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xc710>
    0x2219fc7: ret
    */
    throw "TODO: reconstruct 0x2219fc0";
}
// XP2 pending 0x2219fd0
const char * GameCore::Definition::TerrainClassCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x2219fd0: lea    rax,[rip+0xc2837d]        # 2e42354 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xc734>
    0x2219fd7: ret
    */
    throw "TODO: reconstruct 0x2219fd0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::TerrainClassTerrainsPropertyBuilder
// XP2 pending 0x2323290
const char * GameCore::Definition::TerrainClassTerrainsPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2323290: lea    rax,[rip+0xb33e62]        # 2e570f9 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x214d9>
    0x2323297: ret
    */
    throw "TODO: reconstruct 0x2323290";
}
// XP2 pending 0x23232a0
void GameCore::Definition::TerrainClassTerrainsPropertyBuilder::AssignProperty(GameCore::Definition::TerrainClass * terrainClass, GameCore::Definition::TerrainReferenceCollection && terrains) {
    /* XP2 assembly
    0x23232a0: jmp    1f7b060 <GameCore::Definition::TerrainClass::SetTerrains(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain>&&)@plt>
    */
    throw "TODO: reconstruct 0x23232a0";
}
#endif // XP2 scaffold
