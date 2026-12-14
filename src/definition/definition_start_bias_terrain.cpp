
#if 0 // XP2 scaffold
// GameCore::Definition::StartBiasTerrain
// XP2 pending 0x226eb70
GameCore::Definition::StartBiasTerrain::StartBiasTerrain() {
    /* XP2 assembly
    0x226eb70: push   r15
    0x226eb72: push   r14
    0x226eb74: push   rbx
    0x226eb75: mov    rbx,rdi
    0x226eb78: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x226eb7d: mov    rax,QWORD PTR [rip+0x18ae5bc]        # 3b1d140 <vtable for GameCore::Definition::StartBiasTerrain+0xf5a18>
    0x226eb84: add    rax,0x10
    0x226eb88: mov    QWORD PTR [rbx],rax
    0x226eb8b: lea    r14,[rbx+0x20]
    0x226eb8f: mov    rdi,r14
    0x226eb92: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x226eb97: lea    rdi,[rbx+0x28]
    0x226eb9b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x226eba0: pop    rbx
    0x226eba1: pop    r14
    0x226eba3: pop    r15
    0x226eba5: ret
    0x226eba6: mov    r15,rax
    0x226eba9: mov    rdi,r14
    0x226ebac: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x226ebb1: jmp    226ebb6
    0x226ebb3: mov    r15,rax
    0x226ebb6: mov    rdi,rbx
    0x226ebb9: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x226ebbe: mov    rdi,r15
    0x226ebc1: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x226eb70";
}
// XP2 pending 0x2280540
GameCore::Definition::StartBiasTerrain::~StartBiasTerrain() {
    /* XP2 assembly
    0x2280540: push   rbx
    0x2280541: mov    rbx,rdi
    0x2280544: mov    rax,QWORD PTR [rip+0x189cbf5]        # 3b1d140 <vtable for GameCore::Definition::StartBiasTerrain+0xf5a18>
    0x228054b: add    rax,0x10
    0x228054f: mov    QWORD PTR [rbx],rax
    0x2280552: lea    rdi,[rbx+0x28]
    0x2280556: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x228055b: lea    rdi,[rbx+0x20]
    0x228055f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2280564: mov    rdi,rbx
    0x2280567: pop    rbx
    0x2280568: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x2280540";
}
// XP2 pending 0x2280570
GameCore::Definition::StartBiasTerrain::~StartBiasTerrain() {
    /* XP2 assembly
    0x2280570: push   rbx
    0x2280571: mov    rbx,rdi
    0x2280574: call   1fafe30 <GameCore::Definition::StartBiasTerrain::~StartBiasTerrain()@plt>
    0x2280579: mov    rdi,rbx
    0x228057c: pop    rbx
    0x228057d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2280570";
}
// XP2 pending 0x228aca0
int32 GameCore::Definition::StartBiasTerrain::GetDatabaseRowId() const {
    /* XP2 assembly
    0x228aca0: mov    eax,DWORD PTR [rdi+0x10]
    0x228aca3: ret
    */
    throw "TODO: reconstruct 0x228aca0";
}
// XP2 pending 0x226ebd0
void GameCore::Definition::StartBiasTerrain::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x226ebd0: mov    DWORD PTR [rdi+0x10],esi
    0x226ebd3: ret
    */
    throw "TODO: reconstruct 0x226ebd0";
}
// XP2 pending 0x23062d0
void GameCore::Definition::StartBiasTerrain::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x23062d0: mov    DWORD PTR [rdi+0x14],esi
    0x23062d3: ret
    */
    throw "TODO: reconstruct 0x23062d0";
}
// XP2 pending 0x2217f80
void GameCore::Definition::StartBiasTerrain::SetCivilizationType(const char * civilizationType) {
    /* XP2 assembly
    0x2217f80: push   r14
    0x2217f82: push   rbx
    0x2217f83: push   rax
    0x2217f84: mov    rbx,rsi
    0x2217f87: mov    r14,rdi
    0x2217f8a: lea    rdi,[r14+0x20]
    0x2217f8e: test   rbx,rbx
    0x2217f91: je     2217fa5
    0x2217f93: mov    rsi,rbx
    0x2217f96: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2217f9b: mov    rdi,rbx
    0x2217f9e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2217fa3: jmp    2217fac
    0x2217fa5: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x2217faa: xor    eax,eax
    0x2217fac: mov    DWORD PTR [r14+0x18],eax
    0x2217fb0: add    rsp,0x8
    0x2217fb4: pop    rbx
    0x2217fb5: pop    r14
    0x2217fb7: ret
    */
    throw "TODO: reconstruct 0x2217f80";
}
// XP2 pending 0x2217fc0
void GameCore::Definition::StartBiasTerrain::SetTerrainType(const char * terrainType) {
    /* XP2 assembly
    0x2217fc0: add    rdi,0x28
    0x2217fc4: test   rsi,rsi
    0x2217fc7: je     2217fce
    0x2217fc9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2217fce: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x2217fc0";
}
// XP2 pending 0x226ebe0
void GameCore::Definition::StartBiasTerrain::SetTier(int32 tier) {
    /* XP2 assembly
    0x226ebe0: mov    DWORD PTR [rdi+0x1c],esi
    0x226ebe3: ret
    */
    throw "TODO: reconstruct 0x226ebe0";
}
// XP2 pending 0x2321080
void GameCore::Definition::StartBiasTerrain::SetCivilizationReference(const GameCore::Definition::Civilization * civilizationReference) {
    /* XP2 assembly
    0x2321080: mov    QWORD PTR [rdi+0x30],rsi
    0x2321084: ret
    */
    throw "TODO: reconstruct 0x2321080";
}
// XP2 pending 0x23210b0
void GameCore::Definition::StartBiasTerrain::SetTerrainReference(const GameCore::Definition::Terrain * terrainReference) {
    /* XP2 assembly
    0x23210b0: mov    QWORD PTR [rdi+0x38],rsi
    0x23210b4: ret
    */
    throw "TODO: reconstruct 0x23210b0";
}
// XP2 pending 0x231e510
void GameCore::Definition::StartBiasTerrain::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231e510: ret
    */
    throw "TODO: reconstruct 0x231e510";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::StartBiasTerrainCivilizationReferencePropertyBuilder
