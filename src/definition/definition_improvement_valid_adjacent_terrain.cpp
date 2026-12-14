
#if 0 // XP2 scaffold
// GameCore::Definition::Improvement_ValidAdjacentTerrain
// XP2 pending 0x223c6e0
GameCore::Definition::Improvement_ValidAdjacentTerrain::Improvement_ValidAdjacentTerrain() {
    /* XP2 assembly
    0x223c6e0: push   r15
    0x223c6e2: push   r14
    0x223c6e4: push   rbx
    0x223c6e5: mov    rbx,rdi
    0x223c6e8: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x223c6ed: mov    rax,QWORD PTR [rip+0x18d136c]        # 3b0da60 <vtable for GameCore::Definition::Improvement_ValidAdjacentTerrain+0xe7eb8>
    0x223c6f4: add    rax,0x10
    0x223c6f8: mov    QWORD PTR [rbx],rax
    0x223c6fb: lea    r14,[rbx+0x18]
    0x223c6ff: mov    rdi,r14
    0x223c702: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x223c707: lea    rdi,[rbx+0x20]
    0x223c70b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x223c710: pop    rbx
    0x223c711: pop    r14
    0x223c713: pop    r15
    0x223c715: ret
    0x223c716: mov    r15,rax
    0x223c719: mov    rdi,r14
    0x223c71c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x223c721: jmp    223c726
    0x223c723: mov    r15,rax
    0x223c726: mov    rdi,rbx
    0x223c729: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x223c72e: mov    rdi,r15
    0x223c731: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x223c6e0";
}
// XP2 pending 0x227d820
GameCore::Definition::Improvement_ValidAdjacentTerrain::~Improvement_ValidAdjacentTerrain() {
    /* XP2 assembly
    0x227d820: push   rbx
    0x227d821: mov    rbx,rdi
    0x227d824: mov    rax,QWORD PTR [rip+0x1890235]        # 3b0da60 <vtable for GameCore::Definition::Improvement_ValidAdjacentTerrain+0xe7eb8>
    0x227d82b: add    rax,0x10
    0x227d82f: mov    QWORD PTR [rbx],rax
    0x227d832: lea    rdi,[rbx+0x20]
    0x227d836: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227d83b: lea    rdi,[rbx+0x18]
    0x227d83f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227d844: mov    rdi,rbx
    0x227d847: pop    rbx
    0x227d848: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x227d820";
}
// XP2 pending 0x227d850
GameCore::Definition::Improvement_ValidAdjacentTerrain::~Improvement_ValidAdjacentTerrain() {
    /* XP2 assembly
    0x227d850: push   rbx
    0x227d851: mov    rbx,rdi
    0x227d854: call   1f13530 <GameCore::Definition::Improvement_ValidAdjacentTerrain::~Improvement_ValidAdjacentTerrain()@plt>
    0x227d859: mov    rdi,rbx
    0x227d85c: pop    rbx
    0x227d85d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x227d850";
}
// XP2 pending 0x2297bf0
int32 GameCore::Definition::Improvement_ValidAdjacentTerrain::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2297bf0: mov    eax,DWORD PTR [rdi+0x10]
    0x2297bf3: ret
    */
    throw "TODO: reconstruct 0x2297bf0";
}
// XP2 pending 0x223c740
void GameCore::Definition::Improvement_ValidAdjacentTerrain::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x223c740: mov    DWORD PTR [rdi+0x10],esi
    0x223c743: ret
    */
    throw "TODO: reconstruct 0x223c740";
}
// XP2 pending 0x22dfcf0
void GameCore::Definition::Improvement_ValidAdjacentTerrain::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22dfcf0: mov    DWORD PTR [rdi+0x14],esi
    0x22dfcf3: ret
    */
    throw "TODO: reconstruct 0x22dfcf0";
}
// XP2 pending 0x2200660
void GameCore::Definition::Improvement_ValidAdjacentTerrain::SetImprovementType(const char * improvementType) {
    /* XP2 assembly
    0x2200660: add    rdi,0x18
    0x2200664: test   rsi,rsi
    0x2200667: je     220066e
    0x2200669: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x220066e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x2200660";
}
// XP2 pending 0x2200680
void GameCore::Definition::Improvement_ValidAdjacentTerrain::SetTerrainType(const char * terrainType) {
    /* XP2 assembly
    0x2200680: add    rdi,0x20
    0x2200684: test   rsi,rsi
    0x2200687: je     220068e
    0x2200689: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x220068e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x2200680";
}
// XP2 pending 0x2298d00
void GameCore::Definition::Improvement_ValidAdjacentTerrain::SetImprovementReference(const GameCore::Definition::Improvement * improvementReference) {
    /* XP2 assembly
    0x2298d00: mov    QWORD PTR [rdi+0x28],rsi
    0x2298d04: ret
    */
    throw "TODO: reconstruct 0x2298d00";
}
// XP2 pending 0x2298d30
void GameCore::Definition::Improvement_ValidAdjacentTerrain::SetTerrainReference(const GameCore::Definition::Terrain * terrainReference) {
    /* XP2 assembly
    0x2298d30: mov    QWORD PTR [rdi+0x30],rsi
    0x2298d34: ret
    */
    throw "TODO: reconstruct 0x2298d30";
}
// XP2 pending 0x231cb40
void GameCore::Definition::Improvement_ValidAdjacentTerrain::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231cb40: ret
    */
    throw "TODO: reconstruct 0x231cb40";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Improvement_ValidAdjacentTerrainCollectionBuilder
