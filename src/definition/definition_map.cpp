
#if 0 // XP2 scaffold
// GameCore::Definition::Map
// XP2 pending 0x223e600
GameCore::Definition::Map::Map() {
    /* XP2 assembly
    0x223e600: push   r15
    0x223e602: push   r14
    0x223e604: push   r12
    0x223e606: push   rbx
    0x223e607: push   rax
    0x223e608: mov    rbx,rdi
    0x223e60b: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x223e610: mov    rax,QWORD PTR [rip+0x18d2201]        # 3b10818 <vtable for GameCore::Definition::Map+0xea8f0>
    0x223e617: add    rax,0x10
    0x223e61b: mov    QWORD PTR [rbx],rax
    0x223e61e: lea    r14,[rbx+0x60]
    0x223e622: mov    rdi,r14
    0x223e625: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x223e62a: lea    r12,[rbx+0x68]
    0x223e62e: mov    rdi,r12
    0x223e631: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x223e636: lea    rdi,[rbx+0x70]
    0x223e63a: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x223e63f: sub    rbx,0xffffffffffffff80
    0x223e643: mov    rdi,rbx
    0x223e646: add    rsp,0x8
    0x223e64a: pop    rbx
    0x223e64b: pop    r12
    0x223e64d: pop    r14
    0x223e64f: pop    r15
    0x223e651: jmp    1eddd90 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Map_GreatPersonClass>::DefinitionReferenceCollection()@plt>
    0x223e656: mov    r15,rax
    0x223e659: mov    rdi,r12
    0x223e65c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x223e661: jmp    223e666
    0x223e663: mov    r15,rax
    0x223e666: mov    rdi,r14
    0x223e669: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x223e66e: jmp    223e673
    0x223e670: mov    r15,rax
    0x223e673: mov    rdi,rbx
    0x223e676: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x223e67b: mov    rdi,r15
    0x223e67e: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x223e600";
}
// XP2 pending 0x227dda0
GameCore::Definition::Map::~Map() {
    /* XP2 assembly
    0x227dda0: push   rbx
    0x227dda1: mov    rbx,rdi
    0x227dda4: mov    rax,QWORD PTR [rip+0x1892a6d]        # 3b10818 <vtable for GameCore::Definition::Map+0xea8f0>
    0x227ddab: add    rax,0x10
    0x227ddaf: mov    QWORD PTR [rbx],rax
    0x227ddb2: sub    rdi,0xffffffffffffff80
    0x227ddb6: call   1e93ce0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Map_GreatPersonClass>::~DefinitionReferenceCollection()@plt>
    0x227ddbb: lea    rdi,[rbx+0x70]
    0x227ddbf: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227ddc4: lea    rdi,[rbx+0x68]
    0x227ddc8: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227ddcd: lea    rdi,[rbx+0x60]
    0x227ddd1: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227ddd6: mov    rdi,rbx
    0x227ddd9: pop    rbx
    0x227ddda: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x227dda0";
}
// XP2 pending 0x227dde0
GameCore::Definition::Map::~Map() {
    /* XP2 assembly
    0x227dde0: push   rbx
    0x227dde1: mov    rbx,rdi
    0x227dde4: call   1f200f0 <GameCore::Definition::Map::~Map()@plt>
    0x227dde9: mov    rdi,rbx
    0x227ddec: pop    rbx
    0x227dded: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x227dde0";
}
// XP2 pending 0x22998b0
int32 GameCore::Definition::Map::GetDatabaseRowId() const {
    /* XP2 assembly
    0x22998b0: mov    eax,DWORD PTR [rdi+0x10]
    0x22998b3: ret
    */
    throw "TODO: reconstruct 0x22998b0";
}
// XP2 pending 0x223e690
void GameCore::Definition::Map::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x223e690: mov    DWORD PTR [rdi+0x10],esi
    0x223e693: ret
    */
    throw "TODO: reconstruct 0x223e690";
}
// XP2 pending 0x22e40f0
void GameCore::Definition::Map::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22e40f0: mov    DWORD PTR [rdi+0x14],esi
    0x22e40f3: ret
    */
    throw "TODO: reconstruct 0x22e40f0";
}
// XP2 pending 0x231ce00
const char * GameCore::Definition::Map::GetTypeName() const {
    /* XP2 assembly
    0x231ce00: add    rdi,0x60
    0x231ce04: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x231ce00";
}
// XP2 pending 0x223e6a0
void GameCore::Definition::Map::SetContinents(int32 continents) {
    /* XP2 assembly
    0x223e6a0: mov    DWORD PTR [rdi+0x1c],esi
    0x223e6a3: ret
    */
    throw "TODO: reconstruct 0x223e6a0";
}
// XP2 pending 0x223e6b0
void GameCore::Definition::Map::SetDefaultPlayers(int32 defaultPlayers) {
    /* XP2 assembly
    0x223e6b0: mov    DWORD PTR [rdi+0x20],esi
    0x223e6b3: ret
    */
    throw "TODO: reconstruct 0x223e6b0";
}
// XP2 pending 0x2201e50
void GameCore::Definition::Map::SetDescription(const char * description) {
    /* XP2 assembly
    0x2201e50: push   r14
    0x2201e52: push   rbx
    0x2201e53: push   rax
    0x2201e54: mov    rbx,rdi
    0x2201e57: test   rsi,rsi
    0x2201e5a: je     2201e86
    0x2201e5c: mov    r14,rsp
    0x2201e5f: mov    rdi,r14
    0x2201e62: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2201e67: add    rbx,0x70
    0x2201e6b: mov    rdi,rbx
    0x2201e6e: mov    rsi,r14
    0x2201e71: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2201e76: mov    rdi,rsp
    0x2201e79: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2201e7e: add    rsp,0x8
    0x2201e82: pop    rbx
    0x2201e83: pop    r14
    0x2201e85: ret
    0x2201e86: add    rbx,0x70
    0x2201e8a: mov    rdi,rbx
    0x2201e8d: add    rsp,0x8
    0x2201e91: pop    rbx
    0x2201e92: pop    r14
    0x2201e94: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x2201e99: mov    rbx,rax
    0x2201e9c: mov    rdi,rsp
    0x2201e9f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2201ea4: mov    rdi,rbx
    0x2201ea7: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2201e50";
}
// XP2 pending 0x223e6c0
void GameCore::Definition::Map::SetEstimatedNumCities(int32 estimatedNumCities) {
    /* XP2 assembly
    0x223e6c0: mov    DWORD PTR [rdi+0x24],esi
    0x223e6c3: ret
    */
    throw "TODO: reconstruct 0x223e6c0";
}
// XP2 pending 0x223e6d0
void GameCore::Definition::Map::SetFeatureGrainChange(int32 featureGrainChange) {
    /* XP2 assembly
    0x223e6d0: mov    DWORD PTR [rdi+0x28],esi
    0x223e6d3: ret
    */
    throw "TODO: reconstruct 0x223e6d0";
}
// XP2 pending 0x223e6e0
void GameCore::Definition::Map::SetFogTilesPerBarbarianCamp(int32 fogTilesPerBarbarianCamp) {
    /* XP2 assembly
    0x223e6e0: mov    DWORD PTR [rdi+0x2c],esi
    0x223e6e3: ret
    */
    throw "TODO: reconstruct 0x223e6e0";
}
// XP2 pending 0x223e6f0
void GameCore::Definition::Map::SetGridHeight(int32 gridHeight) {
    /* XP2 assembly
    0x223e6f0: mov    DWORD PTR [rdi+0x30],esi
    0x223e6f3: ret
    */
    throw "TODO: reconstruct 0x223e6f0";
}
// XP2 pending 0x223e700
void GameCore::Definition::Map::SetGridWidth(int32 gridWidth) {
    /* XP2 assembly
    0x223e700: mov    DWORD PTR [rdi+0x34],esi
    0x223e703: ret
    */
    throw "TODO: reconstruct 0x223e700";
}
// XP2 pending 0x2907330
const char * GameCore::Definition::Map::GetMapSizeType() const {
    /* XP2 assembly
    0x2907330: add    rdi,0x60
    0x2907334: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x2907330";
}
// XP2 pending 0x2201eb0
void GameCore::Definition::Map::SetMapSizeType(const char * mapSizeType) {
    /* XP2 assembly
    0x2201eb0: push   r14
    0x2201eb2: push   rbx
    0x2201eb3: push   rax
    0x2201eb4: mov    rbx,rsi
    0x2201eb7: mov    r14,rdi
    0x2201eba: lea    rdi,[r14+0x60]
    0x2201ebe: test   rbx,rbx
    0x2201ec1: je     2201ed5
    0x2201ec3: mov    rsi,rbx
    0x2201ec6: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2201ecb: mov    rdi,rbx
    0x2201ece: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2201ed3: jmp    2201edc
    0x2201ed5: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x2201eda: xor    eax,eax
    0x2201edc: mov    DWORD PTR [r14+0x18],eax
    0x2201ee0: add    rsp,0x8
    0x2201ee4: pop    rbx
    0x2201ee5: pop    r14
    0x2201ee7: ret
    */
    throw "TODO: reconstruct 0x2201eb0";
}
// XP2 pending 0x295bce0
const char * GameCore::Definition::Map::GetName() const {
    /* XP2 assembly
    0x295bce0: add    rdi,0x68
    0x295bce4: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x295bce0";
}
// XP2 pending 0x2201ef0
void GameCore::Definition::Map::SetName(const char * name) {
    /* XP2 assembly
    0x2201ef0: add    rdi,0x68
    0x2201ef4: test   rsi,rsi
    0x2201ef7: je     2201efe
    0x2201ef9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2201efe: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x2201ef0";
}
// XP2 pending 0x223e710
void GameCore::Definition::Map::SetNumCitiesPolicyCostMod(int32 numCitiesPolicyCostMod) {
    /* XP2 assembly
    0x223e710: mov    DWORD PTR [rdi+0x38],esi
    0x223e713: ret
    */
    throw "TODO: reconstruct 0x223e710";
}
// XP2 pending 0x223e720
void GameCore::Definition::Map::SetNumCitiesTechCostMod(int32 numCitiesTechCostMod) {
    /* XP2 assembly
    0x223e720: mov    DWORD PTR [rdi+0x3c],esi
    0x223e723: ret
    */
    throw "TODO: reconstruct 0x223e720";
}
// XP2 pending 0x223e730
void GameCore::Definition::Map::SetNumCitiesUnhealthPercent(int32 numCitiesUnhealthPercent) {
    /* XP2 assembly
    0x223e730: mov    DWORD PTR [rdi+0x40],esi
    0x223e733: ret
    */
    throw "TODO: reconstruct 0x223e730";
}
// XP2 pending 0x223e740
void GameCore::Definition::Map::SetNumNaturalWonders(int32 numNaturalWonders) {
    /* XP2 assembly
    0x223e740: mov    DWORD PTR [rdi+0x44],esi
    0x223e743: ret
    */
    throw "TODO: reconstruct 0x223e740";
}
// XP2 pending 0x223e750
void GameCore::Definition::Map::SetPlateValue(int32 plateValue) {
    /* XP2 assembly
    0x223e750: mov    DWORD PTR [rdi+0x48],esi
    0x223e753: ret
    */
    throw "TODO: reconstruct 0x223e750";
}
// XP2 pending 0x223e760
void GameCore::Definition::Map::SetResearchPercent(int32 researchPercent) {
    /* XP2 assembly
    0x223e760: mov    DWORD PTR [rdi+0x4c],esi
    0x223e763: ret
    */
    throw "TODO: reconstruct 0x223e760";
}
// XP2 pending 0x223e770
void GameCore::Definition::Map::SetTargetNumCities(int32 targetNumCities) {
    /* XP2 assembly
    0x223e770: mov    DWORD PTR [rdi+0x50],esi
    0x223e773: ret
    */
    throw "TODO: reconstruct 0x223e770";
}
// XP2 pending 0x223e780
void GameCore::Definition::Map::SetTerrainGrainChange(int32 terrainGrainChange) {
    /* XP2 assembly
    0x223e780: mov    DWORD PTR [rdi+0x54],esi
    0x223e783: ret
    */
    throw "TODO: reconstruct 0x223e780";
}
// XP2 pending 0x223e790
void GameCore::Definition::Map::SetUnitNameModifier(int32 unitNameModifier) {
    /* XP2 assembly
    0x223e790: mov    DWORD PTR [rdi+0x58],esi
    0x223e793: ret
    */
    throw "TODO: reconstruct 0x223e790";
}
// XP2 pending 0x2299b90
void GameCore::Definition::Map::SetGreatPersonClassesReference(GameCore::Definition::Map_GreatPersonClassReferenceCollection && greatPersonClassesReference) {
    /* XP2 assembly
    0x2299b90: sub    rdi,0xffffffffffffff80
    0x2299b94: jmp    1e98150 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Map_GreatPersonClass>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Map_GreatPersonClass>&&)@plt>
    */
    throw "TODO: reconstruct 0x2299b90";
}
// XP2 pending 0x231cdd0
void GameCore::Definition::Map::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231cdd0: push   r14
    0x231cdd2: push   rbx
    0x231cdd3: push   rax
    0x231cdd4: mov    r14,rsi
    0x231cdd7: mov    rbx,rdi
    0x231cdda: call   1eb5150 <GameCore::Definition::Map::GetTypeName() const@plt>
    0x231cddf: mov    rdi,rbx
    0x231cde2: mov    rsi,r14
    0x231cde5: mov    rdx,rax
    0x231cde8: add    rsp,0x8
    0x231cdec: pop    rbx
    0x231cded: pop    r14
    0x231cdef: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    throw "TODO: reconstruct 0x231cdd0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::MapCollectionBuilder