// XP2 pending 0x2321060
const char * GameCore::Definition::StartBiasTerrainCivilizationReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2321060: lea    rax,[rip+0xb34687]        # 2e556ee <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1face>
    0x2321067: ret
    */
    throw "TODO: reconstruct 0x2321060";
}
// XP2 pending 0x2321070
void GameCore::Definition::StartBiasTerrainCivilizationReferencePropertyBuilder::AssignProperty(GameCore::Definition::StartBiasTerrain * startBiasTerrain, const GameCore::Definition::Civilization * civilizationReference) {
    /* XP2 assembly
    0x2321070: jmp    1e2e960 <GameCore::Definition::StartBiasTerrain::SetCivilizationReference(GameCore::Definition::Civilization const*)@plt>
    */
    throw "TODO: reconstruct 0x2321070";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::StartBiasTerrainCollectionBuilder
// XP2 pending 0x2217fe0
GameCore::Definition::StartBiasTerrain * GameCore::Definition::StartBiasTerrainCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2217fe0: push   r14
    0x2217fe2: push   rbx
    0x2217fe3: push   rax
    0x2217fe4: mov    r14,rdi
    0x2217fe7: mov    edi,0x40
    0x2217fec: call   1e72570 <operator new(unsigned long)@plt>
    0x2217ff1: mov    rbx,rax
    0x2217ff4: xorps  xmm0,xmm0
    0x2217ff7: movaps XMMWORD PTR [rbx+0x30],xmm0
    0x2217ffb: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x2217fff: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x2218003: movaps XMMWORD PTR [rbx],xmm0
    0x2218006: mov    rdi,rbx
    0x2218009: call   1f9d3a0 <GameCore::Definition::StartBiasTerrain::StartBiasTerrain()@plt>
    0x221800e: mov    rax,QWORD PTR [r14]
    0x2218011: xor    esi,esi
    0x2218013: mov    rdi,r14
    0x2218016: call   QWORD PTR [rax+0xf8]
    0x221801c: mov    rdi,rbx
    0x221801f: mov    esi,eax
    0x2218021: call   1ed2cb0 <GameCore::Definition::StartBiasTerrain::SetDatabaseRowId(int)@plt>
    0x2218026: mov    rax,QWORD PTR [r14]
    0x2218029: mov    esi,0x1
    0x221802e: mov    rdi,r14
    0x2218031: call   QWORD PTR [rax+0xe8]
    0x2218037: mov    rdi,rbx
    0x221803a: mov    rsi,rax
    0x221803d: call   1fa6a80 <GameCore::Definition::StartBiasTerrain::SetCivilizationType(char const*)@plt>
    0x2218042: mov    rax,QWORD PTR [r14]
    0x2218045: mov    esi,0x2
    0x221804a: mov    rdi,r14
    0x221804d: call   QWORD PTR [rax+0xe8]
    0x2218053: mov    rdi,rbx
    0x2218056: mov    rsi,rax
    0x2218059: call   1e13dd0 <GameCore::Definition::StartBiasTerrain::SetTerrainType(char const*)@plt>
    0x221805e: mov    rax,QWORD PTR [r14]
    0x2218061: mov    esi,0x3
    0x2218066: mov    rdi,r14
    0x2218069: call   QWORD PTR [rax+0xf8]
    0x221806f: mov    rdi,rbx
    0x2218072: mov    esi,eax
    0x2218074: call   1ef3900 <GameCore::Definition::StartBiasTerrain::SetTier(int)@plt>
    0x2218079: mov    rax,rbx
    0x221807c: add    rsp,0x8
    0x2218080: pop    rbx
    0x2218081: pop    r14
    0x2218083: ret
    0x2218084: mov    r14,rax
    0x2218087: mov    rdi,rbx
    0x221808a: call   1e79f60 <operator delete(void*)@plt>
    0x221808f: mov    rdi,r14
    0x2218092: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2217fe0";
}
// XP2 pending 0x22180a0
const char * GameCore::Definition::StartBiasTerrainCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x22180a0: lea    rax,[rip+0xc29762]        # 2e41809 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xbbe9>
    0x22180a7: ret
    */
    throw "TODO: reconstruct 0x22180a0";
}
// XP2 pending 0x22180b0
const char * GameCore::Definition::StartBiasTerrainCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x22180b0: lea    rax,[rip+0xc29779]        # 2e41830 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xbc10>
    0x22180b7: ret
    */
    throw "TODO: reconstruct 0x22180b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::StartBiasTerrainTerrainReferencePropertyBuilder
// XP2 pending 0x2321090
const char * GameCore::Definition::StartBiasTerrainTerrainReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2321090: lea    rax,[rip+0xb34701]        # 2e55798 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1fb78>
    0x2321097: ret
    */
    throw "TODO: reconstruct 0x2321090";
}
// XP2 pending 0x23210a0
void GameCore::Definition::StartBiasTerrainTerrainReferencePropertyBuilder::AssignProperty(GameCore::Definition::StartBiasTerrain * startBiasTerrain, const GameCore::Definition::Terrain * terrainReference) {
    /* XP2 assembly
    0x23210a0: jmp    1dfe6b0 <GameCore::Definition::StartBiasTerrain::SetTerrainReference(GameCore::Definition::Terrain const*)@plt>
    */
    throw "TODO: reconstruct 0x23210a0";
}
#endif // XP2 scaffold
