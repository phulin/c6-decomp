
#if 0 // XP2 scaffold
// GameCore::Lua::IMapTerrainBuilder
// XP2 pending 0x2ce92e0
const char * GameCore::Lua::IMapTerrainBuilder::GetInstanceName() {
    /* XP2 assembly
    0x2ce92e0: lea    rax,[rip+0x299c9f]        # 2f82f86 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade>+0x686>
    0x2ce92e7: ret
    */
    throw "TODO: reconstruct 0x2ce92e0";
}
// XP2 pending 0x2ccd720
GameCore::Map::Terrain::Builder * GameCore::Lua::IMapTerrainBuilder::GetInstance(lua_State *, int) {
    /* XP2 assembly
    0x2ccd720: push   rax
    0x2ccd721: call   1ec1860 <GameCore::Context::Globals::EditMap()@plt>
    0x2ccd726: mov    rdi,rax
    0x2ccd729: call   1f235f0 <GameCore::Map::Instance::GetTerrainBuilder()@plt>
    0x2ccd72e: pop    rcx
    0x2ccd72f: ret
    */
    throw "TODO: reconstruct 0x2ccd720";
}
// XP2 pending 0x2ccd730
void GameCore::Lua::IMapTerrainBuilder::RegisterMembers(lua_State * L) {
    /* XP2 assembly
    0x2ccd730: push   rbx
    0x2ccd731: mov    rbx,rdi
    0x2ccd734: mov    rsi,QWORD PTR [rip+0xe44c95]        # 3b123d0 <GameCore::Lua::IMapTerrainBuilder::lSetTerrainType(lua_State*)+0xe44ad0>
    0x2ccd73b: lea    rdx,[rip+0x2ba543]        # 2f87c85 <GameSummaryRepository_CurrentVersion+0x615>
    0x2ccd742: call   1e239a0 <GameCore::Lua::StaticInstance<GameCore::Lua::IMapTerrainBuilder, GameCore::Map::Terrain::Builder>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2ccd747: mov    rsi,QWORD PTR [rip+0xe473aa]        # 3b14af8 <GameCore::Lua::IMapTerrainBuilder::lSetFeatureType(lua_State*)+0xe47198>
    0x2ccd74e: lea    rdx,[rip+0x2ba552]        # 2f87ca7 <GameSummaryRepository_CurrentVersion+0x637>
    0x2ccd755: mov    rdi,rbx
    0x2ccd758: call   1e239a0 <GameCore::Lua::StaticInstance<GameCore::Lua::IMapTerrainBuilder, GameCore::Map::Terrain::Builder>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2ccd75d: mov    rsi,QWORD PTR [rip+0xe530dc]        # 3b20840 <GameCore::Lua::IMapTerrainBuilder::lSetMultiPlotFeatureType(lua_State*)+0xe52e80>
    0x2ccd764: lea    rdx,[rip+0x2b3c0a]        # 2f81375 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0xbb5>
    0x2ccd76b: mov    rdi,rbx
    0x2ccd76e: call   1e239a0 <GameCore::Lua::StaticInstance<GameCore::Lua::IMapTerrainBuilder, GameCore::Map::Terrain::Builder>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2ccd773: mov    rsi,QWORD PTR [rip+0xe4b786]        # 3b18f00 <GameCore::Lua::IMapTerrainBuilder::lCanHaveFeature(lua_State*)+0xe4b3c0>
    0x2ccd77a: lea    rdx,[rip+0x2b3c0c]        # 2f8138d <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0xbcd>
    0x2ccd781: mov    rdi,rbx
    0x2ccd784: call   1e239a0 <GameCore::Lua::StaticInstance<GameCore::Lua::IMapTerrainBuilder, GameCore::Map::Terrain::Builder>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2ccd789: mov    rsi,QWORD PTR [rip+0xe54578]        # 3b21d08 <GameCore::Lua::IMapTerrainBuilder::lGetFeaturePlacementPlotList(lua_State*)+0xe540f8>
    0x2ccd790: lea    rdx,[rip+0x2ba5ef]        # 2f87d86 <GameSummaryRepository_CurrentVersion+0x716>
    0x2ccd797: mov    rdi,rbx
    0x2ccd79a: call   1e239a0 <GameCore::Lua::StaticInstance<GameCore::Lua::IMapTerrainBuilder, GameCore::Map::Terrain::Builder>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2ccd79f: mov    rsi,QWORD PTR [rip+0xe44e9a]        # 3b12640 <GameCore::Lua::IMapTerrainBuilder::lGetAdjacentFeatureCount(lua_State*)+0xe44900>
    0x2ccd7a6: lea    rdx,[rip+0x2b3bef]        # 2f8139c <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0xbdc>
    0x2ccd7ad: mov    rdi,rbx
    0x2ccd7b0: call   1e239a0 <GameCore::Lua::StaticInstance<GameCore::Lua::IMapTerrainBuilder, GameCore::Map::Terrain::Builder>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2ccd7b5: mov    rsi,QWORD PTR [rip+0xe49dac]        # 3b17568 <GameCore::Lua::IMapTerrainBuilder::lGetInlandCorner(lua_State*)+0xe49758>
    0x2ccd7bc: lea    rdx,[rip+0x2b3bf1]        # 2f813b4 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0xbf4>
    0x2ccd7c3: mov    rdi,rbx
    0x2ccd7c6: call   1e239a0 <GameCore::Lua::StaticInstance<GameCore::Lua::IMapTerrainBuilder, GameCore::Map::Terrain::Builder>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2ccd7cb: mov    rsi,QWORD PTR [rip+0xe520fe]        # 3b1f8d0 <GameCore::Lua::IMapTerrainBuilder::lSetNEOfRiver(lua_State*)+0xe51a70>
    0x2ccd7d2: lea    rdx,[rip+0x2b3beb]        # 2f813c4 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0xc04>
    0x2ccd7d9: mov    rdi,rbx
    0x2ccd7dc: call   1e239a0 <GameCore::Lua::StaticInstance<GameCore::Lua::IMapTerrainBuilder, GameCore::Map::Terrain::Builder>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2ccd7e1: mov    rsi,QWORD PTR [rip+0xe44488]        # 3b11c70 <GameCore::Lua::IMapTerrainBuilder::lSetWOfRiver(lua_State*)+0xe43d00>
    0x2ccd7e8: lea    rdx,[rip+0x2b3be2]        # 2f813d1 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0xc11>
    0x2ccd7ef: mov    rdi,rbx
    0x2ccd7f2: call   1e239a0 <GameCore::Lua::StaticInstance<GameCore::Lua::IMapTerrainBuilder, GameCore::Map::Terrain::Builder>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2ccd7f7: mov    rsi,QWORD PTR [rip+0xe46f3a]        # 3b14738 <GameCore::Lua::IMapTerrainBuilder::lSetNWOfRiver(lua_State*)+0xe466b8>
    0x2ccd7fe: lea    rdx,[rip+0x2b3bd8]        # 2f813dd <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0xc1d>
    0x2ccd805: mov    rdi,rbx
    0x2ccd808: call   1e239a0 <GameCore::Lua::StaticInstance<GameCore::Lua::IMapTerrainBuilder, GameCore::Map::Terrain::Builder>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2ccd80d: mov    rsi,QWORD PTR [rip+0xe4befc]        # 3b19710 <GameCore::Lua::IMapTerrainBuilder::lSetNEOfCliff(lua_State*)+0xe4b580>
    0x2ccd814: lea    rdx,[rip+0x2b3bcf]        # 2f813ea <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0xc2a>
    0x2ccd81b: mov    rdi,rbx
    0x2ccd81e: call   1e239a0 <GameCore::Lua::StaticInstance<GameCore::Lua::IMapTerrainBuilder, GameCore::Map::Terrain::Builder>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2ccd823: mov    rsi,QWORD PTR [rip+0xe3c436]        # 3b09c60 <GameCore::Lua::IMapTerrainBuilder::lSetWOfCliff(lua_State*)+0xe3ba80>
    0x2ccd82a: lea    rdx,[rip+0x2b3bc6]        # 2f813f7 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0xc37>
    0x2ccd831: mov    rdi,rbx
    0x2ccd834: call   1e239a0 <GameCore::Lua::StaticInstance<GameCore::Lua::IMapTerrainBuilder, GameCore::Map::Terrain::Builder>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2ccd839: mov    rsi,QWORD PTR [rip+0xe3c310]        # 3b09b50 <GameCore::Lua::IMapTerrainBuilder::lSetNWOfCliff(lua_State*)+0xe3b920>
    0x2ccd840: lea    rdx,[rip+0x2b3bbc]        # 2f81403 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0xc43>
    0x2ccd847: mov    rdi,rbx
    0x2ccd84a: call   1e239a0 <GameCore::Lua::StaticInstance<GameCore::Lua::IMapTerrainBuilder, GameCore::Map::Terrain::Builder>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2ccd84f: mov    rsi,QWORD PTR [rip+0xe40812]        # 3b0e068 <GameCore::Lua::IMapTerrainBuilder::lSetContinentType(lua_State*)+0xe3fde8>
    0x2ccd856: lea    rdx,[rip+0x2ba438]        # 2f87c95 <GameSummaryRepository_CurrentVersion+0x625>
    0x2ccd85d: mov    rdi,rbx
    0x2ccd860: call   1e239a0 <GameCore::Lua::StaticInstance<GameCore::Lua::IMapTerrainBuilder, GameCore::Map::Terrain::Builder>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2ccd865: mov    rsi,QWORD PTR [rip+0xe395c4]        # 3b06e30 <GameCore::Lua::IMapTerrainBuilder::lGetRandomNumber(lua_State*)+0xe38b60>
    0x2ccd86c: lea    rdx,[rip+0x2b3b9d]        # 2f81410 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0xc50>
    0x2ccd873: mov    rdi,rbx
    0x2ccd876: call   1e239a0 <GameCore::Lua::StaticInstance<GameCore::Lua::IMapTerrainBuilder, GameCore::Map::Terrain::Builder>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2ccd87b: mov    rsi,QWORD PTR [rip+0xe4b426]        # 3b18ca8 <GameCore::Lua::IMapTerrainBuilder::lGetFractalFlags(lua_State*)+0xe4a988>
    0x2ccd882: lea    rdx,[rip+0x2b3b97]        # 2f81420 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0xc60>
    0x2ccd889: mov    rdi,rbx
    0x2ccd88c: call   1e239a0 <GameCore::Lua::StaticInstance<GameCore::Lua::IMapTerrainBuilder, GameCore::Map::Terrain::Builder>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2ccd891: mov    rsi,QWORD PTR [rip+0xe456c8]        # 3b12f60 <GameCore::Lua::IMapTerrainBuilder::lAnalyzeChokepoints(lua_State*)+0xe44bb0>
    0x2ccd898: lea    rdx,[rip+0x2b3b91]        # 2f81430 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0xc70>
    0x2ccd89f: mov    rdi,rbx
    0x2ccd8a2: call   1e239a0 <GameCore::Lua::StaticInstance<GameCore::Lua::IMapTerrainBuilder, GameCore::Map::Terrain::Builder>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2ccd8a7: mov    rsi,QWORD PTR [rip+0xe503ea]        # 3b1dc98 <GameCore::Lua::IMapTerrainBuilder::lStampContinents(lua_State*)+0xe4f8c8>
    0x2ccd8ae: lea    rdx,[rip+0x2b3b8e]        # 2f81443 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0xc83>
    0x2ccd8b5: mov    rdi,rbx
    0x2ccd8b8: call   1e239a0 <GameCore::Lua::StaticInstance<GameCore::Lua::IMapTerrainBuilder, GameCore::Map::Terrain::Builder>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2ccd8bd: mov    rsi,QWORD PTR [rip+0xe41f3c]        # 3b0f800 <GameCore::Lua::IMapTerrainBuilder::lAddCoastalLowland(lua_State*)+0xe41410>
    0x2ccd8c4: lea    rdx,[rip+0x2b3b88]        # 2f81453 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0xc93>
    0x2ccd8cb: mov    rdi,rbx
    0x2ccd8ce: call   1e239a0 <GameCore::Lua::StaticInstance<GameCore::Lua::IMapTerrainBuilder, GameCore::Map::Terrain::Builder>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2ccd8d3: mov    rsi,QWORD PTR [rip+0xe455de]        # 3b12eb8 <GameCore::Lua::IMapTerrainBuilder::lAddIce(lua_State*)+0xe44a78>
    0x2ccd8da: lea    rdx,[rip+0x2b3b84]        # 2f81465 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0xca5>
    0x2ccd8e1: mov    rdi,rbx
    0x2ccd8e4: call   1e239a0 <GameCore::Lua::StaticInstance<GameCore::Lua::IMapTerrainBuilder, GameCore::Map::Terrain::Builder>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2ccd8e9: mov    rsi,QWORD PTR [rip+0xe3a108]        # 3b079f8 <GameCore::Lua::IMapTerrainBuilder::lGenerateFloodplains(lua_State*)+0xe39578>
    0x2ccd8f0: lea    rdx,[rip+0x2b3b75]        # 2f8146c <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0xcac>
    0x2ccd8f7: mov    rdi,rbx
    0x2ccd8fa: pop    rbx
    0x2ccd8fb: jmp    1e239a0 <GameCore::Lua::StaticInstance<GameCore::Lua::IMapTerrainBuilder, GameCore::Map::Terrain::Builder>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    */
    throw "TODO: reconstruct 0x2ccd730";
}
// XP2 pending 0x2ccde10
int32 GameCore::Lua::IMapTerrainBuilder::lGetInlandCorner(lua_State * L) {
    /* XP2 assembly
    0x2ccde10: push   r14
    0x2ccde12: push   rbx
    0x2ccde13: push   rax
    0x2ccde14: mov    rbx,rdi
    0x2ccde17: mov    esi,0x1
    0x2ccde1c: mov    edx,0x1
    0x2ccde21: call   1fb5240 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ccde26: mov    r14,rax
    0x2ccde29: call   1ec1860 <GameCore::Context::Globals::EditMap()@plt>
    0x2ccde2e: mov    rdi,rax
    0x2ccde31: call   1f235f0 <GameCore::Map::Instance::GetTerrainBuilder()@plt>
    0x2ccde36: mov    rdi,rax
    0x2ccde39: mov    rsi,r14
    0x2ccde3c: call   1fb7740 <GameCore::Map::Terrain::Builder::GetInlandCorner(GameCore::Map::Plot::Instance const*)@plt>
    0x2ccde41: mov    rdi,rbx
    0x2ccde44: mov    rsi,rax
    0x2ccde47: call   1f48b30 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::Push(lua_State*, GameCore::Map::Plot::Instance*)@plt>
    0x2ccde4c: mov    eax,0x1
    0x2ccde51: add    rsp,0x8
    0x2ccde55: pop    rbx
    0x2ccde56: pop    r14
    0x2ccde58: ret
    */
    throw "TODO: reconstruct 0x2ccde10";
}
// XP2 pending 0x2cce190
int32 GameCore::Lua::IMapTerrainBuilder::lSetNEOfCliff(lua_State * L) {
    /* XP2 assembly
    0x2cce190: push   r14
    0x2cce192: push   rbx
    0x2cce193: push   rax
    0x2cce194: mov    rbx,rdi
    0x2cce197: mov    esi,0x1
    0x2cce19c: mov    edx,0x1
    0x2cce1a1: call   1fb5240 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cce1a6: mov    r14,rax
    0x2cce1a9: mov    esi,0x2
    0x2cce1ae: mov    rdi,rbx
    0x2cce1b1: call   1e16f30 <lua_toboolean(lua_State*, int)@plt>
    0x2cce1b6: mov    ebx,eax
    0x2cce1b8: call   1ec1860 <GameCore::Context::Globals::EditMap()@plt>
    0x2cce1bd: mov    rdi,rax
    0x2cce1c0: call   1f235f0 <GameCore::Map::Instance::GetTerrainBuilder()@plt>
    0x2cce1c5: movzx  edx,bl
    0x2cce1c8: mov    rdi,rax
    0x2cce1cb: mov    rsi,r14
    0x2cce1ce: call   1e22a30 <GameCore::Map::Terrain::Builder::SetNEOfCliff(GameCore::Map::Plot::Instance*, bool)@plt>
    0x2cce1d3: xor    eax,eax
    0x2cce1d5: add    rsp,0x8
    0x2cce1d9: pop    rbx
    0x2cce1da: pop    r14
    0x2cce1dc: ret
    */
    throw "TODO: reconstruct 0x2cce190";
}
// XP2 pending 0x2cce1e0
int32 GameCore::Lua::IMapTerrainBuilder::lSetWOfCliff(lua_State * L) {
    /* XP2 assembly
    0x2cce1e0: push   r14
    0x2cce1e2: push   rbx
    0x2cce1e3: push   rax
    0x2cce1e4: mov    rbx,rdi
    0x2cce1e7: mov    esi,0x1
    0x2cce1ec: mov    edx,0x1
    0x2cce1f1: call   1fb5240 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cce1f6: mov    r14,rax
    0x2cce1f9: mov    esi,0x2
    0x2cce1fe: mov    rdi,rbx
    0x2cce201: call   1e16f30 <lua_toboolean(lua_State*, int)@plt>
    0x2cce206: mov    ebx,eax
    0x2cce208: call   1ec1860 <GameCore::Context::Globals::EditMap()@plt>
    0x2cce20d: mov    rdi,rax
    0x2cce210: call   1f235f0 <GameCore::Map::Instance::GetTerrainBuilder()@plt>
    0x2cce215: movzx  edx,bl
    0x2cce218: mov    rdi,rax
    0x2cce21b: mov    rsi,r14
    0x2cce21e: call   1ec8a00 <GameCore::Map::Terrain::Builder::SetWOfCliff(GameCore::Map::Plot::Instance*, bool)@plt>
    0x2cce223: xor    eax,eax
    0x2cce225: add    rsp,0x8
    0x2cce229: pop    rbx
    0x2cce22a: pop    r14
    0x2cce22c: ret
    */
    throw "TODO: reconstruct 0x2cce1e0";
}
// XP2 pending 0x2cce230
int32 GameCore::Lua::IMapTerrainBuilder::lSetNWOfCliff(lua_State * L) {
    /* XP2 assembly
    0x2cce230: push   r14
    0x2cce232: push   rbx
    0x2cce233: push   rax
    0x2cce234: mov    rbx,rdi
    0x2cce237: mov    esi,0x1
    0x2cce23c: mov    edx,0x1
    0x2cce241: call   1fb5240 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cce246: mov    r14,rax
    0x2cce249: mov    esi,0x2
    0x2cce24e: mov    rdi,rbx
    0x2cce251: call   1e16f30 <lua_toboolean(lua_State*, int)@plt>
    0x2cce256: mov    ebx,eax
    0x2cce258: call   1ec1860 <GameCore::Context::Globals::EditMap()@plt>
    0x2cce25d: mov    rdi,rax
    0x2cce260: call   1f235f0 <GameCore::Map::Instance::GetTerrainBuilder()@plt>
    0x2cce265: movzx  edx,bl
    0x2cce268: mov    rdi,rax
    0x2cce26b: mov    rsi,r14
    0x2cce26e: call   1e29830 <GameCore::Map::Terrain::Builder::SetNWOfCliff(GameCore::Map::Plot::Instance*, bool)@plt>
    0x2cce273: xor    eax,eax
    0x2cce275: add    rsp,0x8
    0x2cce279: pop    rbx
    0x2cce27a: pop    r14
    0x2cce27c: ret
    */
    throw "TODO: reconstruct 0x2cce230";
}
// XP2 pending 0x2cce280
int32 GameCore::Lua::IMapTerrainBuilder::lSetContinentType(lua_State * L) {
    /* XP2 assembly
    0x2cce280: push   r14
    0x2cce282: push   rbx
    0x2cce283: push   rax
    0x2cce284: mov    rbx,rdi
    0x2cce287: mov    esi,0x1
    0x2cce28c: mov    edx,0x1
    0x2cce291: call   1fb5240 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cce296: mov    r14,rax
    0x2cce299: mov    esi,0x2
    0x2cce29e: mov    rdi,rbx
    0x2cce2a1: call   1ef7830 <luaL_checkinteger(lua_State*, int)@plt>
    0x2cce2a6: mov    ebx,eax
    0x2cce2a8: call   1ec1860 <GameCore::Context::Globals::EditMap()@plt>
    0x2cce2ad: mov    rdi,rax
    0x2cce2b0: call   1f235f0 <GameCore::Map::Instance::GetTerrainBuilder()@plt>
    0x2cce2b5: mov    rdi,rax
    0x2cce2b8: mov    rsi,r14
    0x2cce2bb: mov    edx,ebx
    0x2cce2bd: call   1edfbe0 <GameCore::Map::Terrain::Builder::SetContinentType(GameCore::Map::Plot::Instance*, GameCore::ContinentTypes)@plt>
    0x2cce2c2: xor    eax,eax
    0x2cce2c4: add    rsp,0x8
    0x2cce2c8: pop    rbx
    0x2cce2c9: pop    r14
    0x2cce2cb: ret
    */
    throw "TODO: reconstruct 0x2cce280";
}
// XP2 pending 0x2cce320
int32 GameCore::Lua::IMapTerrainBuilder::lGetFractalFlags(lua_State * L) {
    /* XP2 assembly
    0x2cce320: push   rbp
    0x2cce321: push   rbx
    0x2cce322: push   rax
    0x2cce323: mov    rbx,rdi
    0x2cce326: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2cce32b: mov    rdi,rax
    0x2cce32e: call   1e716b0 <GameCore::Map::Instance::GetTerrainBuilder() const@plt>
    0x2cce333: mov    rdi,rax
    0x2cce336: call   1f66290 <GameCore::Map::Terrain::Builder::GetFractalFlags() const@plt>
    0x2cce33b: mov    ebp,eax
    0x2cce33d: xor    esi,esi
    0x2cce33f: mov    edx,0x2
    0x2cce344: mov    rdi,rbx
    0x2cce347: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cce34c: test   bpl,0x1
    0x2cce350: je     2cce373
    0x2cce352: mov    esi,0x1
    0x2cce357: mov    rdi,rbx
    0x2cce35a: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2cce35f: lea    rdx,[rip+0x2b0a6e]        # 2f7edd4 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameFalloutManager, GameCore::Game::Fallout::Manager>+0xb4>
    0x2cce366: mov    esi,0xfffffffe
    0x2cce36b: mov    rdi,rbx
    0x2cce36e: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cce373: test   bpl,0x2
    0x2cce377: je     2cce39a
    0x2cce379: mov    esi,0x1
    0x2cce37e: mov    rdi,rbx
    0x2cce381: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2cce386: lea    rdx,[rip+0x2b0a53]        # 2f7ede0 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameFalloutManager, GameCore::Game::Fallout::Manager>+0xc0>
    0x2cce38d: mov    esi,0xfffffffe
    0x2cce392: mov    rdi,rbx
    0x2cce395: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cce39a: mov    eax,0x1
    0x2cce39f: add    rsp,0x8
    0x2cce3a3: pop    rbx
    0x2cce3a4: pop    rbp
    0x2cce3a5: ret
    */
    throw "TODO: reconstruct 0x2cce320";
}
// XP2 pending 0x2cce3b0
int32 GameCore::Lua::IMapTerrainBuilder::lAnalyzeChokepoints(lua_State * L) {
    /* XP2 assembly
    0x2cce3b0: push   rax
    0x2cce3b1: call   1ec1860 <GameCore::Context::Globals::EditMap()@plt>
    0x2cce3b6: mov    rdi,rax
    0x2cce3b9: call   1f235f0 <GameCore::Map::Instance::GetTerrainBuilder()@plt>
    0x2cce3be: mov    rdi,rax
    0x2cce3c1: call   1f984c0 <GameCore::Map::Terrain::Builder::AnalyzeChokepoints()@plt>
    0x2cce3c6: xor    eax,eax
    0x2cce3c8: pop    rcx
    0x2cce3c9: ret
    */
    throw "TODO: reconstruct 0x2cce3b0";
}
// XP2 pending 0x2cce3d0
int32 GameCore::Lua::IMapTerrainBuilder::lStampContinents(lua_State * L) {
    /* XP2 assembly
    0x2cce3d0: push   rax
    0x2cce3d1: call   1ec1860 <GameCore::Context::Globals::EditMap()@plt>
    0x2cce3d6: mov    rdi,rax
    0x2cce3d9: call   1f235f0 <GameCore::Map::Instance::GetTerrainBuilder()@plt>
    0x2cce3de: mov    rdi,rax
    0x2cce3e1: call   1e5ec80 <GameCore::Map::Terrain::Builder::StampContinents()@plt>
    0x2cce3e6: xor    eax,eax
    0x2cce3e8: pop    rcx
    0x2cce3e9: ret
    */
    throw "TODO: reconstruct 0x2cce3d0";
}
// XP2 pending 0x2cce3f0
int32 GameCore::Lua::IMapTerrainBuilder::lAddCoastalLowland(lua_State * L) {
    /* XP2 assembly
    0x2cce3f0: push   rbp
    0x2cce3f1: push   rbx
    0x2cce3f2: push   rax
    0x2cce3f3: mov    rbx,rdi
    0x2cce3f6: mov    esi,0x1
    0x2cce3fb: call   1ef7830 <luaL_checkinteger(lua_State*, int)@plt>
    0x2cce400: mov    ebp,eax
    0x2cce402: mov    esi,0x2
    0x2cce407: mov    rdi,rbx
    0x2cce40a: call   1ef7830 <luaL_checkinteger(lua_State*, int)@plt>
    0x2cce40f: mov    ebx,eax
    0x2cce411: call   1e9df10 <GameCore::Map::Terrain::Manager::Edit()@plt>
    0x2cce416: mov    rdi,rax
    0x2cce419: call   1e50610 <GameCore::Map::Terrain::Manager::EditCoastalLowlands()@plt>
    0x2cce41e: mov    rdi,rax
    0x2cce421: mov    esi,ebp
    0x2cce423: mov    edx,ebx
    0x2cce425: call   1e14180 <GameCore::Map::Terrain::CoastalLowlandDataHandler::AddCoastalLowland(int, GameCore::CoastalLowlandTypes)@plt>
    0x2cce42a: xor    eax,eax
    0x2cce42c: add    rsp,0x8
    0x2cce430: pop    rbx
    0x2cce431: pop    rbp
    0x2cce432: ret
    */
    throw "TODO: reconstruct 0x2cce3f0";
}
// XP2 pending 0x2cce440
int32 GameCore::Lua::IMapTerrainBuilder::lAddIce(lua_State * L) {
    /* XP2 assembly
    0x2cce440: push   rbp
    0x2cce441: push   rbx
    0x2cce442: push   rax
    0x2cce443: mov    rbx,rdi
    0x2cce446: mov    esi,0x1
    0x2cce44b: call   1ef7830 <luaL_checkinteger(lua_State*, int)@plt>
    0x2cce450: mov    ebp,eax
    0x2cce452: mov    esi,0x2
    0x2cce457: mov    rdi,rbx
    0x2cce45a: call   1ef7830 <luaL_checkinteger(lua_State*, int)@plt>
    0x2cce45f: mov    ebx,eax
    0x2cce461: call   1e983b0 <GameCore::Map::Feature::Manager::Edit()@plt>
    0x2cce466: mov    rdi,rax
    0x2cce469: mov    esi,ebp
    0x2cce46b: mov    edx,ebx
    0x2cce46d: call   1e23cd0 <GameCore::Map::Feature::Manager::AddIce(int, GameCore::RandomEventTypes)@plt>
    0x2cce472: xor    eax,eax
    0x2cce474: add    rsp,0x8
    0x2cce478: pop    rbx
    0x2cce479: pop    rbp
    0x2cce47a: ret
    */
    throw "TODO: reconstruct 0x2cce440";
}
// XP2 pending 0x2cce480
int32 GameCore::Lua::IMapTerrainBuilder::lGenerateFloodplains(lua_State * L) {
    /* XP2 assembly
    0x2cce480: push   rbp
    0x2cce481: push   r14
    0x2cce483: push   rbx
    0x2cce484: mov    rbx,rdi
    0x2cce487: mov    esi,0x1
    0x2cce48c: call   1e16f30 <lua_toboolean(lua_State*, int)@plt>
    0x2cce491: mov    ebp,eax
    0x2cce493: mov    esi,0x2
    0x2cce498: mov    rdi,rbx
    0x2cce49b: call   1ef7830 <luaL_checkinteger(lua_State*, int)@plt>
    0x2cce4a0: mov    r14d,eax
    0x2cce4a3: mov    esi,0x3
    0x2cce4a8: mov    rdi,rbx
    0x2cce4ab: call   1ef7830 <luaL_checkinteger(lua_State*, int)@plt>
    0x2cce4b0: mov    ebx,eax
    0x2cce4b2: call   1faa300 <GameCore::Map::River::Manager::Edit()@plt>
    0x2cce4b7: movzx  esi,bpl
    0x2cce4bb: xor    r8d,r8d
    0x2cce4be: mov    rdi,rax
    0x2cce4c1: mov    edx,r14d
    0x2cce4c4: mov    ecx,ebx
    0x2cce4c6: call   1e60b30 <GameCore::Map::River::Manager::GenerateFloodplains(bool, int, int, eastl::vector<int, eastl::allocator>*)@plt>
    0x2cce4cb: xor    eax,eax
    0x2cce4cd: pop    rbx
    0x2cce4ce: pop    r14
    0x2cce4d0: pop    rbp
    0x2cce4d1: ret
    */
    throw "TODO: reconstruct 0x2cce480";
}
#endif // XP2 scaffold
