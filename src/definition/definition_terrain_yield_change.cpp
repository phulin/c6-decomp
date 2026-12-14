
#if 0 // XP2 scaffold
// GameCore::Definition::Terrain_YieldChange
// XP2 pending 0x22727e0
GameCore::Definition::Terrain_YieldChange::Terrain_YieldChange() {
    /* XP2 assembly
    0x22727e0: push   r15
    0x22727e2: push   r14
    0x22727e4: push   rbx
    0x22727e5: mov    rbx,rdi
    0x22727e8: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x22727ed: mov    rax,QWORD PTR [rip+0x18a7bd4]        # 3b1a3c8 <vtable for GameCore::Definition::Terrain_YieldChange+0xf27e0>
    0x22727f4: add    rax,0x10
    0x22727f8: mov    QWORD PTR [rbx],rax
    0x22727fb: lea    r14,[rbx+0x28]
    0x22727ff: mov    rdi,r14
    0x2272802: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2272807: lea    rdi,[rbx+0x30]
    0x227280b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2272810: pop    rbx
    0x2272811: pop    r14
    0x2272813: pop    r15
    0x2272815: ret
    0x2272816: mov    r15,rax
    0x2272819: mov    rdi,r14
    0x227281c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2272821: jmp    2272826
    0x2272823: mov    r15,rax
    0x2272826: mov    rdi,rbx
    0x2272829: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x227282e: mov    rdi,r15
    0x2272831: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x22727e0";
}
// XP2 pending 0x2280e80
GameCore::Definition::Terrain_YieldChange::~Terrain_YieldChange() {
    /* XP2 assembly
    0x2280e80: push   rbx
    0x2280e81: mov    rbx,rdi
    0x2280e84: mov    rax,QWORD PTR [rip+0x189953d]        # 3b1a3c8 <vtable for GameCore::Definition::Terrain_YieldChange+0xf27e0>
    0x2280e8b: add    rax,0x10
    0x2280e8f: mov    QWORD PTR [rbx],rax
    0x2280e92: lea    rdi,[rbx+0x30]
    0x2280e96: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2280e9b: lea    rdi,[rbx+0x28]
    0x2280e9f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2280ea4: mov    rdi,rbx
    0x2280ea7: pop    rbx
    0x2280ea8: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x2280e80";
}
// XP2 pending 0x2280eb0
GameCore::Definition::Terrain_YieldChange::~Terrain_YieldChange() {
    /* XP2 assembly
    0x2280eb0: push   rbx
    0x2280eb1: mov    rbx,rdi
    0x2280eb4: call   1ed5d40 <GameCore::Definition::Terrain_YieldChange::~Terrain_YieldChange()@plt>
    0x2280eb9: mov    rdi,rbx
    0x2280ebc: pop    rbx
    0x2280ebd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2280eb0";
}
// XP2 pending 0x23232d0
int32 GameCore::Definition::Terrain_YieldChange::GetDatabaseRowId() const {
    /* XP2 assembly
    0x23232d0: mov    eax,DWORD PTR [rdi+0x10]
    0x23232d3: ret
    */
    throw "TODO: reconstruct 0x23232d0";
}
// XP2 pending 0x2272840
void GameCore::Definition::Terrain_YieldChange::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x2272840: mov    DWORD PTR [rdi+0x10],esi
    0x2272843: ret
    */
    throw "TODO: reconstruct 0x2272840";
}
// XP2 pending 0x230bca0
void GameCore::Definition::Terrain_YieldChange::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x230bca0: mov    DWORD PTR [rdi+0x14],esi
    0x230bca3: ret
    */
    throw "TODO: reconstruct 0x230bca0";
}
// XP2 pending 0x2219fe0
void GameCore::Definition::Terrain_YieldChange::SetTerrainType(const char * terrainType) {
    /* XP2 assembly
    0x2219fe0: push   r14
    0x2219fe2: push   rbx
    0x2219fe3: push   rax
    0x2219fe4: mov    rbx,rsi
    0x2219fe7: mov    r14,rdi
    0x2219fea: lea    rdi,[r14+0x28]
    0x2219fee: test   rbx,rbx
    0x2219ff1: je     221a005
    0x2219ff3: mov    rsi,rbx
    0x2219ff6: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2219ffb: mov    rdi,rbx
    0x2219ffe: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x221a003: jmp    221a00c
    0x221a005: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x221a00a: xor    eax,eax
    0x221a00c: mov    DWORD PTR [r14+0x18],eax
    0x221a010: add    rsp,0x8
    0x221a014: pop    rbx
    0x221a015: pop    r14
    0x221a017: ret
    */
    throw "TODO: reconstruct 0x2219fe0";
}
// XP2 pending 0x2272850
void GameCore::Definition::Terrain_YieldChange::SetYieldChange(int32 yieldChange) {
    /* XP2 assembly
    0x2272850: mov    DWORD PTR [rdi+0x20],esi
    0x2272853: ret
    */
    throw "TODO: reconstruct 0x2272850";
}
// XP2 pending 0x221a020
void GameCore::Definition::Terrain_YieldChange::SetYieldType(const char * yieldType) {
    /* XP2 assembly
    0x221a020: push   r14
    0x221a022: push   rbx
    0x221a023: push   rax
    0x221a024: mov    rbx,rsi
    0x221a027: mov    r14,rdi
    0x221a02a: lea    rdi,[r14+0x30]
    0x221a02e: test   rbx,rbx
    0x221a031: je     221a045
    0x221a033: mov    rsi,rbx
    0x221a036: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221a03b: mov    rdi,rbx
    0x221a03e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x221a043: jmp    221a04c
    0x221a045: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x221a04a: xor    eax,eax
    0x221a04c: mov    DWORD PTR [r14+0x1c],eax
    0x221a050: add    rsp,0x8
    0x221a054: pop    rbx
    0x221a055: pop    r14
    0x221a057: ret
    */
    throw "TODO: reconstruct 0x221a020";
}
// XP2 pending 0x23232f0
void GameCore::Definition::Terrain_YieldChange::SetYieldReference(const GameCore::Definition::Yield * yieldReference) {
    /* XP2 assembly
    0x23232f0: mov    QWORD PTR [rdi+0x38],rsi
    0x23232f4: ret
    */
    throw "TODO: reconstruct 0x23232f0";
}
// XP2 pending 0x231e9d0
void GameCore::Definition::Terrain_YieldChange::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231e9d0: ret
    */
    throw "TODO: reconstruct 0x231e9d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Terrain_YieldChangeCollectionBuilder
