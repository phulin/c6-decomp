#include "xp2/GameCore/Definition/Terrain.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2194cd0
const GameCore::Definition::Improvement_ValidTerrainReferenceCollection & Terrain::GetImprovementCollection() const {
    /* XP2 assembly
    0x2194cd0: lea    rax,[rdi+0x68]
    0x2194cd4: ret
    */
    xp2::unimplemented(0x2194cd0);
}

// XP2 pending 0x2219be0
void Terrain::SetName(const char * name) {
    /* XP2 assembly
    0x2219be0: add    rdi,0x38
    0x2219be4: test   rsi,rsi
    0x2219be7: je     2219bee
    0x2219be9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2219bee: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x2219be0);
}

// XP2 pending 0x2271ee0
Terrain::Terrain() {
    /* XP2 assembly
    0x2271ee0: push   r15
    0x2271ee2: push   r14
    0x2271ee4: push   rbx
    0x2271ee5: mov    rbx,rdi
    0x2271ee8: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2271eed: mov    rax,QWORD PTR [rip+0x18af554]        # 3b21448 <vtable for GameCore::Definition::Terrain+0xf98e0>
    0x2271ef4: add    rax,0x10
    0x2271ef8: mov    QWORD PTR [rbx],rax
    0x2271efb: lea    r14,[rbx+0x38]
    0x2271eff: mov    rdi,r14
    0x2271f02: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2271f07: lea    rdi,[rbx+0x40]
    0x2271f0b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2271f10: lea    rdi,[rbx+0x50]
    0x2271f14: call   1e7eb80 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidAdjacentTerrain>::DefinitionReferenceCollection()@plt>
    0x2271f19: lea    rdi,[rbx+0x68]
    0x2271f1d: call   1e8ba40 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidTerrain>::DefinitionReferenceCollection()@plt>
    0x2271f22: mov    rdi,rbx
    0x2271f25: sub    rdi,0xffffffffffffff80
    0x2271f29: call   1e839c0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartBiasTerrain>::DefinitionReferenceCollection()@plt>
    0x2271f2e: lea    rdi,[rbx+0x98]
    0x2271f35: call   1f3da40 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::TerrainClass>::DefinitionReferenceCollection()@plt>
    0x2271f3a: add    rbx,0xb0
    0x2271f41: mov    rdi,rbx
    0x2271f44: pop    rbx
    0x2271f45: pop    r14
    0x2271f47: pop    r15
    0x2271f49: jmp    1e28940 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Resource>::DefinitionReferenceCollection()@plt>
    0x2271f4e: mov    r15,rax
    0x2271f51: mov    rdi,r14
    0x2271f54: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2271f59: jmp    2271f5e
    0x2271f5b: mov    r15,rax
    0x2271f5e: mov    rdi,rbx
    0x2271f61: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2271f66: mov    rdi,r15
    0x2271f69: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2271ee0);
}

// XP2 pending 0x2271f70
void Terrain::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x2271f70: mov    DWORD PTR [rdi+0x10],esi
    0x2271f73: ret
    */
    xp2::unimplemented(0x2271f70);
}

// XP2 pending 0x2271f80
void Terrain::SetAntiquityPriority(int32_t antiquityPriority) {
    /* XP2 assembly
    0x2271f80: mov    DWORD PTR [rdi+0x1c],esi
    0x2271f83: ret
    */
    xp2::unimplemented(0x2271f80);
}

// XP2 pending 0x2271f90
void Terrain::SetAppeal(int32_t appeal) {
    /* XP2 assembly
    0x2271f90: mov    DWORD PTR [rdi+0x20],esi
    0x2271f93: ret
    */
    xp2::unimplemented(0x2271f90);
}

// XP2 pending 0x2271fa0
void Terrain::SetDefenseModifier(int32_t defenseModifier) {
    /* XP2 assembly
    0x2271fa0: mov    DWORD PTR [rdi+0x24],esi
    0x2271fa3: ret
    */
    xp2::unimplemented(0x2271fa0);
}

