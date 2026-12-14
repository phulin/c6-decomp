
#if 0 // XP2 scaffold
// GameCore::Definition::ResourceCollectionBuilder
// XP2 pending 0x22152e0
GameCore::Definition::Resource * GameCore::Definition::ResourceCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x22152e0: push   r14
    0x22152e2: push   rbx
    0x22152e3: push   rax
    0x22152e4: mov    rbx,rdi
    0x22152e7: mov    edi,0x160
    0x22152ec: call   1e72570 <operator new(unsigned long)@plt>
    0x22152f1: mov    r14,rax
    0x22152f4: xor    esi,esi
    0x22152f6: mov    edx,0x160
    0x22152fb: mov    rdi,r14
    0x22152fe: call   1f59c70 <memset@plt>
    0x2215303: mov    rdi,r14
    0x2215306: call   1f79a80 <GameCore::Definition::Resource::Resource()@plt>
    0x221530b: mov    rax,QWORD PTR [rbx]
    0x221530e: xor    esi,esi
    0x2215310: mov    rdi,rbx
    0x2215313: call   QWORD PTR [rax+0xf8]
    0x2215319: mov    rdi,r14
    0x221531c: mov    esi,eax
    0x221531e: call   1eed680 <GameCore::Definition::Resource::SetDatabaseRowId(int)@plt>
    0x2215323: mov    rax,QWORD PTR [rbx]
    0x2215326: mov    esi,0x1
    0x221532b: mov    rdi,rbx
    0x221532e: call   QWORD PTR [rax+0xf0]
    0x2215334: movzx  esi,al
    0x2215337: mov    rdi,r14
    0x221533a: call   1faa560 <GameCore::Definition::Resource::SetIsAdjacentToLand(bool)@plt>
    0x221533f: mov    rax,QWORD PTR [rbx]
    0x2215342: mov    esi,0x2
    0x2215347: mov    rdi,rbx
    0x221534a: call   QWORD PTR [rax+0xf0]
    0x2215350: movzx  esi,al
    0x2215353: mov    rdi,r14
    0x2215356: call   1f75140 <GameCore::Definition::Resource::SetIsClumped(bool)@plt>
    0x221535b: mov    rax,QWORD PTR [rbx]
    0x221535e: mov    esi,0x3
    0x2215363: mov    rdi,rbx
    0x2215366: call   QWORD PTR [rax+0xf8]
    0x221536c: mov    rdi,r14
    0x221536f: mov    esi,eax
    0x2215371: call   1eb7130 <GameCore::Definition::Resource::SetFrequency(int)@plt>
    0x2215376: mov    rax,QWORD PTR [rbx]
    0x2215379: mov    esi,0x4
    0x221537e: mov    rdi,rbx
    0x2215381: call   QWORD PTR [rax+0xf8]
    0x2215387: mov    rdi,r14
    0x221538a: mov    esi,eax
    0x221538c: call   1f2c1e0 <GameCore::Definition::Resource::SetHappiness(int)@plt>
    0x2215391: mov    rax,QWORD PTR [rbx]
    0x2215394: mov    esi,0x5
    0x2215399: mov    rdi,rbx
    0x221539c: call   QWORD PTR [rax+0xf0]
    0x22153a2: movzx  esi,al
    0x22153a5: mov    rdi,r14
    0x22153a8: call   1f95960 <GameCore::Definition::Resource::SetIsLakeEligible(bool)@plt>
    0x22153ad: mov    rax,QWORD PTR [rbx]
    0x22153b0: mov    esi,0x6
    0x22153b5: mov    rdi,rbx
    0x22153b8: call   QWORD PTR [rax+0xe8]
    0x22153be: mov    rdi,r14
    0x22153c1: mov    rsi,rax
    0x22153c4: call   1ef3770 <GameCore::Definition::Resource::SetName(char const*)@plt>
    0x22153c9: mov    rax,QWORD PTR [rbx]
    0x22153cc: mov    esi,0x7
    0x22153d1: mov    rdi,rbx
    0x22153d4: call   QWORD PTR [rax+0xf0]
    0x22153da: movzx  esi,al
    0x22153dd: mov    rdi,r14
    0x22153e0: call   1e77610 <GameCore::Definition::Resource::SetIsNoRiver(bool)@plt>
    0x22153e5: mov    rax,QWORD PTR [rbx]
    0x22153e8: mov    esi,0x8
    0x22153ed: mov    rdi,rbx
    0x22153f0: call   QWORD PTR [rax+0xe8]
    0x22153f6: mov    rdi,r14
    0x22153f9: mov    rsi,rax
    0x22153fc: call   1e4b6d0 <GameCore::Definition::Resource::SetPeakEra(char const*)@plt>
    0x2215401: mov    rax,QWORD PTR [rbx]
    0x2215404: mov    esi,0x9
    0x2215409: mov    rdi,rbx
    0x221540c: call   QWORD PTR [rax+0xd0]
    0x2215412: cmp    eax,0x5
    0x2215415: jne    221541e
    0x2215417: xor    esi,esi
    0x2215419: mov    rdi,r14
    0x221541c: jmp    2215435
    0x221541e: mov    rax,QWORD PTR [rbx]
    0x2215421: mov    esi,0x9
    0x2215426: mov    rdi,rbx
    0x2215429: call   QWORD PTR [rax+0xe8]
    0x221542f: mov    rdi,r14
    0x2215432: mov    rsi,rax
    0x2215435: call   1f70e60 <GameCore::Definition::Resource::SetPrereqCivic(char const*)@plt>
    0x221543a: mov    rax,QWORD PTR [rbx]
    0x221543d: mov    esi,0xa
    0x2215442: mov    rdi,rbx
    0x2215445: call   QWORD PTR [rax+0xd0]
    0x221544b: cmp    eax,0x5
    0x221544e: jne    2215457
    0x2215450: xor    esi,esi
    0x2215452: mov    rdi,r14
    0x2215455: jmp    221546e
    0x2215457: mov    rax,QWORD PTR [rbx]
    0x221545a: mov    esi,0xa
    0x221545f: mov    rdi,rbx
    0x2215462: call   QWORD PTR [rax+0xe8]
    0x2215468: mov    rdi,r14
    0x221546b: mov    rsi,rax
    0x221546e: call   1f31a20 <GameCore::Definition::Resource::SetPrereqTech(char const*)@plt>
    0x2215473: mov    rax,QWORD PTR [rbx]
    0x2215476: mov    esi,0xb
    0x221547b: mov    rdi,rbx
    0x221547e: call   QWORD PTR [rax+0xf0]
    0x2215484: movzx  esi,al
    0x2215487: mov    rdi,r14
    0x221548a: call   1f92600 <GameCore::Definition::Resource::SetIsRequiresRiver(bool)@plt>
    0x221548f: mov    rax,QWORD PTR [rbx]
    0x2215492: mov    esi,0xc
    0x2215497: mov    rdi,rbx
    0x221549a: call   QWORD PTR [rax+0xe8]
    0x22154a0: mov    rdi,r14
    0x22154a3: mov    rsi,rax
    0x22154a6: call   1f8bd00 <GameCore::Definition::Resource::SetResourceClassType(char const*)@plt>
    0x22154ab: mov    rax,QWORD PTR [rbx]
    0x22154ae: mov    esi,0xd
    0x22154b3: mov    rdi,rbx
    0x22154b6: call   QWORD PTR [rax+0xe8]
    0x22154bc: mov    rdi,r14
    0x22154bf: mov    rsi,rax
    0x22154c2: call   1f05570 <GameCore::Definition::Resource::SetResourceType(char const*)@plt>
    0x22154c7: mov    rax,QWORD PTR [rbx]
    0x22154ca: mov    esi,0xe
    0x22154cf: mov    rdi,rbx
    0x22154d2: call   QWORD PTR [rax+0xf8]
    0x22154d8: mov    rdi,r14
    0x22154db: mov    esi,eax
    0x22154dd: call   1e8e0a0 <GameCore::Definition::Resource::SetRevealedEra(int)@plt>
    0x22154e2: mov    rax,QWORD PTR [rbx]
    0x22154e5: mov    esi,0xf
    0x22154ea: mov    rdi,rbx
    0x22154ed: call   QWORD PTR [rax+0xf8]
    0x22154f3: mov    rdi,r14
    0x22154f6: mov    esi,eax
    0x22154f8: call   1f4cf80 <GameCore::Definition::Resource::SetSeaFrequency(int)@plt>
    0x22154fd: mov    rax,r14
    0x2215500: add    rsp,0x8
    0x2215504: pop    rbx
    0x2215505: pop    r14
    0x2215507: ret
    0x2215508: mov    rbx,rax
    0x221550b: mov    rdi,r14
    0x221550e: call   1e79f60 <operator delete(void*)@plt>
    0x2215513: mov    rdi,rbx
    0x2215516: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x22152e0";
}
// XP2 pending 0x2215520
const char * GameCore::Definition::ResourceCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x2215520: lea    rax,[rip+0xc2b2c8]        # 2e407ef <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xabcf>
    0x2215527: ret
    */
    throw "TODO: reconstruct 0x2215520";
}
// XP2 pending 0x2215530
const char * GameCore::Definition::ResourceCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x2215530: lea    rax,[rip+0xc2b2d7]        # 2e4080e <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xabee>
    0x2215537: ret
    */
    throw "TODO: reconstruct 0x2215530";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ResourceHarvestsPropertyBuilder
