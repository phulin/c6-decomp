
#if 0 // XP2 scaffold
// GameCore::Definition::TerrainCollectionBuilder
// XP2 pending 0x2219c40
GameCore::Definition::Terrain * GameCore::Definition::TerrainCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2219c40: push   r14
    0x2219c42: push   rbx
    0x2219c43: push   rax
    0x2219c44: mov    rbx,rdi
    0x2219c47: mov    edi,0xc8
    0x2219c4c: call   1e72570 <operator new(unsigned long)@plt>
    0x2219c51: mov    r14,rax
    0x2219c54: xorps  xmm0,xmm0
    0x2219c57: movaps XMMWORD PTR [r14+0xb0],xmm0
    0x2219c5f: movaps XMMWORD PTR [r14+0xa0],xmm0
    0x2219c67: movaps XMMWORD PTR [r14+0x90],xmm0
    0x2219c6f: movaps XMMWORD PTR [r14+0x80],xmm0
    0x2219c77: movaps XMMWORD PTR [r14+0x70],xmm0
    0x2219c7c: movaps XMMWORD PTR [r14+0x60],xmm0
    0x2219c81: movaps XMMWORD PTR [r14+0x50],xmm0
    0x2219c86: movaps XMMWORD PTR [r14+0x40],xmm0
    0x2219c8b: movaps XMMWORD PTR [r14+0x30],xmm0
    0x2219c90: movaps XMMWORD PTR [r14+0x20],xmm0
    0x2219c95: movaps XMMWORD PTR [r14+0x10],xmm0
    0x2219c9a: movaps XMMWORD PTR [r14],xmm0
    0x2219c9e: mov    QWORD PTR [r14+0xc0],0x0
    0x2219ca9: mov    rdi,r14
    0x2219cac: call   1e316b0 <GameCore::Definition::Terrain::Terrain()@plt>
    0x2219cb1: mov    rax,QWORD PTR [rbx]
    0x2219cb4: xor    esi,esi
    0x2219cb6: mov    rdi,rbx
    0x2219cb9: call   QWORD PTR [rax+0xf8]
    0x2219cbf: mov    rdi,r14
    0x2219cc2: mov    esi,eax
    0x2219cc4: call   1e979d0 <GameCore::Definition::Terrain::SetDatabaseRowId(int)@plt>
    0x2219cc9: mov    rax,QWORD PTR [rbx]
    0x2219ccc: mov    esi,0x1
    0x2219cd1: mov    rdi,rbx
    0x2219cd4: call   QWORD PTR [rax+0xf8]
    0x2219cda: mov    rdi,r14
    0x2219cdd: mov    esi,eax
    0x2219cdf: call   1e83c40 <GameCore::Definition::Terrain::SetAntiquityPriority(int)@plt>
    0x2219ce4: mov    rax,QWORD PTR [rbx]
    0x2219ce7: mov    esi,0x2
    0x2219cec: mov    rdi,rbx
    0x2219cef: call   QWORD PTR [rax+0xf8]
    0x2219cf5: mov    rdi,r14
    0x2219cf8: mov    esi,eax
    0x2219cfa: call   1f10f90 <GameCore::Definition::Terrain::SetAppeal(int)@plt>
    0x2219cff: mov    rax,QWORD PTR [rbx]
    0x2219d02: mov    esi,0x3
    0x2219d07: mov    rdi,rbx
    0x2219d0a: call   QWORD PTR [rax+0xf8]
    0x2219d10: mov    rdi,r14
    0x2219d13: mov    esi,eax
    0x2219d15: call   1f218f0 <GameCore::Definition::Terrain::SetDefenseModifier(int)@plt>
    0x2219d1a: mov    rax,QWORD PTR [rbx]
    0x2219d1d: mov    esi,0x4
    0x2219d22: mov    rdi,rbx
    0x2219d25: call   QWORD PTR [rax+0xf0]
    0x2219d2b: movzx  esi,al
    0x2219d2e: mov    rdi,r14
    0x2219d31: call   1f17360 <GameCore::Definition::Terrain::SetIsHills(bool)@plt>
    0x2219d36: mov    rax,QWORD PTR [rbx]
    0x2219d39: mov    esi,0x5
    0x2219d3e: mov    rdi,rbx
    0x2219d41: call   QWORD PTR [rax+0xf0]
    0x2219d47: movzx  esi,al
    0x2219d4a: mov    rdi,r14
    0x2219d4d: call   1e13770 <GameCore::Definition::Terrain::SetIsImpassable(bool)@plt>
    0x2219d52: mov    rax,QWORD PTR [rbx]
    0x2219d55: mov    esi,0x6
    0x2219d5a: mov    rdi,rbx
    0x2219d5d: call   QWORD PTR [rax+0xf8]
    0x2219d63: mov    rdi,r14
    0x2219d66: mov    esi,eax
    0x2219d68: call   1e56ad0 <GameCore::Definition::Terrain::SetInfluenceCost(int)@plt>
    0x2219d6d: mov    rax,QWORD PTR [rbx]
    0x2219d70: mov    esi,0x7
    0x2219d75: mov    rdi,rbx
    0x2219d78: call   QWORD PTR [rax+0xf0]
    0x2219d7e: movzx  esi,al
    0x2219d81: mov    rdi,r14
    0x2219d84: call   1ea4b10 <GameCore::Definition::Terrain::SetIsMountain(bool)@plt>
    0x2219d89: mov    rax,QWORD PTR [rbx]
    0x2219d8c: mov    esi,0x8
    0x2219d91: mov    rdi,rbx
    0x2219d94: call   QWORD PTR [rax+0xf8]
    0x2219d9a: mov    rdi,r14
    0x2219d9d: mov    esi,eax
    0x2219d9f: call   1e06b40 <GameCore::Definition::Terrain::SetMovementCost(int)@plt>
    0x2219da4: mov    rax,QWORD PTR [rbx]
    0x2219da7: mov    esi,0x9
    0x2219dac: mov    rdi,rbx
    0x2219daf: call   QWORD PTR [rax+0xe8]
    0x2219db5: mov    rdi,r14
    0x2219db8: mov    rsi,rax
    0x2219dbb: call   1e47530 <GameCore::Definition::Terrain::SetName(char const*)@plt>
    0x2219dc0: mov    rax,QWORD PTR [rbx]
    0x2219dc3: mov    esi,0xa
    0x2219dc8: mov    rdi,rbx
    0x2219dcb: call   QWORD PTR [rax+0xf0]
    0x2219dd1: movzx  esi,al
    0x2219dd4: mov    rdi,r14
    0x2219dd7: call   1f36560 <GameCore::Definition::Terrain::SetIsShallowWater(bool)@plt>
    0x2219ddc: mov    rax,QWORD PTR [rbx]
    0x2219ddf: mov    esi,0xb
    0x2219de4: mov    rdi,rbx
    0x2219de7: call   QWORD PTR [rax+0xf8]
    0x2219ded: mov    rdi,r14
    0x2219df0: mov    esi,eax
    0x2219df2: call   1e6bb60 <GameCore::Definition::Terrain::SetSightModifier(int)@plt>
    0x2219df7: mov    rax,QWORD PTR [rbx]
    0x2219dfa: mov    esi,0xc
    0x2219dff: mov    rdi,rbx
    0x2219e02: call   QWORD PTR [rax+0xf8]
    0x2219e08: mov    rdi,r14
    0x2219e0b: mov    esi,eax
    0x2219e0d: call   1ec1550 <GameCore::Definition::Terrain::SetSightThroughModifier(int)@plt>
    0x2219e12: mov    rax,QWORD PTR [rbx]
    0x2219e15: mov    esi,0xd
    0x2219e1a: mov    rdi,rbx
    0x2219e1d: call   QWORD PTR [rax+0xe8]
    0x2219e23: mov    rdi,r14
    0x2219e26: mov    rsi,rax
    0x2219e29: call   1ec99f0 <GameCore::Definition::Terrain::SetTerrainType(char const*)@plt>
    0x2219e2e: mov    rax,QWORD PTR [rbx]
    0x2219e31: mov    esi,0xe
    0x2219e36: mov    rdi,rbx
    0x2219e39: call   QWORD PTR [rax+0xf0]
    0x2219e3f: movzx  esi,al
    0x2219e42: mov    rdi,r14
    0x2219e45: call   1ebcd50 <GameCore::Definition::Terrain::SetIsWater(bool)@plt>
    0x2219e4a: mov    rax,r14
    0x2219e4d: add    rsp,0x8
    0x2219e51: pop    rbx
    0x2219e52: pop    r14
    0x2219e54: ret
    0x2219e55: mov    rbx,rax
    0x2219e58: mov    rdi,r14
    0x2219e5b: call   1e79f60 <operator delete(void*)@plt>
    0x2219e60: mov    rdi,rbx
    0x2219e63: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2219c40";
}
// XP2 pending 0x2219e70
const char * GameCore::Definition::TerrainCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x2219e70: lea    rax,[rip+0xc283be]        # 2e42235 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xc615>
    0x2219e77: ret
    */
    throw "TODO: reconstruct 0x2219e70";
}
// XP2 pending 0x2219e80
const char * GameCore::Definition::TerrainCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x2219e80: lea    rax,[rip+0xc283cc]        # 2e42253 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xc633>
    0x2219e87: ret
    */
    throw "TODO: reconstruct 0x2219e80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::TerrainImprovementAdjacentTerrainCollectionPropertyBuilder