// XP2 pending 0x2271fb0
void Terrain::SetIsHills(bool hills) {
    /* XP2 assembly
    0x2271fb0: mov    al,BYTE PTR [rdi+0x48]
    0x2271fb3: and    al,0xfe
    0x2271fb5: or     al,sil
    0x2271fb8: mov    BYTE PTR [rdi+0x48],al
    0x2271fbb: ret
    */
    xp2::unimplemented(0x2271fb0);
}

// XP2 pending 0x2271fc0
void Terrain::SetIsImpassable(bool impassable) {
    /* XP2 assembly
    0x2271fc0: mov    al,BYTE PTR [rdi+0x48]
    0x2271fc3: add    sil,sil
    0x2271fc6: and    al,0xfd
    0x2271fc8: or     al,sil
    0x2271fcb: mov    BYTE PTR [rdi+0x48],al
    0x2271fce: ret
    */
    xp2::unimplemented(0x2271fc0);
}

// XP2 pending 0x2271fd0
void Terrain::SetInfluenceCost(int32_t influenceCost) {
    /* XP2 assembly
    0x2271fd0: mov    DWORD PTR [rdi+0x28],esi
    0x2271fd3: ret
    */
    xp2::unimplemented(0x2271fd0);
}

// XP2 pending 0x2271ff0
void Terrain::SetMovementCost(int32_t movementCost) {
    /* XP2 assembly
    0x2271ff0: mov    DWORD PTR [rdi+0x2c],esi
    0x2271ff3: ret
    */
    xp2::unimplemented(0x2271ff0);
}

// XP2 pending 0x2272000
void Terrain::SetIsShallowWater(bool shallowWater) {
    /* XP2 assembly
    0x2272000: mov    al,BYTE PTR [rdi+0x48]
    0x2272003: shl    sil,0x3
    0x2272007: and    al,0xf7
    0x2272009: or     al,sil
    0x227200c: mov    BYTE PTR [rdi+0x48],al
    0x227200f: ret
    */
    xp2::unimplemented(0x2272000);
}

// XP2 pending 0x2272010
void Terrain::SetSightModifier(int32_t sightModifier) {
    /* XP2 assembly
    0x2272010: mov    DWORD PTR [rdi+0x30],esi
    0x2272013: ret
    */
    xp2::unimplemented(0x2272010);
}

// XP2 pending 0x2272020
void Terrain::SetSightThroughModifier(int32_t sightThroughModifier) {
    /* XP2 assembly
    0x2272020: mov    DWORD PTR [rdi+0x34],esi
    0x2272023: ret
    */
    xp2::unimplemented(0x2272020);
}

// XP2 pending 0x2272030
void Terrain::SetIsWater(bool water) {
    /* XP2 assembly
    0x2272030: mov    al,BYTE PTR [rdi+0x48]
    0x2272033: shl    sil,0x4
    0x2272037: and    al,0xef
    0x2272039: or     al,sil
    0x227203c: mov    BYTE PTR [rdi+0x48],al
    0x227203f: ret
    */
    xp2::unimplemented(0x2272030);
}

// XP2 pending 0x2280d00
// XP2 pending 0x2280d70
Terrain::~Terrain() {
    /* XP2 assembly
    0x2280d00: push   rbx
    0x2280d01: mov    rbx,rdi
    0x2280d04: mov    rax,QWORD PTR [rip+0x18a073d]        # 3b21448 <vtable for GameCore::Definition::Terrain+0xf98e0>
    0x2280d0b: add    rax,0x10
    0x2280d0f: mov    QWORD PTR [rbx],rax
    0x2280d12: lea    rdi,[rbx+0xb0]
    0x2280d19: call   1eee030 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Resource>::~DefinitionReferenceCollection()@plt>
    0x2280d1e: lea    rdi,[rbx+0x98]
    0x2280d25: call   1f86690 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::TerrainClass>::~DefinitionReferenceCollection()@plt>
    0x2280d2a: mov    rdi,rbx
    0x2280d2d: sub    rdi,0xffffffffffffff80
    0x2280d31: call   1e9a980 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartBiasTerrain>::~DefinitionReferenceCollection()@plt>
    0x2280d36: lea    rdi,[rbx+0x68]
    0x2280d3a: call   1f201b0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidTerrain>::~DefinitionReferenceCollection()@plt>
    0x2280d3f: lea    rdi,[rbx+0x50]
    0x2280d43: call   1e4ef10 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidAdjacentTerrain>::~DefinitionReferenceCollection()@plt>
    0x2280d48: lea    rdi,[rbx+0x40]
    0x2280d4c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2280d51: lea    rdi,[rbx+0x38]
    0x2280d55: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2280d5a: mov    rdi,rbx
    0x2280d5d: pop    rbx
    0x2280d5e: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x2280d70: push   rbx
    0x2280d71: mov    rbx,rdi
    0x2280d74: call   1eece00 <GameCore::Definition::Terrain::~Terrain()@plt>
    0x2280d79: mov    rdi,rbx
    0x2280d7c: pop    rbx
    0x2280d7d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2280d00);
}

// XP2 pending 0x22821c0
int32_t Terrain::GetDatabaseRowId() const {
    /* XP2 assembly
    0x22821c0: mov    eax,DWORD PTR [rdi+0x10]
    0x22821c3: ret
    */
    xp2::unimplemented(0x22821c0);
}