// XP2 pending 0x231f870
const char * GameCore::Definition::ResourceHarvestsPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x231f870: lea    rax,[rip+0xb349a9]        # 2e54220 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1e600>
    0x231f877: ret
    */
    throw "TODO: reconstruct 0x231f870";
}
// XP2 pending 0x231f900
void GameCore::Definition::ResourceHarvestsPropertyBuilder::AssignProperty(GameCore::Definition::Resource * resource, GameCore::Definition::Resource_HarvestReferenceCollection && harvests) {
    /* XP2 assembly
    0x231f900: jmp    1f95b10 <GameCore::Definition::Resource::SetHarvests(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Resource_Harvest>&&)@plt>
    */
    throw "TODO: reconstruct 0x231f900";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ResourceImprovementAdjacentResourceCollectionPropertyBuilder
// XP2 pending 0x231fbf0
const char * GameCore::Definition::ResourceImprovementAdjacentResourceCollectionPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x231fbf0: lea    rax,[rip+0xb346bf]        # 2e542b6 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1e696>
    0x231fbf7: ret
    */
    throw "TODO: reconstruct 0x231fbf0";
}
// XP2 pending 0x231fc00
void GameCore::Definition::ResourceImprovementAdjacentResourceCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Resource * resource, GameCore::Definition::Improvement_ValidAdjacentResourceReferenceCollection && improvementAdjacentResourceCollection) {
    /* XP2 assembly
    0x231fc00: jmp    1ed0130 <GameCore::Definition::Resource::SetImprovementAdjacentResourceCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidAdjacentResource>&&)@plt>
    */
    throw "TODO: reconstruct 0x231fc00";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ResourceImprovementCollectionPropertyBuilder
// XP2 pending 0x231fc20
const char * GameCore::Definition::ResourceImprovementCollectionPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x231fc20: lea    rax,[rip+0xb34736]        # 2e5435d <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1e73d>
    0x231fc27: ret
    */
    throw "TODO: reconstruct 0x231fc20";
}
// XP2 pending 0x231fc30
void GameCore::Definition::ResourceImprovementCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Resource * resource, GameCore::Definition::Improvement_ValidResourceReferenceCollection && improvementCollection) {
    /* XP2 assembly
    0x231fc30: jmp    1f5eba0 <GameCore::Definition::Resource::SetImprovementCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidResource>&&)@plt>
    */
    throw "TODO: reconstruct 0x231fc30";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ResourcePrereqCivicReferencePropertyBuilder
// XP2 pending 0x231fc50
const char * GameCore::Definition::ResourcePrereqCivicReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x231fc50: lea    rax,[rip+0xb347a5]        # 2e543fc <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1e7dc>
    0x231fc57: ret
    */
    throw "TODO: reconstruct 0x231fc50";
}
// XP2 pending 0x231fc60
void GameCore::Definition::ResourcePrereqCivicReferencePropertyBuilder::AssignProperty(GameCore::Definition::Resource * resource, const GameCore::Definition::Civic * prereqCivicReference) {
    /* XP2 assembly
    0x231fc60: jmp    1f6c0a0 <GameCore::Definition::Resource::SetPrereqCivicReference(GameCore::Definition::Civic const*)@plt>
    */
    throw "TODO: reconstruct 0x231fc60";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ResourcePrereqTechReferencePropertyBuilder
// XP2 pending 0x231fc80
const char * GameCore::Definition::ResourcePrereqTechReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x231fc80: lea    rax,[rip+0xb34804]        # 2e5448b <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1e86b>
    0x231fc87: ret
    */
    throw "TODO: reconstruct 0x231fc80";
}
// XP2 pending 0x231fc90
void GameCore::Definition::ResourcePrereqTechReferencePropertyBuilder::AssignProperty(GameCore::Definition::Resource * resource, const GameCore::Definition::Technology * prereqTechReference) {
    /* XP2 assembly
    0x231fc90: jmp    1f599d0 <GameCore::Definition::Resource::SetPrereqTechReference(GameCore::Definition::Technology const*)@plt>
    */
    throw "TODO: reconstruct 0x231fc90";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ResourceResourceProjectCollectionPropertyBuilder
// XP2 pending 0x231fcb0
const char * GameCore::Definition::ResourceResourceProjectCollectionPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x231fcb0: lea    rax,[rip+0xb3486d]        # 2e54524 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1e904>
    0x231fcb7: ret
    */
    throw "TODO: reconstruct 0x231fcb0";
}
// XP2 pending 0x231fcc0
void GameCore::Definition::ResourceResourceProjectCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Resource * resource, GameCore::Definition::ProjectReferenceCollection && resourceProjectCollection) {
    /* XP2 assembly
    0x231fcc0: jmp    1f62c90 <GameCore::Definition::Resource::SetResourceProjectCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Project>&&)@plt>
    */
    throw "TODO: reconstruct 0x231fcc0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ResourceStartBiasResourceCollectionPropertyBuilder
// XP2 pending 0x231fce0
const char * GameCore::Definition::ResourceStartBiasResourceCollectionPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x231fce0: lea    rax,[rip+0xb348cc]        # 2e545b3 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1e993>
    0x231fce7: ret
    */
    throw "TODO: reconstruct 0x231fce0";
}
// XP2 pending 0x231fcf0
void GameCore::Definition::ResourceStartBiasResourceCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Resource * resource, GameCore::Definition::StartBiasResourceReferenceCollection && startBiasResourceCollection) {
    /* XP2 assembly
    0x231fcf0: jmp    1f31490 <GameCore::Definition::Resource::SetStartBiasResourceCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartBiasResource>&&)@plt>
    */
    throw "TODO: reconstruct 0x231fcf0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ResourceStrategicUnitCollectionPropertyBuilder
// XP2 pending 0x231fd10
const char * GameCore::Definition::ResourceStrategicUnitCollectionPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x231fd10: lea    rax,[rip+0xb34933]        # 2e5464a <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1ea2a>
    0x231fd17: ret
    */
    throw "TODO: reconstruct 0x231fd10";
}
// XP2 pending 0x231fd20
void GameCore::Definition::ResourceStrategicUnitCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Resource * resource, GameCore::Definition::UnitReferenceCollection && strategicUnitCollection) {
    /* XP2 assembly
    0x231fd20: jmp    1e97e80 <GameCore::Definition::Resource::SetStrategicUnitCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit>&&)@plt>
    */
    throw "TODO: reconstruct 0x231fd20";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ResourceTradeRouteYieldChangesPropertyBuilder
// XP2 pending 0x231fd40
const char * GameCore::Definition::ResourceTradeRouteYieldChangesPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x231fd40: lea    rax,[rip+0xb34992]        # 2e546d9 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1eab9>
    0x231fd47: ret
    */
    throw "TODO: reconstruct 0x231fd40";
}
// XP2 pending 0x231fdd0
void GameCore::Definition::ResourceTradeRouteYieldChangesPropertyBuilder::AssignProperty(GameCore::Definition::Resource * resource, GameCore::Definition::Resource_TradeRouteYieldReferenceCollection && tradeRouteYieldChanges) {
    /* XP2 assembly
    0x231fdd0: jmp    1f34520 <GameCore::Definition::Resource::SetTradeRouteYieldChanges(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Resource_TradeRouteYield>&&)@plt>
    */
    throw "TODO: reconstruct 0x231fdd0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ResourceValidTerrainsPropertyBuilder
// XP2 pending 0x23200c0
const char * GameCore::Definition::ResourceValidTerrainsPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x23200c0: lea    rax,[rip+0xb346b0]        # 2e54777 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1eb57>
    0x23200c7: ret
    */
    throw "TODO: reconstruct 0x23200c0";
}
// XP2 pending 0x23200d0
void GameCore::Definition::ResourceValidTerrainsPropertyBuilder::AssignProperty(GameCore::Definition::Resource * resource, GameCore::Definition::TerrainReferenceCollection && validTerrains) {
    /* XP2 assembly
    0x23200d0: jmp    1f96770 <GameCore::Definition::Resource::SetValidTerrains(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain>&&)@plt>
    */
    throw "TODO: reconstruct 0x23200d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ResourceYieldChangeCollectionPropertyBuilder
// XP2 pending 0x23200f0
const char * GameCore::Definition::ResourceYieldChangeCollectionPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x23200f0: lea    rax,[rip+0xb34758]        # 2e5484f <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1ec2f>
    0x23200f7: ret
    */
    throw "TODO: reconstruct 0x23200f0";
}
// XP2 pending 0x2320180
void GameCore::Definition::ResourceYieldChangeCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Resource * resource, GameCore::Definition::Resource_YieldChangeReferenceCollection && yieldChangeCollection) {
    /* XP2 assembly
    0x2320180: jmp    1f464a0 <GameCore::Definition::Resource::SetYieldChangeCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Resource_YieldChange>&&)@plt>
    */
    throw "TODO: reconstruct 0x2320180";
}
#endif // XP2 scaffold