// XP2 pending 0x221a060
GameCore::Definition::Terrain_YieldChange * GameCore::Definition::Terrain_YieldChangeCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x221a060: push   r14
    0x221a062: push   rbx
    0x221a063: push   rax
    0x221a064: mov    r14,rdi
    0x221a067: mov    edi,0x40
    0x221a06c: call   1e72570 <operator new(unsigned long)@plt>
    0x221a071: mov    rbx,rax
    0x221a074: xorps  xmm0,xmm0
    0x221a077: movaps XMMWORD PTR [rbx+0x30],xmm0
    0x221a07b: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x221a07f: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x221a083: movaps XMMWORD PTR [rbx],xmm0
    0x221a086: mov    rdi,rbx
    0x221a089: call   1ef7190 <GameCore::Definition::Terrain_YieldChange::Terrain_YieldChange()@plt>
    0x221a08e: mov    rax,QWORD PTR [r14]
    0x221a091: xor    esi,esi
    0x221a093: mov    rdi,r14
    0x221a096: call   QWORD PTR [rax+0xf8]
    0x221a09c: mov    rdi,rbx
    0x221a09f: mov    esi,eax
    0x221a0a1: call   1f6fbe0 <GameCore::Definition::Terrain_YieldChange::SetDatabaseRowId(int)@plt>
    0x221a0a6: mov    rax,QWORD PTR [r14]
    0x221a0a9: mov    esi,0x1
    0x221a0ae: mov    rdi,r14
    0x221a0b1: call   QWORD PTR [rax+0xe8]
    0x221a0b7: mov    rdi,rbx
    0x221a0ba: mov    rsi,rax
    0x221a0bd: call   1f90ea0 <GameCore::Definition::Terrain_YieldChange::SetTerrainType(char const*)@plt>
    0x221a0c2: mov    rax,QWORD PTR [r14]
    0x221a0c5: mov    esi,0x2
    0x221a0ca: mov    rdi,r14
    0x221a0cd: call   QWORD PTR [rax+0xf8]
    0x221a0d3: mov    rdi,rbx
    0x221a0d6: mov    esi,eax
    0x221a0d8: call   1e9ee10 <GameCore::Definition::Terrain_YieldChange::SetYieldChange(int)@plt>
    0x221a0dd: mov    rax,QWORD PTR [r14]
    0x221a0e0: mov    esi,0x3
    0x221a0e5: mov    rdi,r14
    0x221a0e8: call   QWORD PTR [rax+0xe8]
    0x221a0ee: mov    rdi,rbx
    0x221a0f1: mov    rsi,rax
    0x221a0f4: call   1f88590 <GameCore::Definition::Terrain_YieldChange::SetYieldType(char const*)@plt>
    0x221a0f9: mov    rax,rbx
    0x221a0fc: add    rsp,0x8
    0x221a100: pop    rbx
    0x221a101: pop    r14
    0x221a103: ret
    0x221a104: mov    r14,rax
    0x221a107: mov    rdi,rbx
    0x221a10a: call   1e79f60 <operator delete(void*)@plt>
    0x221a10f: mov    rdi,r14
    0x221a112: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x221a060";
}
// XP2 pending 0x221a120
const char * GameCore::Definition::Terrain_YieldChangeCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x221a120: lea    rax,[rip+0xc28275]        # 2e4239c <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xc77c>
    0x221a127: ret
    */
    throw "TODO: reconstruct 0x221a120";
}
// XP2 pending 0x221a130
const char * GameCore::Definition::Terrain_YieldChangeCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x221a130: lea    rax,[rip+0xc2828f]        # 2e423c6 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xc7a6>
    0x221a137: ret
    */
    throw "TODO: reconstruct 0x221a130";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Terrain_YieldChangeYieldReferencePropertyBuilder
// XP2 pending 0x23232c0
const char * GameCore::Definition::Terrain_YieldChangeYieldReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x23232c0: lea    rax,[rip+0xb33f16]        # 2e571dd <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x215bd>
    0x23232c7: ret
    */
    throw "TODO: reconstruct 0x23232c0";
}
// XP2 pending 0x23232e0
void GameCore::Definition::Terrain_YieldChangeYieldReferencePropertyBuilder::AssignProperty(GameCore::Definition::Terrain_YieldChange * terrain_YieldChange, const GameCore::Definition::Yield * yieldReference) {
    /* XP2 assembly
    0x23232e0: jmp    1e200b0 <GameCore::Definition::Terrain_YieldChange::SetYieldReference(GameCore::Definition::Yield const*)@plt>
    */
    throw "TODO: reconstruct 0x23232e0";
}
#endif // XP2 scaffold
