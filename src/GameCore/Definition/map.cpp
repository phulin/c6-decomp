#include "GameCore/Definition/map.hpp"

namespace GameCore::Definition {

// XP2 pending 0x2201e50
void Map::SetDescription(const char * description) {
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
    ::xp2::unimplemented(0x2201e50);
}

// XP2 pending 0x2201eb0
void Map::SetMapSizeType(const char * mapSizeType) {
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
    ::xp2::unimplemented(0x2201eb0);
}

// XP2 pending 0x2201ef0
void Map::SetName(const char * name) {
    /* XP2 assembly
    0x2201ef0: add    rdi,0x68
    0x2201ef4: test   rsi,rsi
    0x2201ef7: je     2201efe
    0x2201ef9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2201efe: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    ::xp2::unimplemented(0x2201ef0);
}

// XP2 pending 0x223e600
void Map::Construct() {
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
    ::xp2::unimplemented(0x223e600);
}

// XP2 pending 0x223e690
void Map::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x223e690: mov    DWORD PTR [rdi+0x10],esi
    0x223e693: ret
    */
    ::xp2::unimplemented(0x223e690);
}

// XP2 pending 0x223e6a0
void Map::SetContinents(int32_t continents) {
    /* XP2 assembly
    0x223e6a0: mov    DWORD PTR [rdi+0x1c],esi
    0x223e6a3: ret
    */
    ::xp2::unimplemented(0x223e6a0);
}

// XP2 pending 0x223e6b0
void Map::SetDefaultPlayers(int32_t defaultPlayers) {
    /* XP2 assembly
    0x223e6b0: mov    DWORD PTR [rdi+0x20],esi
    0x223e6b3: ret
    */
    ::xp2::unimplemented(0x223e6b0);
}

// XP2 pending 0x223e6c0
void Map::SetEstimatedNumCities(int32_t estimatedNumCities) {
    /* XP2 assembly
    0x223e6c0: mov    DWORD PTR [rdi+0x24],esi
    0x223e6c3: ret
    */
    ::xp2::unimplemented(0x223e6c0);
}

// XP2 pending 0x223e6d0
void Map::SetFeatureGrainChange(int32_t featureGrainChange) {
    /* XP2 assembly
    0x223e6d0: mov    DWORD PTR [rdi+0x28],esi
    0x223e6d3: ret
    */
    ::xp2::unimplemented(0x223e6d0);
}

// XP2 pending 0x223e6e0
void Map::SetFogTilesPerBarbarianCamp(int32_t fogTilesPerBarbarianCamp) {
    /* XP2 assembly
    0x223e6e0: mov    DWORD PTR [rdi+0x2c],esi
    0x223e6e3: ret
    */
    ::xp2::unimplemented(0x223e6e0);
}

// XP2 pending 0x223e6f0
void Map::SetGridHeight(int32_t gridHeight) {
    /* XP2 assembly
    0x223e6f0: mov    DWORD PTR [rdi+0x30],esi
    0x223e6f3: ret
    */
    ::xp2::unimplemented(0x223e6f0);
}

// XP2 pending 0x223e700
void Map::SetGridWidth(int32_t gridWidth) {
    /* XP2 assembly
    0x223e700: mov    DWORD PTR [rdi+0x34],esi
    0x223e703: ret
    */
    ::xp2::unimplemented(0x223e700);
}

// XP2 pending 0x223e710
void Map::SetNumCitiesPolicyCostMod(int32_t numCitiesPolicyCostMod) {
    /* XP2 assembly
    0x223e710: mov    DWORD PTR [rdi+0x38],esi
    0x223e713: ret
    */
    ::xp2::unimplemented(0x223e710);
}

// XP2 pending 0x223e720
void Map::SetNumCitiesTechCostMod(int32_t numCitiesTechCostMod) {
    /* XP2 assembly
    0x223e720: mov    DWORD PTR [rdi+0x3c],esi
    0x223e723: ret
    */
    ::xp2::unimplemented(0x223e720);
}

// XP2 pending 0x223e730
void Map::SetNumCitiesUnhealthPercent(int32_t numCitiesUnhealthPercent) {
    /* XP2 assembly
    0x223e730: mov    DWORD PTR [rdi+0x40],esi
    0x223e733: ret
    */
    ::xp2::unimplemented(0x223e730);
}

// XP2 pending 0x223e740
void Map::SetNumNaturalWonders(int32_t numNaturalWonders) {
    /* XP2 assembly
    0x223e740: mov    DWORD PTR [rdi+0x44],esi
    0x223e743: ret
    */
    ::xp2::unimplemented(0x223e740);
}

// XP2 pending 0x223e750
void Map::SetPlateValue(int32_t plateValue) {
    /* XP2 assembly
    0x223e750: mov    DWORD PTR [rdi+0x48],esi
    0x223e753: ret
    */
    ::xp2::unimplemented(0x223e750);
}

// XP2 pending 0x223e760
void Map::SetResearchPercent(int32_t researchPercent) {
    /* XP2 assembly
    0x223e760: mov    DWORD PTR [rdi+0x4c],esi
    0x223e763: ret
    */
    ::xp2::unimplemented(0x223e760);
}

// XP2 pending 0x223e770
void Map::SetTargetNumCities(int32_t targetNumCities) {
    /* XP2 assembly
    0x223e770: mov    DWORD PTR [rdi+0x50],esi
    0x223e773: ret
    */
    ::xp2::unimplemented(0x223e770);
}

// XP2 pending 0x223e780
void Map::SetTerrainGrainChange(int32_t terrainGrainChange) {
    /* XP2 assembly
    0x223e780: mov    DWORD PTR [rdi+0x54],esi
    0x223e783: ret
    */
    ::xp2::unimplemented(0x223e780);
}

// XP2 pending 0x223e790
void Map::SetUnitNameModifier(int32_t unitNameModifier) {
    /* XP2 assembly
    0x223e790: mov    DWORD PTR [rdi+0x58],esi
    0x223e793: ret
    */
    ::xp2::unimplemented(0x223e790);
}

// XP2 pending 0x227dda0
// XP2 pending 0x227dde0
void Map::Destruct() {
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
    /* XP2 assembly
    0x227dde0: push   rbx
    0x227dde1: mov    rbx,rdi
    0x227dde4: call   1f200f0 <GameCore::Definition::Map::~Map()@plt>
    0x227dde9: mov    rdi,rbx
    0x227ddec: pop    rbx
    0x227dded: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x227dda0);
}

// XP2 pending 0x22998b0
int32_t Map::GetDatabaseRowId() const {
    /* XP2 assembly
    0x22998b0: mov    eax,DWORD PTR [rdi+0x10]
    0x22998b3: ret
    */
    ::xp2::unimplemented(0x22998b0);
}

// XP2 pending 0x2299b90
void Map::SetGreatPersonClassesReference(GameCore::Definition::Map_GreatPersonClassReferenceCollection && greatPersonClassesReference) {
    /* XP2 assembly
    0x2299b90: sub    rdi,0xffffffffffffff80
    0x2299b94: jmp    1e98150 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Map_GreatPersonClass>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Map_GreatPersonClass>&&)@plt>
    */
    ::xp2::unimplemented(0x2299b90);
}

// XP2 pending 0x22e40f0
void Map::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22e40f0: mov    DWORD PTR [rdi+0x14],esi
    0x22e40f3: ret
    */
    ::xp2::unimplemented(0x22e40f0);
}

// XP2 pending 0x231cdd0
void Map::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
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
    ::xp2::unimplemented(0x231cdd0);
}

// XP2 pending 0x231ce00
const char * Map::GetTypeName() const {
    /* XP2 assembly
    0x231ce00: add    rdi,0x60
    0x231ce04: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    ::xp2::unimplemented(0x231ce00);
}

// XP2 pending 0x2907330
const char * Map::GetMapSizeType() const {
    /* XP2 assembly
    0x2907330: add    rdi,0x60
    0x2907334: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    ::xp2::unimplemented(0x2907330);
}

// XP2 pending 0x295bce0
const char * Map::GetName() const {
    /* XP2 assembly
    0x295bce0: add    rdi,0x68
    0x295bce4: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    ::xp2::unimplemented(0x295bce0);
}

} // namespace GameCore::Definition