// XP2 pending 0x2201f10
GameCore::Definition::Map * GameCore::Definition::MapCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2201f10: push   r14
    0x2201f12: push   rbx
    0x2201f13: push   rax
    0x2201f14: mov    rbx,rdi
    0x2201f17: mov    edi,0x98
    0x2201f1c: call   1e72570 <operator new(unsigned long)@plt>
    0x2201f21: mov    r14,rax
    0x2201f24: xorps  xmm0,xmm0
    0x2201f27: movaps XMMWORD PTR [r14+0x80],xmm0
    0x2201f2f: movaps XMMWORD PTR [r14+0x70],xmm0
    0x2201f34: movaps XMMWORD PTR [r14+0x60],xmm0
    0x2201f39: movaps XMMWORD PTR [r14+0x50],xmm0
    0x2201f3e: movaps XMMWORD PTR [r14+0x40],xmm0
    0x2201f43: movaps XMMWORD PTR [r14+0x30],xmm0
    0x2201f48: movaps XMMWORD PTR [r14+0x20],xmm0
    0x2201f4d: movaps XMMWORD PTR [r14+0x10],xmm0
    0x2201f52: movaps XMMWORD PTR [r14],xmm0
    0x2201f56: mov    QWORD PTR [r14+0x90],0x0
    0x2201f61: mov    rdi,r14
    0x2201f64: call   1f3ec10 <GameCore::Definition::Map::Map()@plt>
    0x2201f69: mov    rax,QWORD PTR [rbx]
    0x2201f6c: xor    esi,esi
    0x2201f6e: mov    rdi,rbx
    0x2201f71: call   QWORD PTR [rax+0xf8]
    0x2201f77: mov    rdi,r14
    0x2201f7a: mov    esi,eax
    0x2201f7c: call   1ea6850 <GameCore::Definition::Map::SetDatabaseRowId(int)@plt>
    0x2201f81: mov    rax,QWORD PTR [rbx]
    0x2201f84: mov    esi,0x1
    0x2201f89: mov    rdi,rbx
    0x2201f8c: call   QWORD PTR [rax+0xf8]
    0x2201f92: mov    rdi,r14
    0x2201f95: mov    esi,eax
    0x2201f97: call   1e15b30 <GameCore::Definition::Map::SetContinents(int)@plt>
    0x2201f9c: mov    rax,QWORD PTR [rbx]
    0x2201f9f: mov    esi,0x2
    0x2201fa4: mov    rdi,rbx
    0x2201fa7: call   QWORD PTR [rax+0xf8]
    0x2201fad: mov    rdi,r14
    0x2201fb0: mov    esi,eax
    0x2201fb2: call   1e446d0 <GameCore::Definition::Map::SetDefaultPlayers(int)@plt>
    0x2201fb7: mov    rax,QWORD PTR [rbx]
    0x2201fba: mov    esi,0x3
    0x2201fbf: mov    rdi,rbx
    0x2201fc2: call   QWORD PTR [rax+0xd0]
    0x2201fc8: cmp    eax,0x5
    0x2201fcb: jne    2201fd4
    0x2201fcd: xor    esi,esi
    0x2201fcf: mov    rdi,r14
    0x2201fd2: jmp    2201feb
    0x2201fd4: mov    rax,QWORD PTR [rbx]
    0x2201fd7: mov    esi,0x3
    0x2201fdc: mov    rdi,rbx
    0x2201fdf: call   QWORD PTR [rax+0xe8]
    0x2201fe5: mov    rdi,r14
    0x2201fe8: mov    rsi,rax
    0x2201feb: call   1e58d40 <GameCore::Definition::Map::SetDescription(char const*)@plt>
    0x2201ff0: mov    rax,QWORD PTR [rbx]
    0x2201ff3: mov    esi,0x4
    0x2201ff8: mov    rdi,rbx
    0x2201ffb: call   QWORD PTR [rax+0xf8]
    0x2202001: mov    rdi,r14
    0x2202004: mov    esi,eax
    0x2202006: call   1ed66a0 <GameCore::Definition::Map::SetEstimatedNumCities(int)@plt>
    0x220200b: mov    rax,QWORD PTR [rbx]
    0x220200e: mov    esi,0x5
    0x2202013: mov    rdi,rbx
    0x2202016: call   QWORD PTR [rax+0xf8]
    0x220201c: mov    rdi,r14
    0x220201f: mov    esi,eax
    0x2202021: call   1f5c480 <GameCore::Definition::Map::SetFeatureGrainChange(int)@plt>
    0x2202026: mov    rax,QWORD PTR [rbx]
    0x2202029: mov    esi,0x6
    0x220202e: mov    rdi,rbx
    0x2202031: call   QWORD PTR [rax+0xf8]
    0x2202037: mov    rdi,r14
    0x220203a: mov    esi,eax
    0x220203c: call   1eccc10 <GameCore::Definition::Map::SetFogTilesPerBarbarianCamp(int)@plt>
    0x2202041: mov    rax,QWORD PTR [rbx]
    0x2202044: mov    esi,0x7
    0x2202049: mov    rdi,rbx
    0x220204c: call   QWORD PTR [rax+0xf8]
    0x2202052: mov    rdi,r14
    0x2202055: mov    esi,eax
    0x2202057: call   1f1f8c0 <GameCore::Definition::Map::SetGridHeight(int)@plt>
    0x220205c: mov    rax,QWORD PTR [rbx]
    0x220205f: mov    esi,0x8
    0x2202064: mov    rdi,rbx
    0x2202067: call   QWORD PTR [rax+0xf8]
    0x220206d: mov    rdi,r14
    0x2202070: mov    esi,eax
    0x2202072: call   1eb2670 <GameCore::Definition::Map::SetGridWidth(int)@plt>
    0x2202077: mov    rax,QWORD PTR [rbx]
    0x220207a: mov    esi,0x9
    0x220207f: mov    rdi,rbx
    0x2202082: call   QWORD PTR [rax+0xe8]
    0x2202088: mov    rdi,r14
    0x220208b: mov    rsi,rax
    0x220208e: call   1e87540 <GameCore::Definition::Map::SetMapSizeType(char const*)@plt>
    0x2202093: mov    rax,QWORD PTR [rbx]
    0x2202096: mov    esi,0xa
    0x220209b: mov    rdi,rbx
    0x220209e: call   QWORD PTR [rax+0xe8]
    0x22020a4: mov    rdi,r14
    0x22020a7: mov    rsi,rax
    0x22020aa: call   1e62900 <GameCore::Definition::Map::SetName(char const*)@plt>
    0x22020af: mov    rax,QWORD PTR [rbx]
    0x22020b2: mov    esi,0xb
    0x22020b7: mov    rdi,rbx
    0x22020ba: call   QWORD PTR [rax+0xf8]
    0x22020c0: mov    rdi,r14
    0x22020c3: mov    esi,eax
    0x22020c5: call   1f6ee00 <GameCore::Definition::Map::SetNumCitiesPolicyCostMod(int)@plt>
    0x22020ca: mov    rax,QWORD PTR [rbx]
    0x22020cd: mov    esi,0xc
    0x22020d2: mov    rdi,rbx
    0x22020d5: call   QWORD PTR [rax+0xf8]
    0x22020db: mov    rdi,r14
    0x22020de: mov    esi,eax
    0x22020e0: call   1ee94f0 <GameCore::Definition::Map::SetNumCitiesTechCostMod(int)@plt>
    0x22020e5: mov    rax,QWORD PTR [rbx]
    0x22020e8: mov    esi,0xd
    0x22020ed: mov    rdi,rbx
    0x22020f0: call   QWORD PTR [rax+0xf8]
    0x22020f6: mov    rdi,r14
    0x22020f9: mov    esi,eax
    0x22020fb: call   1f3a020 <GameCore::Definition::Map::SetNumCitiesUnhealthPercent(int)@plt>
    0x2202100: mov    rax,QWORD PTR [rbx]
    0x2202103: mov    esi,0xe
    0x2202108: mov    rdi,rbx
    0x220210b: call   QWORD PTR [rax+0xf8]
    0x2202111: mov    rdi,r14
    0x2202114: mov    esi,eax
    0x2202116: call   1f2f180 <GameCore::Definition::Map::SetNumNaturalWonders(int)@plt>
    0x220211b: mov    rax,QWORD PTR [rbx]
    0x220211e: mov    esi,0xf
    0x2202123: mov    rdi,rbx
    0x2202126: call   QWORD PTR [rax+0xf8]
    0x220212c: mov    rdi,r14
    0x220212f: mov    esi,eax
    0x2202131: call   1e26180 <GameCore::Definition::Map::SetPlateValue(int)@plt>
    0x2202136: mov    rax,QWORD PTR [rbx]
    0x2202139: mov    esi,0x10
    0x220213e: mov    rdi,rbx
    0x2202141: call   QWORD PTR [rax+0xf8]
    0x2202147: mov    rdi,r14
    0x220214a: mov    esi,eax
    0x220214c: call   1f557c0 <GameCore::Definition::Map::SetResearchPercent(int)@plt>
    0x2202151: mov    rax,QWORD PTR [rbx]
    0x2202154: mov    esi,0x11
    0x2202159: mov    rdi,rbx
    0x220215c: call   QWORD PTR [rax+0xf8]
    0x2202162: mov    rdi,r14
    0x2202165: mov    esi,eax
    0x2202167: call   1f29ca0 <GameCore::Definition::Map::SetTargetNumCities(int)@plt>
    0x220216c: mov    rax,QWORD PTR [rbx]
    0x220216f: mov    esi,0x12
    0x2202174: mov    rdi,rbx
    0x2202177: call   QWORD PTR [rax+0xf8]
    0x220217d: mov    rdi,r14
    0x2202180: mov    esi,eax
    0x2202182: call   1ed24e0 <GameCore::Definition::Map::SetTerrainGrainChange(int)@plt>
    0x2202187: mov    rax,QWORD PTR [rbx]
    0x220218a: mov    esi,0x13
    0x220218f: mov    rdi,rbx
    0x2202192: call   QWORD PTR [rax+0xf8]
    0x2202198: mov    rdi,r14
    0x220219b: mov    esi,eax
    0x220219d: call   1e0c330 <GameCore::Definition::Map::SetUnitNameModifier(int)@plt>
    0x22021a2: mov    rax,r14
    0x22021a5: add    rsp,0x8
    0x22021a9: pop    rbx
    0x22021aa: pop    r14
    0x22021ac: ret
    0x22021ad: mov    rbx,rax
    0x22021b0: mov    rdi,r14
    0x22021b3: call   1e79f60 <operator delete(void*)@plt>
    0x22021b8: mov    rdi,rbx
    0x22021bb: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2201f10";
}
// XP2 pending 0x22021c0
const char * GameCore::Definition::MapCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x22021c0: lea    rax,[rip+0xc3bada]        # 2e3dca1 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x8081>
    0x22021c7: ret
    */
    throw "TODO: reconstruct 0x22021c0";
}
// XP2 pending 0x22021d0
const char * GameCore::Definition::MapCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x22021d0: lea    rax,[rip+0xc3bae4]        # 2e3dcbb <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x809b>
    0x22021d7: ret
    */
    throw "TODO: reconstruct 0x22021d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::MapGreatPersonClassesReferencePropertyBuilder
// XP2 pending 0x2299880
const char * GameCore::Definition::MapGreatPersonClassesReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2299880: lea    rax,[rip+0xbb75f5]        # 2e50e7c <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1b25c>
    0x2299887: ret
    */
    throw "TODO: reconstruct 0x2299880";
}
// XP2 pending 0x2299940
void GameCore::Definition::MapGreatPersonClassesReferencePropertyBuilder::AssignProperty(GameCore::Definition::Map * map, GameCore::Definition::Map_GreatPersonClassReferenceCollection && greatPersonClassesReference) {
    /* XP2 assembly
    0x2299940: jmp    1e263d0 <GameCore::Definition::Map::SetGreatPersonClassesReference(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Map_GreatPersonClass>&&)@plt>
    */
    throw "TODO: reconstruct 0x2299940";
}
#endif // XP2 scaffold