// XP2 pending 0x22006a0
GameCore::Definition::Improvement_ValidAdjacentTerrain * GameCore::Definition::Improvement_ValidAdjacentTerrainCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x22006a0: push   r14
    0x22006a2: push   rbx
    0x22006a3: push   rax
    0x22006a4: mov    r14,rdi
    0x22006a7: mov    edi,0x38
    0x22006ac: call   1e72570 <operator new(unsigned long)@plt>
    0x22006b1: mov    rbx,rax
    0x22006b4: xorps  xmm0,xmm0
    0x22006b7: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x22006bb: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x22006bf: movaps XMMWORD PTR [rbx],xmm0
    0x22006c2: mov    QWORD PTR [rbx+0x30],0x0
    0x22006ca: mov    rdi,rbx
    0x22006cd: call   1fb4b80 <GameCore::Definition::Improvement_ValidAdjacentTerrain::Improvement_ValidAdjacentTerrain()@plt>
    0x22006d2: mov    rax,QWORD PTR [r14]
    0x22006d5: xor    esi,esi
    0x22006d7: mov    rdi,r14
    0x22006da: call   QWORD PTR [rax+0xf8]
    0x22006e0: mov    rdi,rbx
    0x22006e3: mov    esi,eax
    0x22006e5: call   1eb91f0 <GameCore::Definition::Improvement_ValidAdjacentTerrain::SetDatabaseRowId(int)@plt>
    0x22006ea: mov    rax,QWORD PTR [r14]
    0x22006ed: mov    esi,0x1
    0x22006f2: mov    rdi,r14
    0x22006f5: call   QWORD PTR [rax+0xe8]
    0x22006fb: mov    rdi,rbx
    0x22006fe: mov    rsi,rax
    0x2200701: call   1e13fd0 <GameCore::Definition::Improvement_ValidAdjacentTerrain::SetImprovementType(char const*)@plt>
    0x2200706: mov    rax,QWORD PTR [r14]
    0x2200709: mov    esi,0x2
    0x220070e: mov    rdi,r14
    0x2200711: call   QWORD PTR [rax+0xe8]
    0x2200717: mov    rdi,rbx
    0x220071a: mov    rsi,rax
    0x220071d: call   1fb7750 <GameCore::Definition::Improvement_ValidAdjacentTerrain::SetTerrainType(char const*)@plt>
    0x2200722: mov    rax,rbx
    0x2200725: add    rsp,0x8
    0x2200729: pop    rbx
    0x220072a: pop    r14
    0x220072c: ret
    0x220072d: mov    r14,rax
    0x2200730: mov    rdi,rbx
    0x2200733: call   1e79f60 <operator delete(void*)@plt>
    0x2200738: mov    rdi,r14
    0x220073b: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x22006a0";
}
// XP2 pending 0x2200740
const char * GameCore::Definition::Improvement_ValidAdjacentTerrainCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x2200740: lea    rax,[rip+0xc3cd03]        # 2e3d44a <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x782a>
    0x2200747: ret
    */
    throw "TODO: reconstruct 0x2200740";
}
// XP2 pending 0x2200750
const char * GameCore::Definition::Improvement_ValidAdjacentTerrainCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x2200750: lea    rax,[rip+0xc3cd2a]        # 2e3d481 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x7861>
    0x2200757: ret
    */
    throw "TODO: reconstruct 0x2200750";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Improvement_ValidAdjacentTerrainImprovementReferencePropertyBuilder
// XP2 pending 0x2298cc0
const char * GameCore::Definition::Improvement_ValidAdjacentTerrainImprovementReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2298cc0: lea    rax,[rip+0xbb733e]        # 2e50005 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1a3e5>
    0x2298cc7: ret
    */
    throw "TODO: reconstruct 0x2298cc0";
}
// XP2 pending 0x2298cf0
void GameCore::Definition::Improvement_ValidAdjacentTerrainImprovementReferencePropertyBuilder::AssignProperty(GameCore::Definition::Improvement_ValidAdjacentTerrain * improvement_ValidAdjacentTerrain, const GameCore::Definition::Improvement * improvementReference) {
    /* XP2 assembly
    0x2298cf0: jmp    1e41d80 <GameCore::Definition::Improvement_ValidAdjacentTerrain::SetImprovementReference(GameCore::Definition::Improvement const*)@plt>
    */
    throw "TODO: reconstruct 0x2298cf0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Improvement_ValidAdjacentTerrainTerrainReferencePropertyBuilder
// XP2 pending 0x2298d10
const char * GameCore::Definition::Improvement_ValidAdjacentTerrainTerrainReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2298d10: lea    rax,[rip+0xbb73a5]        # 2e500bc <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1a49c>
    0x2298d17: ret
    */
    throw "TODO: reconstruct 0x2298d10";
}
// XP2 pending 0x2298d20
void GameCore::Definition::Improvement_ValidAdjacentTerrainTerrainReferencePropertyBuilder::AssignProperty(GameCore::Definition::Improvement_ValidAdjacentTerrain * improvement_ValidAdjacentTerrain, const GameCore::Definition::Terrain * terrainReference) {
    /* XP2 assembly
    0x2298d20: jmp    1e0c010 <GameCore::Definition::Improvement_ValidAdjacentTerrain::SetTerrainReference(GameCore::Definition::Terrain const*)@plt>
    */
    throw "TODO: reconstruct 0x2298d20";
}
#endif // XP2 scaffold
