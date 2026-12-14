#include "xp2/GameCore/Definition/MapCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2201f10
GameCore::Definition::Map * MapCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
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
    xp2::unimplemented(0x2201f10);
}

// XP2 pending 0x22021c0
const char * MapCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x22021c0: lea    rax,[rip+0xc3bada]        # 2e3dca1 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x8081>
    0x22021c7: ret
    */
    xp2::unimplemented(0x22021c0);
}

// XP2 pending 0x22021d0
const char * MapCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x22021d0: lea    rax,[rip+0xc3bae4]        # 2e3dcbb <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x809b>
    0x22021d7: ret
    */
    xp2::unimplemented(0x22021d0);
}

} // namespace xp2::GameCore::Definition