// XP2 pending 0x230b4b0
void Terrain::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x230b4b0: mov    DWORD PTR [rdi+0x14],esi
    0x230b4b3: ret
    */
    xp2::unimplemented(0x230b4b0);
}

// XP2 pending 0x231e980
void Terrain::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231e980: push   r14
    0x231e982: push   rbx
    0x231e983: push   rax
    0x231e984: mov    r14,rsi
    0x231e987: mov    rbx,rdi
    0x231e98a: call   1f241c0 <GameCore::Definition::Terrain::GetTypeName() const@plt>
    0x231e98f: mov    rdi,rbx
    0x231e992: mov    rsi,r14
    0x231e995: mov    rdx,rax
    0x231e998: add    rsp,0x8
    0x231e99c: pop    rbx
    0x231e99d: pop    r14
    0x231e99f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    xp2::unimplemented(0x231e980);
}

// XP2 pending 0x2322840
void Terrain::SetImprovementAdjacentTerrainCollection(GameCore::Definition::Improvement_ValidAdjacentTerrainReferenceCollection && improvementAdjacentTerrainCollection) {
    /* XP2 assembly
    0x2322840: add    rdi,0x50
    0x2322844: jmp    1e71770 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidAdjacentTerrain>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidAdjacentTerrain>&&)@plt>
    */
    xp2::unimplemented(0x2322840);
}

// XP2 pending 0x2322b20
void Terrain::SetImprovementCollection(GameCore::Definition::Improvement_ValidTerrainReferenceCollection && improvementCollection) {
    /* XP2 assembly
    0x2322b20: add    rdi,0x68
    0x2322b24: jmp    1e265e0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidTerrain>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidTerrain>&&)@plt>
    */
    xp2::unimplemented(0x2322b20);
}

// XP2 pending 0x2322be0
void Terrain::SetStartBiasTerrainCollection(GameCore::Definition::StartBiasTerrainReferenceCollection && startBiasTerrainCollection) {
    /* XP2 assembly
    0x2322be0: sub    rdi,0xffffffffffffff80
    0x2322be4: jmp    1e1b770 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartBiasTerrain>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartBiasTerrain>&&)@plt>
    */
    xp2::unimplemented(0x2322be0);
}

// XP2 pending 0x2322ed0
void Terrain::SetTerrainClasses(GameCore::Definition::TerrainClassReferenceCollection && terrainClasses) {
    /* XP2 assembly
    0x2322ed0: add    rdi,0x98
    0x2322ed7: jmp    1e8ef20 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::TerrainClass>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::TerrainClass>&&)@plt>
    */
    xp2::unimplemented(0x2322ed0);
}

// XP2 pending 0x23231f0
void Terrain::SetValidResources(GameCore::Definition::ResourceReferenceCollection && validResources) {
    /* XP2 assembly
    0x23231f0: add    rdi,0xb0
    0x23231f7: jmp    1f54a30 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Resource>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Resource>&&)@plt>
    */
    xp2::unimplemented(0x23231f0);
}

// XP2 pending 0x295ba70
const char * Terrain::GetName() const {
    /* XP2 assembly
    0x295ba70: add    rdi,0x38
    0x295ba74: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    xp2::unimplemented(0x295ba70);
}

} // namespace xp2::GameCore::Definition