// XP2 pending 0x2322820
const char * GameCore::Definition::TerrainImprovementAdjacentTerrainCollectionPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2322820: lea    rax,[rip+0xb34545]        # 2e56d6c <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x2114c>
    0x2322827: ret
    */
    throw "TODO: reconstruct 0x2322820";
}
// XP2 pending 0x2322830
void GameCore::Definition::TerrainImprovementAdjacentTerrainCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Terrain * terrain, GameCore::Definition::Improvement_ValidAdjacentTerrainReferenceCollection && improvementAdjacentTerrainCollection) {
    /* XP2 assembly
    0x2322830: jmp    1f33a20 <GameCore::Definition::Terrain::SetImprovementAdjacentTerrainCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidAdjacentTerrain>&&)@plt>
    */
    throw "TODO: reconstruct 0x2322830";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::TerrainImprovementCollectionPropertyBuilder
// XP2 pending 0x2322850
const char * GameCore::Definition::TerrainImprovementCollectionPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2322850: lea    rax,[rip+0xb345b8]        # 2e56e0f <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x211ef>
    0x2322857: ret
    */
    throw "TODO: reconstruct 0x2322850";
}
// XP2 pending 0x23228e0
void GameCore::Definition::TerrainImprovementCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Terrain * terrain, GameCore::Definition::Improvement_ValidTerrainReferenceCollection && improvementCollection) {
    /* XP2 assembly
    0x23228e0: jmp    1ee8110 <GameCore::Definition::Terrain::SetImprovementCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidTerrain>&&)@plt>
    */
    throw "TODO: reconstruct 0x23228e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::TerrainStartBiasTerrainCollectionPropertyBuilder
// XP2 pending 0x2322bc0
const char * GameCore::Definition::TerrainStartBiasTerrainCollectionPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2322bc0: lea    rax,[rip+0xb342e3]        # 2e56eaa <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x2128a>
    0x2322bc7: ret
    */
    throw "TODO: reconstruct 0x2322bc0";
}
// XP2 pending 0x2322bd0
void GameCore::Definition::TerrainStartBiasTerrainCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Terrain * terrain, GameCore::Definition::StartBiasTerrainReferenceCollection && startBiasTerrainCollection) {
    /* XP2 assembly
    0x2322bd0: jmp    1e9fa30 <GameCore::Definition::Terrain::SetStartBiasTerrainCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartBiasTerrain>&&)@plt>
    */
    throw "TODO: reconstruct 0x2322bd0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::TerrainTerrainClassesPropertyBuilder
// XP2 pending 0x2322bf0
const char * GameCore::Definition::TerrainTerrainClassesPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2322bf0: lea    rax,[rip+0xb34346]        # 2e56f3d <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x2131d>
    0x2322bf7: ret
    */
    throw "TODO: reconstruct 0x2322bf0";
}
// XP2 pending 0x2322c80
void GameCore::Definition::TerrainTerrainClassesPropertyBuilder::AssignProperty(GameCore::Definition::Terrain * terrain, GameCore::Definition::TerrainClassReferenceCollection && terrainClasses) {
    /* XP2 assembly
    0x2322c80: jmp    1fa89f0 <GameCore::Definition::Terrain::SetTerrainClasses(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::TerrainClass>&&)@plt>
    */
    throw "TODO: reconstruct 0x2322c80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::TerrainValidResourcesPropertyBuilder
// XP2 pending 0x2322f70
const char * GameCore::Definition::TerrainValidResourcesPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2322f70: lea    rax,[rip+0xb340aa]        # 2e57021 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x21401>
    0x2322f77: ret
    */
    throw "TODO: reconstruct 0x2322f70";
}
// XP2 pending 0x2322fb0
void GameCore::Definition::TerrainValidResourcesPropertyBuilder::AssignProperty(GameCore::Definition::Terrain * terrain, GameCore::Definition::ResourceReferenceCollection && validResources) {
    /* XP2 assembly
    0x2322fb0: jmp    1f44f10 <GameCore::Definition::Terrain::SetValidResources(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Resource>&&)@plt>
    */
    throw "TODO: reconstruct 0x2322fb0";
}
#endif // XP2 scaffold
