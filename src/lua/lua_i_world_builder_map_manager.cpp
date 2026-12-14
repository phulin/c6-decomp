
#if 0 // XP2 scaffold
// GameCore::Lua::IWorldBuilderMapManager
// XP2 pending 0x2d42240
void GameCore::Lua::IWorldBuilderMapManager::PushMethods(lua_State * L, int t) {
    /* XP2 assembly
    0x2d42240: push   rbp
    0x2d42241: push   rbx
    0x2d42242: push   rax
    0x2d42243: mov    ebp,esi
    0x2d42245: mov    rbx,rdi
    0x2d42248: mov    rsi,QWORD PTR [rip+0xdcf891]        # 3b11ae0 <GameCore::Lua::IWorldBuilderMapManager::lSetTerrainType(lua_State*)+0xdcf470>
    0x2d4224f: lea    rcx,[rip+0x245a2e]        # 2f87c84 <GameSummaryRepository_CurrentVersion+0x614>
    0x2d42256: xor    edx,edx
    0x2d42258: xor    r8d,r8d
    0x2d4225b: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2d42260: lea    rdx,[rip+0x245a1e]        # 2f87c85 <GameSummaryRepository_CurrentVersion+0x615>
    0x2d42267: mov    rdi,rbx
    0x2d4226a: mov    esi,ebp
    0x2d4226c: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2d42271: mov    rsi,QWORD PTR [rip+0xdc4050]        # 3b062c8 <GameCore::Lua::IWorldBuilderMapManager::lSetContinentType(lua_State*)+0xdc3b38>
    0x2d42278: lea    rcx,[rip+0x245a15]        # 2f87c94 <GameSummaryRepository_CurrentVersion+0x624>
    0x2d4227f: xor    edx,edx
    0x2d42281: xor    r8d,r8d
    0x2d42284: mov    rdi,rbx
    0x2d42287: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2d4228c: lea    rdx,[rip+0x245a02]        # 2f87c95 <GameSummaryRepository_CurrentVersion+0x625>
    0x2d42293: mov    rdi,rbx
    0x2d42296: mov    esi,ebp
    0x2d42298: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2d4229d: mov    rsi,QWORD PTR [rip+0xdd7504]        # 3b197a8 <GameCore::Lua::IWorldBuilderMapManager::lSetFeatureType(lua_State*)+0xdd6f78>
    0x2d422a4: lea    rcx,[rip+0x2459fb]        # 2f87ca6 <GameSummaryRepository_CurrentVersion+0x636>
    0x2d422ab: xor    edx,edx
    0x2d422ad: xor    r8d,r8d
    0x2d422b0: mov    rdi,rbx
    0x2d422b3: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2d422b8: lea    rdx,[rip+0x2459e8]        # 2f87ca7 <GameSummaryRepository_CurrentVersion+0x637>
    0x2d422bf: mov    rdi,rbx
    0x2d422c2: mov    esi,ebp
    0x2d422c4: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2d422c9: mov    rsi,QWORD PTR [rip+0xdd2448]        # 3b14718 <GameCore::Lua::IWorldBuilderMapManager::lSetResourceType(lua_State*)+0xdd1db8>
    0x2d422d0: lea    rcx,[rip+0x2459df]        # 2f87cb6 <GameSummaryRepository_CurrentVersion+0x646>
    0x2d422d7: xor    edx,edx
    0x2d422d9: xor    r8d,r8d
    0x2d422dc: mov    rdi,rbx
    0x2d422df: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2d422e4: lea    rdx,[rip+0x2459cc]        # 2f87cb7 <GameSummaryRepository_CurrentVersion+0x647>
    0x2d422eb: mov    rdi,rbx
    0x2d422ee: mov    esi,ebp
    0x2d422f0: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2d422f5: mov    rsi,QWORD PTR [rip+0xdd9df4]        # 3b1c0f0 <GameCore::Lua::IWorldBuilderMapManager::lSetImprovementType(lua_State*)+0xdd96c0>
    0x2d422fc: lea    rcx,[rip+0x2459c4]        # 2f87cc7 <GameSummaryRepository_CurrentVersion+0x657>
    0x2d42303: xor    edx,edx
    0x2d42305: xor    r8d,r8d
    0x2d42308: mov    rdi,rbx
    0x2d4230b: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2d42310: lea    rdx,[rip+0x2459b1]        # 2f87cc8 <GameSummaryRepository_CurrentVersion+0x658>
    0x2d42317: mov    rdi,rbx
    0x2d4231a: mov    esi,ebp
    0x2d4231c: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2d42321: mov    rsi,QWORD PTR [rip+0xdca188]        # 3b0c4b0 <GameCore::Lua::IWorldBuilderMapManager::lSetRouteType(lua_State*)+0xdc99a0>
    0x2d42328: lea    rcx,[rip+0x2459ac]        # 2f87cdb <GameSummaryRepository_CurrentVersion+0x66b>
    0x2d4232f: xor    edx,edx
    0x2d42331: xor    r8d,r8d
    0x2d42334: mov    rdi,rbx
    0x2d42337: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2d4233c: lea    rdx,[rip+0x245999]        # 2f87cdc <GameSummaryRepository_CurrentVersion+0x66c>
    0x2d42343: mov    rdi,rbx
    0x2d42346: mov    esi,ebp
    0x2d42348: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2d4234d: mov    rsi,QWORD PTR [rip+0xdc3dfc]        # 3b06150 <GameCore::Lua::IWorldBuilderMapManager::lEditRiver(lua_State*)+0xdc3560>
    0x2d42354: lea    rcx,[rip+0x24598e]        # 2f87ce9 <GameSummaryRepository_CurrentVersion+0x679>
    0x2d4235b: xor    edx,edx
    0x2d4235d: xor    r8d,r8d
    0x2d42360: mov    rdi,rbx
    0x2d42363: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2d42368: lea    rdx,[rip+0x24597b]        # 2f87cea <GameSummaryRepository_CurrentVersion+0x67a>
    0x2d4236f: mov    rdi,rbx
    0x2d42372: mov    esi,ebp
    0x2d42374: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2d42379: mov    rsi,QWORD PTR [rip+0xddde60]        # 3b201e0 <GameCore::Lua::IWorldBuilderMapManager::lDoesPlotBorderRiver(lua_State*)+0xddd4e0>
    0x2d42380: lea    rcx,[rip+0x24596d]        # 2f87cf4 <GameSummaryRepository_CurrentVersion+0x684>
    0x2d42387: xor    edx,edx
    0x2d42389: xor    r8d,r8d
    0x2d4238c: mov    rdi,rbx
    0x2d4238f: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2d42394: lea    rdx,[rip+0x24595a]        # 2f87cf5 <GameSummaryRepository_CurrentVersion+0x685>
    0x2d4239b: mov    rdi,rbx
    0x2d4239e: mov    esi,ebp
    0x2d423a0: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2d423a5: mov    rsi,QWORD PTR [rip+0xddabc4]        # 3b1cf70 <GameCore::Lua::IWorldBuilderMapManager::lEditCliff(lua_State*)+0xdda1f0>
    0x2d423ac: lea    rcx,[rip+0x245956]        # 2f87d09 <GameSummaryRepository_CurrentVersion+0x699>
    0x2d423b3: xor    edx,edx
    0x2d423b5: xor    r8d,r8d
    0x2d423b8: mov    rdi,rbx
    0x2d423bb: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2d423c0: lea    rdx,[rip+0x245943]        # 2f87d0a <GameSummaryRepository_CurrentVersion+0x69a>
    0x2d423c7: mov    rdi,rbx
    0x2d423ca: mov    esi,ebp
    0x2d423cc: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2d423d1: mov    rsi,QWORD PTR [rip+0xdcf528]        # 3b11900 <GameCore::Lua::IWorldBuilderMapManager::lSetRevealed(lua_State*)+0xdcea90>
    0x2d423d8: lea    rcx,[rip+0x245935]        # 2f87d14 <GameSummaryRepository_CurrentVersion+0x6a4>
    0x2d423df: xor    edx,edx
    0x2d423e1: xor    r8d,r8d
    0x2d423e4: mov    rdi,rbx
    0x2d423e7: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2d423ec: lea    rdx,[rip+0x245922]        # 2f87d15 <GameSummaryRepository_CurrentVersion+0x6a5>
    0x2d423f3: mov    rdi,rbx
    0x2d423f6: mov    esi,ebp
    0x2d423f8: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2d423fd: mov    rsi,QWORD PTR [rip+0xddb8fc]        # 3b1dd00 <GameCore::Lua::IWorldBuilderMapManager::lSetAllRevealed(lua_State*)+0xddadd0>
    0x2d42404: lea    rcx,[rip+0x245916]        # 2f87d21 <GameSummaryRepository_CurrentVersion+0x6b1>
    0x2d4240b: xor    edx,edx
    0x2d4240d: xor    r8d,r8d
    0x2d42410: mov    rdi,rbx
    0x2d42413: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2d42418: lea    rdx,[rip+0x245903]        # 2f87d22 <GameSummaryRepository_CurrentVersion+0x6b2>
    0x2d4241f: mov    rdi,rbx
    0x2d42422: mov    esi,ebp
    0x2d42424: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2d42429: mov    rsi,QWORD PTR [rip+0xdddb38]        # 3b1ff68 <GameCore::Lua::IWorldBuilderMapManager::lGetPlotValue(lua_State*)+0xddcfc8>
    0x2d42430: lea    rcx,[rip+0x2458fa]        # 2f87d31 <GameSummaryRepository_CurrentVersion+0x6c1>
    0x2d42437: xor    edx,edx
    0x2d42439: xor    r8d,r8d
    0x2d4243c: mov    rdi,rbx
    0x2d4243f: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2d42444: lea    rdx,[rip+0x2458e7]        # 2f87d32 <GameSummaryRepository_CurrentVersion+0x6c2>
    0x2d4244b: mov    rdi,rbx
    0x2d4244e: mov    esi,ebp
    0x2d42450: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2d42455: mov    rsi,QWORD PTR [rip+0xdd97b4]        # 3b1bc10 <GameCore::Lua::IWorldBuilderMapManager::lSetPlotValue(lua_State*)+0xdd8b50>
    0x2d4245c: lea    rcx,[rip+0x2458dc]        # 2f87d3f <GameSummaryRepository_CurrentVersion+0x6cf>
    0x2d42463: xor    edx,edx
    0x2d42465: xor    r8d,r8d
    0x2d42468: mov    rdi,rbx
    0x2d4246b: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2d42470: lea    rdx,[rip+0x2458c9]        # 2f87d40 <GameSummaryRepository_CurrentVersion+0x6d0>
    0x2d42477: mov    rdi,rbx
    0x2d4247a: mov    esi,ebp
    0x2d4247c: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2d42481: mov    rsi,QWORD PTR [rip+0xdcc078]        # 3b0e500 <GameCore::Lua::IWorldBuilderMapManager::lCanPlaceFeature(lua_State*)+0xdcb300>
    0x2d42488: lea    rcx,[rip+0x2458be]        # 2f87d4d <GameSummaryRepository_CurrentVersion+0x6dd>
    0x2d4248f: xor    edx,edx
    0x2d42491: xor    r8d,r8d
    0x2d42494: mov    rdi,rbx
    0x2d42497: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2d4249c: lea    rdx,[rip+0x2458ab]        # 2f87d4e <GameSummaryRepository_CurrentVersion+0x6de>
    0x2d424a3: mov    rdi,rbx
    0x2d424a6: mov    esi,ebp
    0x2d424a8: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2d424ad: mov    rsi,QWORD PTR [rip+0xdcfd14]        # 3b121c8 <GameCore::Lua::IWorldBuilderMapManager::lCanPlaceResource(lua_State*)+0xdcee48>
    0x2d424b4: lea    rcx,[rip+0x2458a3]        # 2f87d5e <GameSummaryRepository_CurrentVersion+0x6ee>
    0x2d424bb: xor    edx,edx
    0x2d424bd: xor    r8d,r8d
    0x2d424c0: mov    rdi,rbx
    0x2d424c3: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2d424c8: lea    rdx,[rip+0x245890]        # 2f87d5f <GameSummaryRepository_CurrentVersion+0x6ef>
    0x2d424cf: mov    rdi,rbx
    0x2d424d2: mov    esi,ebp
    0x2d424d4: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2d424d9: mov    rsi,QWORD PTR [rip+0xdd91f8]        # 3b1b6d8 <GameCore::Lua::IWorldBuilderMapManager::lCanPlaceImprovement(lua_State*)+0xdd8268>
    0x2d424e0: lea    rcx,[rip+0x245889]        # 2f87d70 <GameSummaryRepository_CurrentVersion+0x700>
    0x2d424e7: xor    edx,edx
    0x2d424e9: xor    r8d,r8d
    0x2d424ec: mov    rdi,rbx
    0x2d424ef: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2d424f4: lea    rdx,[rip+0x245876]        # 2f87d71 <GameSummaryRepository_CurrentVersion+0x701>
    0x2d424fb: mov    rdi,rbx
    0x2d424fe: mov    esi,ebp
    0x2d42500: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2d42505: mov    rsi,QWORD PTR [rip+0xdd48dc]        # 3b16de8 <GameCore::Lua::IWorldBuilderMapManager::lGetFeaturePlacementPlotList(lua_State*)+0xdd3868>
    0x2d4250c: lea    rcx,[rip+0x245872]        # 2f87d85 <GameSummaryRepository_CurrentVersion+0x715>
    0x2d42513: xor    edx,edx
    0x2d42515: xor    r8d,r8d
    0x2d42518: mov    rdi,rbx
    0x2d4251b: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2d42520: lea    rdx,[rip+0x24585f]        # 2f87d86 <GameSummaryRepository_CurrentVersion+0x716>
    0x2d42527: mov    rdi,rbx
    0x2d4252a: mov    esi,ebp
    0x2d4252c: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2d42531: mov    rsi,QWORD PTR [rip+0xdd1690]        # 3b13bc8 <GameCore::Lua::IWorldBuilderMapManager::lIsImprovementPlaceable(lua_State*)+0xdd04a8>
    0x2d42538: lea    rcx,[rip+0x245863]        # 2f87da2 <GameSummaryRepository_CurrentVersion+0x732>
    0x2d4253f: xor    edx,edx
    0x2d42541: xor    r8d,r8d
    0x2d42544: mov    rdi,rbx
    0x2d42547: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2d4254c: lea    rdx,[rip+0x245850]        # 2f87da3 <GameSummaryRepository_CurrentVersion+0x733>
    0x2d42553: mov    rdi,rbx
    0x2d42556: mov    esi,ebp
    0x2d42558: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2d4255d: mov    rsi,QWORD PTR [rip+0xdcbf14]        # 3b0e478 <GameCore::Lua::IWorldBuilderMapManager::lIsWonderTooClose(lua_State*)+0xdcac78>
    0x2d42564: lea    rcx,[rip+0x24584f]        # 2f87dba <GameSummaryRepository_CurrentVersion+0x74a>
    0x2d4256b: xor    edx,edx
    0x2d4256d: xor    r8d,r8d
    0x2d42570: mov    rdi,rbx
    0x2d42573: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2d42578: lea    rdx,[rip+0x24583c]        # 2f87dbb <GameSummaryRepository_CurrentVersion+0x74b>
    0x2d4257f: mov    rdi,rbx
    0x2d42582: mov    esi,ebp
    0x2d42584: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2d42589: mov    rsi,QWORD PTR [rip+0xddb360]        # 3b1d8f0 <GameCore::Lua::IWorldBuilderMapManager::lGetContinentPlots(lua_State*)+0xdda030>
    0x2d42590: lea    rcx,[rip+0x245835]        # 2f87dcc <GameSummaryRepository_CurrentVersion+0x75c>
    0x2d42597: xor    edx,edx
    0x2d42599: xor    r8d,r8d
    0x2d4259c: mov    rdi,rbx
    0x2d4259f: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2d425a4: lea    rdx,[rip+0x245822]        # 2f87dcd <GameSummaryRepository_CurrentVersion+0x75d>
    0x2d425ab: mov    rdi,rbx
    0x2d425ae: mov    esi,ebp
    0x2d425b0: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2d425b5: mov    rsi,QWORD PTR [rip+0xdc6c24]        # 3b091e0 <GameCore::Lua::IWorldBuilderMapManager::lGetDimensionsFromTiled(lua_State*)+0xdc57f0>
    0x2d425bc: lea    rcx,[rip+0x24581c]        # 2f87ddf <GameSummaryRepository_CurrentVersion+0x76f>
    0x2d425c3: xor    edx,edx
    0x2d425c5: xor    r8d,r8d
    0x2d425c8: mov    rdi,rbx
    0x2d425cb: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2d425d0: lea    rdx,[rip+0x245809]        # 2f87de0 <GameSummaryRepository_CurrentVersion+0x770>
    0x2d425d7: mov    rdi,rbx
    0x2d425da: mov    esi,ebp
    0x2d425dc: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2d425e1: mov    rsi,QWORD PTR [rip+0xdc8920]        # 3b0af08 <GameCore::Lua::IWorldBuilderMapManager::lLoadPlotsFromTiled(lua_State*)+0xdc7348>
    0x2d425e8: lea    rcx,[rip+0x245808]        # 2f87df7 <GameSummaryRepository_CurrentVersion+0x787>
    0x2d425ef: xor    edx,edx
    0x2d425f1: xor    r8d,r8d
    0x2d425f4: mov    rdi,rbx
    0x2d425f7: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2d425fc: lea    rdx,[rip+0x2457f5]        # 2f87df8 <GameSummaryRepository_CurrentVersion+0x788>
    0x2d42603: mov    rdi,rbx
    0x2d42606: mov    esi,ebp
    0x2d42608: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2d4260d: mov    rsi,QWORD PTR [rip+0xddb7c4]        # 3b1ddd8 <GameCore::Lua::IWorldBuilderMapManager::lSetImprovementPillaged(lua_State*)+0xdd8eb8>
    0x2d42614: lea    rcx,[rip+0x2457f0]        # 2f87e0b <GameSummaryRepository_CurrentVersion+0x79b>
    0x2d4261b: xor    edx,edx
    0x2d4261d: xor    r8d,r8d
    0x2d42620: mov    rdi,rbx
    0x2d42623: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2d42628: lea    rdx,[rip+0x2457dd]        # 2f87e0c <GameSummaryRepository_CurrentVersion+0x79c>
    0x2d4262f: mov    rdi,rbx
    0x2d42632: mov    esi,ebp
    0x2d42634: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2d42639: mov    rsi,QWORD PTR [rip+0xdd4fc8]        # 3b17608 <GameCore::Lua::IWorldBuilderMapManager::lSetCoastalLowland(lua_State*)+0xdd2608>
    0x2d42640: lea    rcx,[rip+0x2457dc]        # 2f87e23 <GameSummaryRepository_CurrentVersion+0x7b3>
    0x2d42647: xor    edx,edx
    0x2d42649: xor    r8d,r8d
    0x2d4264c: mov    rdi,rbx
    0x2d4264f: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2d42654: lea    rdx,[rip+0x2457c9]        # 2f87e24 <GameSummaryRepository_CurrentVersion+0x7b4>
    0x2d4265b: mov    rdi,rbx
    0x2d4265e: mov    esi,ebp
    0x2d42660: add    rsp,0x8
    0x2d42664: pop    rbx
    0x2d42665: pop    rbp
    0x2d42666: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    throw "TODO: reconstruct 0x2d42240";
}
// XP2 pending 0x2d450d0
void GameCore::Lua::IWorldBuilderMapManager::HandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x2d450d0: jmp    1f0db70 <GameCore::Lua::ScopedInstance<GameCore::Lua::IWorldBuilderMapManager, GameCore::WorldBuilder::Map::Manager>::DefaultHandleMissingInstance(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x2d450d0";
}
// XP2 pending 0x2d42220
const char * GameCore::Lua::IWorldBuilderMapManager::GetTypeName() {
    /* XP2 assembly
    0x2d42220: lea    rax,[rip+0x2459e5]        # 2f87c0c <GameSummaryRepository_CurrentVersion+0x59c>
    0x2d42227: ret
    */
    throw "TODO: reconstruct 0x2d42220";
}
// XP2 pending 0x2d42670
int32 GameCore::Lua::IWorldBuilderMapManager::lSetTerrainType(lua_State * L) {
    /* XP2 assembly
    0x2d42670: push   rbp
    0x2d42671: push   r15
    0x2d42673: push   r14
    0x2d42675: push   rbx
    0x2d42676: sub    rsp,0x18
    0x2d4267a: mov    rbx,rdi
    0x2d4267d: mov    esi,0x1
    0x2d42682: mov    edx,0x1
    0x2d42687: call   1e9df50 <GameCore::Lua::ScopedInstance<GameCore::Lua::IWorldBuilderMapManager, GameCore::WorldBuilder::Map::Manager>::GetInstance(lua_State*, int, bool)@plt>
    0x2d4268c: mov    rdi,rbx
    0x2d4268f: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2d42694: xor    ebp,ebp
    0x2d42696: cmp    eax,0x2
    0x2d42699: jl     2d42771
    0x2d4269f: lea    rbp,[rsp+0x8]
    0x2d426a4: mov    rdi,rbp
    0x2d426a7: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x2d426ac: lea    r8,[rsp+0x14]
    0x2d426b1: mov    edx,0x2
    0x2d426b6: mov    ecx,0x1
    0x2d426bb: mov    rdi,rbx
    0x2d426be: mov    rsi,rbp
    0x2d426c1: call   1f773c0 <GameCore::Cache::Lua::Utility::GetPlotLocation(lua_State*, GameCore::PlotCoord*, int, int, int*)@plt>
    0x2d426c6: xor    ebp,ebp
    0x2d426c8: test   al,al
    0x2d426ca: je     2d42771
    0x2d426d0: mov    esi,DWORD PTR [rsp+0x14]
    0x2d426d4: mov    rdi,rbx
    0x2d426d7: call   1e8d970 <GameCore::Lua::Utility::GetNumberOrHash(lua_State*, int)@plt>
    0x2d426dc: mov    r14d,eax
    0x2d426df: call   1f03df0 <GameCore::WorldBuilder::Map::Manager::GetInstance()@plt>
    0x2d426e4: lea    rdx,[rsp+0x8]
    0x2d426e9: mov    rdi,rax
    0x2d426ec: mov    esi,r14d
    0x2d426ef: call   1ec3280 <GameCore::WorldBuilder::Map::Manager::SetTerrain(GameCore::TerrainTypes, GameCore::PlotCoord const&)@plt>
    0x2d426f4: test   al,al
    0x2d426f6: je     2d42771
    0x2d426f8: call   1faa8a0 <GameCore::Map::EditInstance()@plt>
    0x2d426fd: mov    rcx,QWORD PTR [rax]
    0x2d42700: lea    rsi,[rsp+0x8]
    0x2d42705: mov    rdi,rax
    0x2d42708: call   QWORD PTR [rcx+0x70]
    0x2d4270b: mov    r14,rax
    0x2d4270e: mov    ebp,0x1
    0x2d42713: test   r14,r14
    0x2d42716: je     2d42771
    0x2d42718: mov    rdi,r14
    0x2d4271b: call   1e21ae0 <GameCore::Map::Plot::Instance::GetResourceType() const@plt>
    0x2d42720: test   eax,eax
    0x2d42722: js     2d42771
    0x2d42724: mov    rdi,r14
    0x2d42727: call   1e21ae0 <GameCore::Map::Plot::Instance::GetResourceType() const@plt>
    0x2d4272c: mov    r15d,eax
    0x2d4272f: call   1eef550 <GameCore::Map::GetInstance()@plt>
    0x2d42734: mov    rdi,rax
    0x2d42737: call   1e60920 <GameCore::Map::Instance::GetResourceBuilder() const@plt>
    0x2d4273c: mov    ebp,0x1
    0x2d42741: mov    ecx,0x1
    0x2d42746: mov    rdi,rax
    0x2d42749: mov    rsi,r14
    0x2d4274c: mov    edx,r15d
    0x2d4274f: call   1f87900 <GameCore::Map::Resource::Builder::CanHaveResource(GameCore::Map::Plot::Instance const*, GameCore::ResourceTypes, bool) const@plt>
    0x2d42754: test   al,al
    0x2d42756: jne    2d42771
    0x2d42758: call   1f03df0 <GameCore::WorldBuilder::Map::Manager::GetInstance()@plt>
    0x2d4275d: lea    rcx,[rsp+0x8]
    0x2d42762: mov    esi,0xffffffff
    0x2d42767: xor    edx,edx
    0x2d42769: mov    rdi,rax
    0x2d4276c: call   1f571a0 <GameCore::WorldBuilder::Map::Manager::SetResource(GameCore::ResourceTypes, int, GameCore::PlotCoord const&)@plt>
    0x2d42771: mov    rdi,rbx
    0x2d42774: mov    esi,ebp
    0x2d42776: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2d4277b: mov    eax,0x1
    0x2d42780: add    rsp,0x18
    0x2d42784: pop    rbx
    0x2d42785: pop    r14
    0x2d42787: pop    r15
    0x2d42789: pop    rbp
    0x2d4278a: ret
    */
    throw "TODO: reconstruct 0x2d42670";
}
// XP2 pending 0x2d42790
int32 GameCore::Lua::IWorldBuilderMapManager::lSetContinentType(lua_State * L) {
    /* XP2 assembly
    0x2d42790: push   rbp
    0x2d42791: push   r14
    0x2d42793: push   rbx
    0x2d42794: sub    rsp,0x10
    0x2d42798: mov    rbx,rdi
    0x2d4279b: mov    esi,0x1
    0x2d427a0: mov    edx,0x1
    0x2d427a5: call   1e9df50 <GameCore::Lua::ScopedInstance<GameCore::Lua::IWorldBuilderMapManager, GameCore::WorldBuilder::Map::Manager>::GetInstance(lua_State*, int, bool)@plt>
    0x2d427aa: mov    rdi,rbx
    0x2d427ad: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2d427b2: cmp    eax,0x2
    0x2d427b5: jl     2d42806
    0x2d427b7: lea    r14,[rsp+0x8]
    0x2d427bc: mov    rdi,r14
    0x2d427bf: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x2d427c4: lea    r8,[rsp+0x4]
    0x2d427c9: mov    edx,0x2
    0x2d427ce: mov    ecx,0x1
    0x2d427d3: mov    rdi,rbx
    0x2d427d6: mov    rsi,r14
    0x2d427d9: call   1f773c0 <GameCore::Cache::Lua::Utility::GetPlotLocation(lua_State*, GameCore::PlotCoord*, int, int, int*)@plt>
    0x2d427de: test   al,al
    0x2d427e0: je     2d42806
    0x2d427e2: mov    esi,DWORD PTR [rsp+0x4]
    0x2d427e6: mov    rdi,rbx
    0x2d427e9: call   1e8d970 <GameCore::Lua::Utility::GetNumberOrHash(lua_State*, int)@plt>
    0x2d427ee: mov    ebp,eax
    0x2d427f0: call   1f03df0 <GameCore::WorldBuilder::Map::Manager::GetInstance()@plt>
    0x2d427f5: lea    rdx,[rsp+0x8]
    0x2d427fa: mov    rdi,rax
    0x2d427fd: mov    esi,ebp
    0x2d427ff: call   1f661c0 <GameCore::WorldBuilder::Map::Manager::SetContinent(GameCore::ContinentTypes, GameCore::PlotCoord const&)@plt>
    0x2d42804: jmp    2d42808
    0x2d42806: xor    eax,eax
    0x2d42808: movzx  esi,al
    0x2d4280b: mov    rdi,rbx
    0x2d4280e: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2d42813: mov    eax,0x1
    0x2d42818: add    rsp,0x10
    0x2d4281c: pop    rbx
    0x2d4281d: pop    r14
    0x2d4281f: pop    rbp
    0x2d42820: ret
    */
    throw "TODO: reconstruct 0x2d42790";
}
// XP2 pending 0x2d42830
int32 GameCore::Lua::IWorldBuilderMapManager::lSetFeatureType(lua_State * L) {
    /* XP2 assembly
    0x2d42830: push   r14
    0x2d42832: push   rbx
    0x2d42833: sub    rsp,0x18
    0x2d42837: mov    rbx,rdi
    0x2d4283a: mov    esi,0x1
    0x2d4283f: mov    edx,0x1
    0x2d42844: call   1e9df50 <GameCore::Lua::ScopedInstance<GameCore::Lua::IWorldBuilderMapManager, GameCore::WorldBuilder::Map::Manager>::GetInstance(lua_State*, int, bool)@plt>
    0x2d42849: mov    rdi,rbx
    0x2d4284c: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2d42851: cmp    eax,0x3
    0x2d42854: jl     2d428cb
    0x2d42856: lea    r14,[rsp+0x10]
    0x2d4285b: mov    rdi,r14
    0x2d4285e: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x2d42863: mov    rdi,rbx
    0x2d42866: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2d4286b: lea    ecx,[rax-0x2]
    0x2d4286e: lea    r8,[rsp+0x4]
    0x2d42873: mov    edx,0x2
    0x2d42878: mov    rdi,rbx
    0x2d4287b: mov    rsi,r14
    0x2d4287e: call   1f773c0 <GameCore::Cache::Lua::Utility::GetPlotLocation(lua_State*, GameCore::PlotCoord*, int, int, int*)@plt>
    0x2d42883: test   al,al
    0x2d42885: je     2d428cb
    0x2d42887: lea    rdi,[rsp+0x8]
    0x2d4288c: call   1eaecf0 <GameCore::Map::Terrain::Builder::FeatureParam::FeatureParam()@plt>
    0x2d42891: mov    rdi,rsp
    0x2d42894: call   1e1fe80 <GameCore::Map::Terrain::Builder::FeatureCheckOptions::FeatureCheckOptions()@plt>
    0x2d42899: mov    rdi,rbx
    0x2d4289c: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2d428a1: mov    esi,DWORD PTR [rsp+0x4]
    0x2d428a5: cmp    eax,esi
    0x2d428a7: jl     2d428cf
    0x2d428a9: mov    rdi,rbx
    0x2d428ac: call   1f84f20 <lua_istable(lua_State*, int)@plt>
    0x2d428b1: test   eax,eax
    0x2d428b3: je     2d428cf
    0x2d428b5: mov    esi,DWORD PTR [rsp+0x4]
    0x2d428b9: lea    rdx,[rsp+0x8]
    0x2d428be: mov    rcx,rsp
    0x2d428c1: mov    rdi,rbx
    0x2d428c4: call   1e7b940 <GameCore::Lua::IMapTerrainBuilder::GetFeatureParameters(lua_State*, int, GameCore::Map::Terrain::Builder::FeatureParam&, GameCore::Map::Terrain::Builder::FeatureCheckOptions&)@plt>
    0x2d428c9: jmp    2d42921
    0x2d428cb: xor    eax,eax
    0x2d428cd: jmp    2d42947
    0x2d428cf: mov    esi,DWORD PTR [rsp+0x4]
    0x2d428d3: mov    rdi,rbx
    0x2d428d6: call   1e8d970 <GameCore::Lua::Utility::GetNumberOrHash(lua_State*, int)@plt>
    0x2d428db: mov    DWORD PTR [rsp+0x8],eax
    0x2d428df: add    DWORD PTR [rsp+0x4],0x1
    0x2d428e4: mov    rdi,rbx
    0x2d428e7: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2d428ec: mov    esi,DWORD PTR [rsp+0x4]
    0x2d428f0: cmp    eax,esi
    0x2d428f2: jl     2d42921
    0x2d428f4: lea    rdx,[rsp+0x8]
    0x2d428f9: mov    rcx,rsp
    0x2d428fc: mov    rdi,rbx
    0x2d428ff: call   1e7b940 <GameCore::Lua::IMapTerrainBuilder::GetFeatureParameters(lua_State*, int, GameCore::Map::Terrain::Builder::FeatureParam&, GameCore::Map::Terrain::Builder::FeatureCheckOptions&)@plt>
    0x2d42904: test   al,al
    0x2d42906: jne    2d42921
    0x2d42908: mov    esi,DWORD PTR [rsp+0x4]
    0x2d4290c: mov    rdi,rbx
    0x2d4290f: call   1e16f30 <lua_toboolean(lua_State*, int)@plt>
    0x2d42914: lea    rdi,[rsp+0x1]
    0x2d42919: movzx  esi,al
    0x2d4291c: call   1e29fa0 <GameCore::Map::Terrain::Builder::FeatureCheckOptions::IgnoreExistingFeature::operator=(bool)@plt>
    0x2d42921: mov    esi,DWORD PTR [rsp+0x4]
    0x2d42925: mov    rdi,rbx
    0x2d42928: call   1e8d970 <GameCore::Lua::Utility::GetNumberOrHash(lua_State*, int)@plt>
    0x2d4292d: call   1f03df0 <GameCore::WorldBuilder::Map::Manager::GetInstance()@plt>
    0x2d42932: mov    esi,DWORD PTR [rsp+0x8]
    0x2d42936: mov    edx,DWORD PTR [rsp+0xc]
    0x2d4293a: lea    rcx,[rsp+0x10]
    0x2d4293f: mov    rdi,rax
    0x2d42942: call   1e7fde0 <GameCore::WorldBuilder::Map::Manager::SetFeature(GameCore::FeatureTypes, GameCore::DirectionTypes, GameCore::PlotCoord const&)@plt>
    0x2d42947: movzx  esi,al
    0x2d4294a: mov    rdi,rbx
    0x2d4294d: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2d42952: mov    eax,0x1
    0x2d42957: add    rsp,0x18
    0x2d4295b: pop    rbx
    0x2d4295c: pop    r14
    0x2d4295e: ret
    */
    throw "TODO: reconstruct 0x2d42830";
}
// XP2 pending 0x2d42960
int32 GameCore::Lua::IWorldBuilderMapManager::lSetResourceType(lua_State * L) {
    /* XP2 assembly
    0x2d42960: push   rbp
    0x2d42961: push   r14
    0x2d42963: push   rbx
    0x2d42964: sub    rsp,0x10
    0x2d42968: mov    rbx,rdi
    0x2d4296b: mov    esi,0x1
    0x2d42970: mov    edx,0x1
    0x2d42975: call   1e9df50 <GameCore::Lua::ScopedInstance<GameCore::Lua::IWorldBuilderMapManager, GameCore::WorldBuilder::Map::Manager>::GetInstance(lua_State*, int, bool)@plt>
    0x2d4297a: mov    rdi,rbx
    0x2d4297d: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2d42982: cmp    eax,0x3
    0x2d42985: jl     2d42a12
    0x2d4298b: lea    rbp,[rsp+0x8]
    0x2d42990: mov    rdi,rbp
    0x2d42993: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x2d42998: mov    rdi,rbx
    0x2d4299b: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2d429a0: xor    edx,edx
    0x2d429a2: cmp    eax,0x3
    0x2d429a5: sete   dl
    0x2d429a8: mov    ecx,0x2
    0x2d429ad: sub    ecx,edx
    0x2d429af: lea    r8,[rsp+0x4]
    0x2d429b4: mov    edx,0x2
    0x2d429b9: mov    rdi,rbx
    0x2d429bc: mov    rsi,rbp
    0x2d429bf: call   1f773c0 <GameCore::Cache::Lua::Utility::GetPlotLocation(lua_State*, GameCore::PlotCoord*, int, int, int*)@plt>
    0x2d429c4: test   al,al
    0x2d429c6: je     2d42a12
    0x2d429c8: mov    esi,DWORD PTR [rsp+0x4]
    0x2d429cc: mov    rdi,rbx
    0x2d429cf: call   1e8d970 <GameCore::Lua::Utility::GetNumberOrHash(lua_State*, int)@plt>
    0x2d429d4: mov    r14d,eax
    0x2d429d7: mov    rdi,rbx
    0x2d429da: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2d429df: mov    esi,DWORD PTR [rsp+0x4]
    0x2d429e3: mov    ebp,0xffffffff
    0x2d429e8: cmp    eax,esi
    0x2d429ea: jle    2d429f9
    0x2d429ec: add    esi,0x1
    0x2d429ef: mov    rdi,rbx
    0x2d429f2: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2d429f7: mov    ebp,eax
    0x2d429f9: call   1f03df0 <GameCore::WorldBuilder::Map::Manager::GetInstance()@plt>
    0x2d429fe: lea    rcx,[rsp+0x8]
    0x2d42a03: mov    rdi,rax
    0x2d42a06: mov    esi,r14d
    0x2d42a09: mov    edx,ebp
    0x2d42a0b: call   1f571a0 <GameCore::WorldBuilder::Map::Manager::SetResource(GameCore::ResourceTypes, int, GameCore::PlotCoord const&)@plt>
    0x2d42a10: jmp    2d42a14
    0x2d42a12: xor    eax,eax
    0x2d42a14: movzx  esi,al
    0x2d42a17: mov    rdi,rbx
    0x2d42a1a: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2d42a1f: mov    eax,0x1
    0x2d42a24: add    rsp,0x10
    0x2d42a28: pop    rbx
    0x2d42a29: pop    r14
    0x2d42a2b: pop    rbp
    0x2d42a2c: ret
    */
    throw "TODO: reconstruct 0x2d42960";
}
// XP2 pending 0x2d42a30
int32 GameCore::Lua::IWorldBuilderMapManager::lSetImprovementType(lua_State * L) {
    /* XP2 assembly
    0x2d42a30: push   rbp
    0x2d42a31: push   r14
    0x2d42a33: push   rbx
    0x2d42a34: sub    rsp,0x10
    0x2d42a38: mov    rbx,rdi
    0x2d42a3b: mov    esi,0x1
    0x2d42a40: mov    edx,0x1
    0x2d42a45: call   1e9df50 <GameCore::Lua::ScopedInstance<GameCore::Lua::IWorldBuilderMapManager, GameCore::WorldBuilder::Map::Manager>::GetInstance(lua_State*, int, bool)@plt>
    0x2d42a4a: mov    rdi,rbx
    0x2d42a4d: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2d42a52: cmp    eax,0x3
    0x2d42a55: jl     2d42aa4
    0x2d42a57: lea    rbp,[rsp+0x8]
    0x2d42a5c: mov    rdi,rbp
    0x2d42a5f: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x2d42a64: mov    rdi,rbx
    0x2d42a67: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2d42a6c: xor    edx,edx
    0x2d42a6e: cmp    eax,0x3
    0x2d42a71: sete   dl
    0x2d42a74: mov    ecx,0x2
    0x2d42a79: sub    ecx,edx
    0x2d42a7b: lea    r8,[rsp+0x4]
    0x2d42a80: mov    edx,0x2
    0x2d42a85: mov    rdi,rbx
    0x2d42a88: mov    rsi,rbp
    0x2d42a8b: call   1f773c0 <GameCore::Cache::Lua::Utility::GetPlotLocation(lua_State*, GameCore::PlotCoord*, int, int, int*)@plt>
    0x2d42a90: test   al,al
    0x2d42a92: je     2d42aa4
    0x2d42a94: mov    rdi,rbx
    0x2d42a97: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2d42a9c: mov    esi,DWORD PTR [rsp+0x4]
    0x2d42aa0: cmp    eax,esi
    0x2d42aa2: jge    2d42abf
    0x2d42aa4: xor    eax,eax
    0x2d42aa6: movzx  esi,al
    0x2d42aa9: mov    rdi,rbx
    0x2d42aac: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2d42ab1: mov    eax,0x1
    0x2d42ab6: add    rsp,0x10
    0x2d42aba: pop    rbx
    0x2d42abb: pop    r14
    0x2d42abd: pop    rbp
    0x2d42abe: ret
    0x2d42abf: mov    rdi,rbx
    0x2d42ac2: call   1e8d970 <GameCore::Lua::Utility::GetNumberOrHash(lua_State*, int)@plt>
    0x2d42ac7: mov    r14d,eax
    0x2d42aca: mov    rdi,rbx
    0x2d42acd: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2d42ad2: mov    esi,DWORD PTR [rsp+0x4]
    0x2d42ad6: mov    ebp,0xffffffff
    0x2d42adb: cmp    eax,esi
    0x2d42add: jle    2d42aec
    0x2d42adf: add    esi,0x1
    0x2d42ae2: mov    rdi,rbx
    0x2d42ae5: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2d42aea: mov    ebp,eax
    0x2d42aec: call   1f03df0 <GameCore::WorldBuilder::Map::Manager::GetInstance()@plt>
    0x2d42af1: lea    rcx,[rsp+0x8]
    0x2d42af6: mov    rdi,rax
    0x2d42af9: mov    esi,r14d
    0x2d42afc: mov    edx,ebp
    0x2d42afe: call   1ee70f0 <GameCore::WorldBuilder::Map::Manager::SetImprovement(GameCore::ImprovementTypes, GameCore::PlayerTypes, GameCore::PlotCoord const&)@plt>
    0x2d42b03: jmp    2d42aa6
    */
    throw "TODO: reconstruct 0x2d42a30";
}
// XP2 pending 0x2d42b10
int32 GameCore::Lua::IWorldBuilderMapManager::lSetRouteType(lua_State * L) {
    /* XP2 assembly
    0x2d42b10: push   rbp
    0x2d42b11: push   r14
    0x2d42b13: push   rbx
    0x2d42b14: sub    rsp,0x10
    0x2d42b18: mov    rbx,rdi
    0x2d42b1b: mov    esi,0x1
    0x2d42b20: mov    edx,0x1
    0x2d42b25: call   1e9df50 <GameCore::Lua::ScopedInstance<GameCore::Lua::IWorldBuilderMapManager, GameCore::WorldBuilder::Map::Manager>::GetInstance(lua_State*, int, bool)@plt>
    0x2d42b2a: mov    rdi,rbx
    0x2d42b2d: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2d42b32: cmp    eax,0x3
    0x2d42b35: jl     2d42b84
    0x2d42b37: lea    rbp,[rsp+0x8]
    0x2d42b3c: mov    rdi,rbp
    0x2d42b3f: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x2d42b44: mov    rdi,rbx
    0x2d42b47: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2d42b4c: xor    edx,edx
    0x2d42b4e: cmp    eax,0x3
    0x2d42b51: sete   dl
    0x2d42b54: mov    ecx,0x2
    0x2d42b59: sub    ecx,edx
    0x2d42b5b: lea    r8,[rsp+0x4]
    0x2d42b60: mov    edx,0x2
    0x2d42b65: mov    rdi,rbx
    0x2d42b68: mov    rsi,rbp
    0x2d42b6b: call   1f773c0 <GameCore::Cache::Lua::Utility::GetPlotLocation(lua_State*, GameCore::PlotCoord*, int, int, int*)@plt>
    0x2d42b70: test   al,al
    0x2d42b72: je     2d42b84
    0x2d42b74: mov    rdi,rbx
    0x2d42b77: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2d42b7c: mov    esi,DWORD PTR [rsp+0x4]
    0x2d42b80: cmp    eax,esi
    0x2d42b82: jge    2d42b9f
    0x2d42b84: xor    eax,eax
    0x2d42b86: movzx  esi,al
    0x2d42b89: mov    rdi,rbx
    0x2d42b8c: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2d42b91: mov    eax,0x1
    0x2d42b96: add    rsp,0x10
    0x2d42b9a: pop    rbx
    0x2d42b9b: pop    r14
    0x2d42b9d: pop    rbp
    0x2d42b9e: ret
    0x2d42b9f: mov    rdi,rbx
    0x2d42ba2: call   1e8d970 <GameCore::Lua::Utility::GetNumberOrHash(lua_State*, int)@plt>
    0x2d42ba7: mov    r14d,eax
    0x2d42baa: mov    rdi,rbx
    0x2d42bad: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2d42bb2: mov    esi,DWORD PTR [rsp+0x4]
    0x2d42bb6: cmp    eax,esi
    0x2d42bb8: jle    2d42bc9
    0x2d42bba: add    esi,0x1
    0x2d42bbd: mov    rdi,rbx
    0x2d42bc0: call   1e16f30 <lua_toboolean(lua_State*, int)@plt>
    0x2d42bc5: mov    ebp,eax
    0x2d42bc7: jmp    2d42bcb
    0x2d42bc9: xor    ebp,ebp
    0x2d42bcb: call   1f03df0 <GameCore::WorldBuilder::Map::Manager::GetInstance()@plt>
    0x2d42bd0: movzx  edx,bpl
    0x2d42bd4: lea    rcx,[rsp+0x8]
    0x2d42bd9: mov    rdi,rax
    0x2d42bdc: mov    esi,r14d
    0x2d42bdf: call   1dfe880 <GameCore::WorldBuilder::Map::Manager::SetRoute(GameCore::RouteTypes, bool, GameCore::PlotCoord const&)@plt>
    0x2d42be4: jmp    2d42b86
    */
    throw "TODO: reconstruct 0x2d42b10";
}
// XP2 pending 0x2d42bf0
int32 GameCore::Lua::IWorldBuilderMapManager::lEditRiver(lua_State * L) {
    /* XP2 assembly
    0x2d42bf0: push   rbp
    0x2d42bf1: push   r15
    0x2d42bf3: push   r14
    0x2d42bf5: push   rbx
    0x2d42bf6: sub    rsp,0x18
    0x2d42bfa: mov    rbx,rdi
    0x2d42bfd: mov    esi,0x1
    0x2d42c02: mov    edx,0x1
    0x2d42c07: call   1e9df50 <GameCore::Lua::ScopedInstance<GameCore::Lua::IWorldBuilderMapManager, GameCore::WorldBuilder::Map::Manager>::GetInstance(lua_State*, int, bool)@plt>
    0x2d42c0c: mov    rdi,rbx
    0x2d42c0f: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2d42c14: xor    ebp,ebp
    0x2d42c16: mov    ecx,0x0
    0x2d42c1b: cmp    eax,0x4
    0x2d42c1e: jl     2d42cd2
    0x2d42c24: lea    rbp,[rsp+0x10]
    0x2d42c29: mov    rdi,rbp
    0x2d42c2c: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x2d42c31: mov    rdi,rbx
    0x2d42c34: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2d42c39: lea    ecx,[rax-0x2]
    0x2d42c3c: lea    r8,[rsp+0xc]
    0x2d42c41: mov    edx,0x2
    0x2d42c46: mov    rdi,rbx
    0x2d42c49: mov    rsi,rbp
    0x2d42c4c: call   1f773c0 <GameCore::Cache::Lua::Utility::GetPlotLocation(lua_State*, GameCore::PlotCoord*, int, int, int*)@plt>
    0x2d42c51: xor    ebp,ebp
    0x2d42c53: mov    ecx,0x0
    0x2d42c58: test   al,al
    0x2d42c5a: je     2d42cd2
    0x2d42c5c: mov    esi,DWORD PTR [rsp+0xc]
    0x2d42c60: lea    eax,[rsi+0x1]
    0x2d42c63: mov    DWORD PTR [rsp+0xc],eax
    0x2d42c67: mov    rdi,rbx
    0x2d42c6a: call   1e8d970 <GameCore::Lua::Utility::GetNumberOrHash(lua_State*, int)@plt>
    0x2d42c6f: mov    r15d,eax
    0x2d42c72: mov    esi,DWORD PTR [rsp+0xc]
    0x2d42c76: lea    eax,[rsi+0x1]
    0x2d42c79: mov    DWORD PTR [rsp+0xc],eax
    0x2d42c7d: mov    rdi,rbx
    0x2d42c80: call   1e16f30 <lua_toboolean(lua_State*, int)@plt>
    0x2d42c85: mov    r14d,eax
    0x2d42c88: mov    rdi,rbx
    0x2d42c8b: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2d42c90: cmp    eax,0x5
    0x2d42c93: jl     2d42cac
    0x2d42c95: mov    esi,DWORD PTR [rsp+0xc]
    0x2d42c99: lea    eax,[rsi+0x1]
    0x2d42c9c: mov    DWORD PTR [rsp+0xc],eax
    0x2d42ca0: mov    rdi,rbx
    0x2d42ca3: call   1e16f30 <lua_toboolean(lua_State*, int)@plt>
    0x2d42ca8: mov    ebp,eax
    0x2d42caa: jmp    2d42cae
    0x2d42cac: xor    ebp,ebp
    0x2d42cae: call   1f03df0 <GameCore::WorldBuilder::Map::Manager::GetInstance()@plt>
    0x2d42cb3: movzx  esi,r14b
    0x2d42cb7: movzx  r8d,bpl
    0x2d42cbb: lea    rdx,[rsp+0x10]
    0x2d42cc0: mov    rdi,rax
    0x2d42cc3: mov    ecx,r15d
    0x2d42cc6: call   1f37fa0 <GameCore::WorldBuilder::Map::Manager::EditRiver(bool, GameCore::PlotCoord const&, GameCore::DirectionTypes, bool)@plt>
    0x2d42ccb: mov    ebp,eax
    0x2d42ccd: test   ebp,ebp
    0x2d42ccf: sete   cl
    0x2d42cd2: movzx  esi,cl
    0x2d42cd5: mov    rdi,rbx
    0x2d42cd8: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2d42cdd: mov    rdi,rbx
    0x2d42ce0: mov    esi,ebp
    0x2d42ce2: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2d42ce7: mov    eax,0x2
    0x2d42cec: add    rsp,0x18
    0x2d42cf0: pop    rbx
    0x2d42cf1: pop    r14
    0x2d42cf3: pop    r15
    0x2d42cf5: pop    rbp
    0x2d42cf6: ret
    */
    throw "TODO: reconstruct 0x2d42bf0";
}
// XP2 pending 0x2d42d00
int32 GameCore::Lua::IWorldBuilderMapManager::lDoesPlotBorderRiver(lua_State * L) {
    /* XP2 assembly
    0x2d42d00: push   r14
    0x2d42d02: push   rbx
    0x2d42d03: sub    rsp,0x18
    0x2d42d07: mov    rbx,rdi
    0x2d42d0a: mov    esi,0x1
    0x2d42d0f: mov    edx,0x1
    0x2d42d14: call   1e9df50 <GameCore::Lua::ScopedInstance<GameCore::Lua::IWorldBuilderMapManager, GameCore::WorldBuilder::Map::Manager>::GetInstance(lua_State*, int, bool)@plt>
    0x2d42d19: lea    r14,[rsp+0x8]
    0x2d42d1e: mov    rdi,r14
    0x2d42d21: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x2d42d26: mov    rdi,rbx
    0x2d42d29: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2d42d2e: lea    ecx,[rax-0x2]
    0x2d42d31: lea    r8,[rsp+0x14]
    0x2d42d36: mov    edx,0x2
    0x2d42d3b: mov    rdi,rbx
    0x2d42d3e: mov    rsi,r14
    0x2d42d41: call   1f773c0 <GameCore::Cache::Lua::Utility::GetPlotLocation(lua_State*, GameCore::PlotCoord*, int, int, int*)@plt>
    0x2d42d46: xor    esi,esi
    0x2d42d48: test   al,al
    0x2d42d4a: je     2d42d61
    0x2d42d4c: call   1f03df0 <GameCore::WorldBuilder::Map::Manager::GetInstance()@plt>
    0x2d42d51: lea    rsi,[rsp+0x8]
    0x2d42d56: mov    rdi,rax
    0x2d42d59: call   1ebb900 <GameCore::WorldBuilder::Map::Manager::DoesPlotBorderRiver(GameCore::PlotCoord const&)@plt>
    0x2d42d5e: movzx  esi,al
    0x2d42d61: mov    rdi,rbx
    0x2d42d64: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2d42d69: mov    eax,0x1
    0x2d42d6e: add    rsp,0x18
    0x2d42d72: pop    rbx
    0x2d42d73: pop    r14
    0x2d42d75: ret
    */
    throw "TODO: reconstruct 0x2d42d00";
}
// XP2 pending 0x2d42d80
int32 GameCore::Lua::IWorldBuilderMapManager::lEditCliff(lua_State * L) {
    /* XP2 assembly
    0x2d42d80: push   rbp
    0x2d42d81: push   r15
    0x2d42d83: push   r14
    0x2d42d85: push   rbx
    0x2d42d86: sub    rsp,0x18
    0x2d42d8a: mov    rbx,rdi
    0x2d42d8d: mov    esi,0x1
    0x2d42d92: mov    edx,0x1
    0x2d42d97: call   1e9df50 <GameCore::Lua::ScopedInstance<GameCore::Lua::IWorldBuilderMapManager, GameCore::WorldBuilder::Map::Manager>::GetInstance(lua_State*, int, bool)@plt>
    0x2d42d9c: mov    rdi,rbx
    0x2d42d9f: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2d42da4: cmp    eax,0x4
    0x2d42da7: jl     2d42e2e
    0x2d42dad: lea    rbp,[rsp+0x10]
    0x2d42db2: mov    rdi,rbp
    0x2d42db5: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x2d42dba: mov    rdi,rbx
    0x2d42dbd: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2d42dc2: lea    ecx,[rax-0x2]
    0x2d42dc5: lea    r8,[rsp+0xc]
    0x2d42dca: mov    edx,0x2
    0x2d42dcf: mov    rdi,rbx
    0x2d42dd2: mov    rsi,rbp
    0x2d42dd5: call   1f773c0 <GameCore::Cache::Lua::Utility::GetPlotLocation(lua_State*, GameCore::PlotCoord*, int, int, int*)@plt>
    0x2d42dda: test   al,al
    0x2d42ddc: je     2d42e2e
    0x2d42dde: mov    esi,DWORD PTR [rsp+0xc]
    0x2d42de2: lea    eax,[rsi+0x1]
    0x2d42de5: mov    DWORD PTR [rsp+0xc],eax
    0x2d42de9: mov    rdi,rbx
    0x2d42dec: call   1e8d970 <GameCore::Lua::Utility::GetNumberOrHash(lua_State*, int)@plt>
    0x2d42df1: mov    r15d,eax
    0x2d42df4: mov    esi,DWORD PTR [rsp+0xc]
    0x2d42df8: lea    eax,[rsi+0x1]
    0x2d42dfb: mov    DWORD PTR [rsp+0xc],eax
    0x2d42dff: mov    rdi,rbx
    0x2d42e02: call   1e16f30 <lua_toboolean(lua_State*, int)@plt>
    0x2d42e07: mov    r14d,eax
    0x2d42e0a: mov    rdi,rbx
    0x2d42e0d: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2d42e12: cmp    eax,0x5
    0x2d42e15: jl     2d42e32
    0x2d42e17: mov    esi,DWORD PTR [rsp+0xc]
    0x2d42e1b: lea    eax,[rsi+0x1]
    0x2d42e1e: mov    DWORD PTR [rsp+0xc],eax
    0x2d42e22: mov    rdi,rbx
    0x2d42e25: call   1e16f30 <lua_toboolean(lua_State*, int)@plt>
    0x2d42e2a: mov    ebp,eax
    0x2d42e2c: jmp    2d42e34
    0x2d42e2e: xor    eax,eax
    0x2d42e30: jmp    2d42e51
    0x2d42e32: xor    ebp,ebp
    0x2d42e34: call   1f03df0 <GameCore::WorldBuilder::Map::Manager::GetInstance()@plt>
    0x2d42e39: movzx  esi,r14b
    0x2d42e3d: movzx  r8d,bpl
    0x2d42e41: lea    rdx,[rsp+0x10]
    0x2d42e46: mov    rdi,rax
    0x2d42e49: mov    ecx,r15d
    0x2d42e4c: call   1ea4980 <GameCore::WorldBuilder::Map::Manager::EditCliff(bool, GameCore::PlotCoord const&, GameCore::DirectionTypes, bool)@plt>
    0x2d42e51: movzx  esi,al
    0x2d42e54: mov    rdi,rbx
    0x2d42e57: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2d42e5c: mov    eax,0x1
    0x2d42e61: add    rsp,0x18
    0x2d42e65: pop    rbx
    0x2d42e66: pop    r14
    0x2d42e68: pop    r15
    0x2d42e6a: pop    rbp
    0x2d42e6b: ret
    */
    throw "TODO: reconstruct 0x2d42d80";
}
// XP2 pending 0x2d42e70
int32 GameCore::Lua::IWorldBuilderMapManager::lSetRevealed(lua_State * L) {
    /* XP2 assembly
    0x2d42e70: push   rbp
    0x2d42e71: push   r14
    0x2d42e73: push   rbx
    0x2d42e74: sub    rsp,0x10
    0x2d42e78: mov    rbx,rdi
    0x2d42e7b: mov    esi,0x1
    0x2d42e80: mov    edx,0x1
    0x2d42e85: call   1e9df50 <GameCore::Lua::ScopedInstance<GameCore::Lua::IWorldBuilderMapManager, GameCore::WorldBuilder::Map::Manager>::GetInstance(lua_State*, int, bool)@plt>
    0x2d42e8a: mov    rdi,rbx
    0x2d42e8d: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2d42e92: cmp    eax,0x4
    0x2d42e95: jl     2d42f07
    0x2d42e97: lea    r14,[rsp+0x8]
    0x2d42e9c: mov    rdi,r14
    0x2d42e9f: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x2d42ea4: lea    r8,[rsp+0x4]
    0x2d42ea9: mov    edx,0x2
    0x2d42eae: mov    ecx,0x2
    0x2d42eb3: mov    rdi,rbx
    0x2d42eb6: mov    rsi,r14
    0x2d42eb9: call   1f773c0 <GameCore::Cache::Lua::Utility::GetPlotLocation(lua_State*, GameCore::PlotCoord*, int, int, int*)@plt>
    0x2d42ebe: test   al,al
    0x2d42ec0: je     2d42f07
    0x2d42ec2: mov    esi,DWORD PTR [rsp+0x4]
    0x2d42ec6: lea    eax,[rsi+0x1]
    0x2d42ec9: mov    DWORD PTR [rsp+0x4],eax
    0x2d42ecd: mov    rdi,rbx
    0x2d42ed0: call   1e16f30 <lua_toboolean(lua_State*, int)@plt>
    0x2d42ed5: mov    r14d,eax
    0x2d42ed8: mov    esi,DWORD PTR [rsp+0x4]
    0x2d42edc: lea    eax,[rsi+0x1]
    0x2d42edf: mov    DWORD PTR [rsp+0x4],eax
    0x2d42ee3: mov    rdi,rbx
    0x2d42ee6: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2d42eeb: mov    ebp,eax
    0x2d42eed: call   1f03df0 <GameCore::WorldBuilder::Map::Manager::GetInstance()@plt>
    0x2d42ef2: movzx  esi,r14b
    0x2d42ef6: lea    rcx,[rsp+0x8]
    0x2d42efb: mov    rdi,rax
    0x2d42efe: mov    edx,ebp
    0x2d42f00: call   1f88010 <GameCore::WorldBuilder::Map::Manager::SetRevealed(bool, GameCore::PlayerTypes, GameCore::PlotCoord const&)@plt>
    0x2d42f05: jmp    2d42f09
    0x2d42f07: xor    eax,eax
    0x2d42f09: movzx  esi,al
    0x2d42f0c: mov    rdi,rbx
    0x2d42f0f: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2d42f14: mov    eax,0x1
    0x2d42f19: add    rsp,0x10
    0x2d42f1d: pop    rbx
    0x2d42f1e: pop    r14
    0x2d42f20: pop    rbp
    0x2d42f21: ret
    */
    throw "TODO: reconstruct 0x2d42e70";
}
// XP2 pending 0x2d42f30
int32 GameCore::Lua::IWorldBuilderMapManager::lSetAllRevealed(lua_State * L) {
    /* XP2 assembly
    0x2d42f30: push   rbp
    0x2d42f31: push   r14
    0x2d42f33: push   rbx
    0x2d42f34: mov    rbx,rdi
    0x2d42f37: mov    esi,0x1
    0x2d42f3c: mov    edx,0x1
    0x2d42f41: call   1e9df50 <GameCore::Lua::ScopedInstance<GameCore::Lua::IWorldBuilderMapManager, GameCore::WorldBuilder::Map::Manager>::GetInstance(lua_State*, int, bool)@plt>
    0x2d42f46: mov    rdi,rbx
    0x2d42f49: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2d42f4e: xor    esi,esi
    0x2d42f50: cmp    eax,0x3
    0x2d42f53: jl     2d42f8a
    0x2d42f55: mov    esi,0x2
    0x2d42f5a: mov    rdi,rbx
    0x2d42f5d: call   1e16f30 <lua_toboolean(lua_State*, int)@plt>
    0x2d42f62: mov    r14d,eax
    0x2d42f65: mov    esi,0x3
    0x2d42f6a: mov    rdi,rbx
    0x2d42f6d: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2d42f72: mov    ebp,eax
    0x2d42f74: call   1f03df0 <GameCore::WorldBuilder::Map::Manager::GetInstance()@plt>
    0x2d42f79: movzx  esi,r14b
    0x2d42f7d: mov    rdi,rax
    0x2d42f80: mov    edx,ebp
    0x2d42f82: call   1ebde80 <GameCore::WorldBuilder::Map::Manager::SetAllRevealed(bool, GameCore::PlayerTypes)@plt>
    0x2d42f87: movzx  esi,al
    0x2d42f8a: mov    rdi,rbx
    0x2d42f8d: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2d42f92: mov    eax,0x1
    0x2d42f97: pop    rbx
    0x2d42f98: pop    r14
    0x2d42f9a: pop    rbp
    0x2d42f9b: ret
    */
    throw "TODO: reconstruct 0x2d42f30";
}
// XP2 pending 0x2d42fa0
int32 GameCore::Lua::IWorldBuilderMapManager::lGetPlotValue(lua_State * L) {
    /* XP2 assembly
    0x2d42fa0: push   rbp
    0x2d42fa1: push   r15
    0x2d42fa3: push   r14
    0x2d42fa5: push   r13
    0x2d42fa7: push   r12
    0x2d42fa9: push   rbx
    0x2d42faa: push   rax
    0x2d42fab: mov    rbx,rdi
    0x2d42fae: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2d42fb3: lea    ecx,[rax-0x2]
    0x2d42fb6: mov    rsi,rsp
    0x2d42fb9: lea    r8,[rsp+0x4]
    0x2d42fbe: mov    edx,0x2
    0x2d42fc3: mov    rdi,rbx
    0x2d42fc6: call   1ea7d50 <GameCore::Lua::IMapPlot::GetPlotIndex(lua_State*, int*, int, int, int*)@plt>
    0x2d42fcb: xor    r13d,r13d
    0x2d42fce: test   al,al
    0x2d42fd0: je     2d430a3
    0x2d42fd6: mov    r13d,0x1
    0x2d42fdc: mov    esi,0x1
    0x2d42fe1: mov    edx,0x1
    0x2d42fe6: mov    rdi,rbx
    0x2d42fe9: call   1e9df50 <GameCore::Lua::ScopedInstance<GameCore::Lua::IWorldBuilderMapManager, GameCore::WorldBuilder::Map::Manager>::GetInstance(lua_State*, int, bool)@plt>
    0x2d42fee: mov    r14,rax
    0x2d42ff1: mov    esi,0x3
    0x2d42ff6: mov    rdi,rbx
    0x2d42ff9: call   1e8d970 <GameCore::Lua::Utility::GetNumberOrHash(lua_State*, int)@plt>
    0x2d42ffe: mov    r15d,eax
    0x2d43001: mov    rdi,rbx
    0x2d43004: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2d43009: cmp    eax,0x4
    0x2d4300c: jl     2d4306b
    0x2d4300e: mov    esi,0x4
    0x2d43013: mov    rdi,rbx
    0x2d43016: call   1f90940 <lua_isstring(lua_State*, int)@plt>
    0x2d4301b: test   eax,eax
    0x2d4301d: je     2d4306b
    0x2d4301f: mov    r12d,DWORD PTR [rsp]
    0x2d43023: mov    esi,0x4
    0x2d43028: mov    rdi,rbx
    0x2d4302b: call   1ebce50 <lua_tostring(lua_State*, int)@plt>
    0x2d43030: mov    rdi,r14
    0x2d43033: mov    esi,r12d
    0x2d43036: mov    edx,r15d
    0x2d43039: mov    rcx,rax
    0x2d4303c: call   1f2d5a0 <GameCore::WorldBuilder::Map::Manager::GetPlotValue(int, GameCore::Map::Properties::Types, char const*)@plt>
    0x2d43041: mov    r14,rax
    0x2d43044: call   1f614b0 <GameCore::Context::Globals::GetScriptSystem()@plt>
    0x2d43049: mov    r15,rax
    0x2d4304c: mov    rax,QWORD PTR [r15]
    0x2d4304f: mov    rbp,QWORD PTR [rax+0xa0]
    0x2d43056: mov    rdi,r14
    0x2d43059: call   1f342d0 <GameCore::WorldBuilder::ValueEntry::GetValue() const@plt>
    0x2d4305e: mov    rdi,r15
    0x2d43061: mov    rsi,rbx
    0x2d43064: mov    rdx,rax
    0x2d43067: call   rbp
    0x2d43069: jmp    2d430a3
    0x2d4306b: mov    esi,DWORD PTR [rsp]
    0x2d4306e: mov    rdi,r14
    0x2d43071: mov    edx,r15d
    0x2d43074: call   1f4f0e0 <GameCore::WorldBuilder::Map::Manager::GetPlotValue(int, GameCore::Map::Properties::Types)@plt>
    0x2d43079: mov    r14,rax
    0x2d4307c: call   1f614b0 <GameCore::Context::Globals::GetScriptSystem()@plt>
    0x2d43081: mov    rbp,rax
    0x2d43084: mov    rax,QWORD PTR [rbp+0x0]
    0x2d43088: mov    r15,QWORD PTR [rax+0xa0]
    0x2d4308f: mov    rdi,r14
    0x2d43092: call   1f342d0 <GameCore::WorldBuilder::ValueEntry::GetValue() const@plt>
    0x2d43097: mov    rdi,rbp
    0x2d4309a: mov    rsi,rbx
    0x2d4309d: mov    rdx,rax
    0x2d430a0: call   r15
    0x2d430a3: mov    eax,r13d
    0x2d430a6: add    rsp,0x8
    0x2d430aa: pop    rbx
    0x2d430ab: pop    r12
    0x2d430ad: pop    r13
    0x2d430af: pop    r14
    0x2d430b1: pop    r15
    0x2d430b3: pop    rbp
    0x2d430b4: ret
    */
    throw "TODO: reconstruct 0x2d42fa0";
}
// XP2 pending 0x2d430c0
int32 GameCore::Lua::IWorldBuilderMapManager::lSetPlotValue(lua_State * L) {
    /* XP2 assembly
    0x2d430c0: push   rbp
    0x2d430c1: push   r14
    0x2d430c3: push   rbx
    0x2d430c4: sub    rsp,0x50
    0x2d430c8: mov    rbp,rdi
    0x2d430cb: mov    esi,0x1
    0x2d430d0: mov    edx,0x1
    0x2d430d5: call   1e9df50 <GameCore::Lua::ScopedInstance<GameCore::Lua::IWorldBuilderMapManager, GameCore::WorldBuilder::Map::Manager>::GetInstance(lua_State*, int, bool)@plt>
    0x2d430da: mov    rbx,rax
    0x2d430dd: mov    rdi,rbp
    0x2d430e0: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2d430e5: lea    ecx,[rax-0x2]
    0x2d430e8: lea    rsi,[rsp+0xc]
    0x2d430ed: lea    r8,[rsp+0x8]
    0x2d430f2: mov    edx,0x2
    0x2d430f7: mov    rdi,rbp
    0x2d430fa: call   1ea7d50 <GameCore::Lua::IMapPlot::GetPlotIndex(lua_State*, int*, int, int, int*)@plt>
    0x2d430ff: test   al,al
    0x2d43101: je     2d431ca
    0x2d43107: mov    esi,0x3
    0x2d4310c: mov    rdi,rbp
    0x2d4310f: call   1e8d970 <GameCore::Lua::Utility::GetNumberOrHash(lua_State*, int)@plt>
    0x2d43114: mov    r14d,eax
    0x2d43117: lea    rdi,[rsp+0x10]
    0x2d4311c: call   1e3b790 <GameCore::WorldBuilder::ValueEntry::ValueEntry()@plt>
    0x2d43121: add    DWORD PTR [rsp+0x8],0x1
    0x2d43126: mov    rdi,rbp
    0x2d43129: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2d4312e: mov    esi,DWORD PTR [rsp+0x8]
    0x2d43132: cmp    eax,esi
    0x2d43134: jle    2d43150
    0x2d43136: mov    rdi,rbp
    0x2d43139: call   1ebce50 <lua_tostring(lua_State*, int)@plt>
    0x2d4313e: lea    rdi,[rsp+0x10]
    0x2d43143: mov    rsi,rax
    0x2d43146: call   1f5bd50 <GameCore::WorldBuilder::ValueEntry::SetName(char const*)@plt>
    0x2d4314b: add    DWORD PTR [rsp+0x8],0x1
    0x2d43150: mov    esi,DWORD PTR [rsp+0x8]
    0x2d43154: mov    rdi,rbp
    0x2d43157: call   1eb9780 <lua_isnumber(lua_State*, int)@plt>
    0x2d4315c: test   eax,eax
    0x2d4315e: je     2d43193
    0x2d43160: mov    esi,DWORD PTR [rsp+0x8]
    0x2d43164: mov    rdi,rbp
    0x2d43167: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2d4316c: lea    rdi,[rsp+0x38]
    0x2d43171: mov    esi,eax
    0x2d43173: call   1f7a610 <Data::TypedVariant::TypedVariant(int)@plt>
    0x2d43178: lea    rdi,[rsp+0x10]
    0x2d4317d: lea    rsi,[rsp+0x38]
    0x2d43182: call   1e55a00 <GameCore::WorldBuilder::ValueEntry::SetValue(Data::TypedVariant&&)@plt>
    0x2d43187: lea    rdi,[rsp+0x38]
    0x2d4318c: call   1fb90c8 <Data::TypedVariant::~TypedVariant()@plt>
    0x2d43191: jmp    2d431ac
    0x2d43193: mov    esi,DWORD PTR [rsp+0x8]
    0x2d43197: mov    rdi,rbp
    0x2d4319a: call   1ebce50 <lua_tostring(lua_State*, int)@plt>
    0x2d4319f: lea    rdi,[rsp+0x10]
    0x2d431a4: mov    rsi,rax
    0x2d431a7: call   1fa4a80 <GameCore::WorldBuilder::ValueEntry::SetValue(char const*)@plt>
    0x2d431ac: mov    esi,DWORD PTR [rsp+0xc]
    0x2d431b0: lea    rcx,[rsp+0x10]
    0x2d431b5: mov    rdi,rbx
    0x2d431b8: mov    edx,r14d
    0x2d431bb: call   1fb6480 <GameCore::WorldBuilder::Map::Manager::SetPlotValue(int, GameCore::Map::Properties::Types, GameCore::WorldBuilder::ValueEntry&&)@plt>
    0x2d431c0: lea    rdi,[rsp+0x10]
    0x2d431c5: call   1fb9458 <GameCore::WorldBuilder::ValueEntry::~ValueEntry()@plt>
    0x2d431ca: xor    eax,eax
    0x2d431cc: add    rsp,0x50
    0x2d431d0: pop    rbx
    0x2d431d1: pop    r14
    0x2d431d3: pop    rbp
    0x2d431d4: ret
    0x2d431d5: mov    rbx,rax
    0x2d431d8: lea    rdi,[rsp+0x38]
    0x2d431dd: call   1fb90c8 <Data::TypedVariant::~TypedVariant()@plt>
    0x2d431e2: jmp    2d431e9
    0x2d431e4: jmp    2d431e6
    0x2d431e6: mov    rbx,rax
    0x2d431e9: lea    rdi,[rsp+0x10]
    0x2d431ee: call   1fb9458 <GameCore::WorldBuilder::ValueEntry::~ValueEntry()@plt>
    0x2d431f3: mov    rdi,rbx
    0x2d431f6: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d430c0";
}
// XP2 pending 0x2d43200
int32 GameCore::Lua::IWorldBuilderMapManager::lCanPlaceFeature(lua_State * L) {
    /* XP2 assembly
    0x2d43200: push   r15
    0x2d43202: push   r14
    0x2d43204: push   rbx
    0x2d43205: sub    rsp,0x20
    0x2d43209: mov    rbx,rdi
    0x2d4320c: mov    esi,0x1
    0x2d43211: mov    edx,0x1
    0x2d43216: call   1e9df50 <GameCore::Lua::ScopedInstance<GameCore::Lua::IWorldBuilderMapManager, GameCore::WorldBuilder::Map::Manager>::GetInstance(lua_State*, int, bool)@plt>
    0x2d4321b: mov    rdi,rbx
    0x2d4321e: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2d43223: cmp    eax,0x3
    0x2d43226: jl     2d43357
    0x2d4322c: lea    r14,[rsp+0x18]
    0x2d43231: mov    rdi,r14
    0x2d43234: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x2d43239: mov    rdi,rbx
    0x2d4323c: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2d43241: lea    ecx,[rax-0x2]
    0x2d43244: lea    r8,[rsp+0xc]
    0x2d43249: mov    edx,0x2
    0x2d4324e: mov    rdi,rbx
    0x2d43251: mov    rsi,r14
    0x2d43254: call   1f773c0 <GameCore::Cache::Lua::Utility::GetPlotLocation(lua_State*, GameCore::PlotCoord*, int, int, int*)@plt>
    0x2d43259: test   al,al
    0x2d4325b: je     2d43357
    0x2d43261: lea    rdi,[rsp+0x10]
    0x2d43266: call   1eaecf0 <GameCore::Map::Terrain::Builder::FeatureParam::FeatureParam()@plt>
    0x2d4326b: lea    rdi,[rsp+0xa]
    0x2d43270: call   1e1fe80 <GameCore::Map::Terrain::Builder::FeatureCheckOptions::FeatureCheckOptions()@plt>
    0x2d43275: mov    rdi,rbx
    0x2d43278: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2d4327d: mov    esi,DWORD PTR [rsp+0xc]
    0x2d43281: cmp    eax,esi
    0x2d43283: jl     2d432b3
    0x2d43285: mov    rdi,rbx
    0x2d43288: call   1f84f20 <lua_istable(lua_State*, int)@plt>
    0x2d4328d: test   eax,eax
    0x2d4328f: je     2d432b3
    0x2d43291: mov    esi,DWORD PTR [rsp+0xc]
    0x2d43295: lea    rdx,[rsp+0x10]
    0x2d4329a: lea    rcx,[rsp+0xa]
    0x2d4329f: mov    rdi,rbx
    0x2d432a2: call   1e7b940 <GameCore::Lua::IMapTerrainBuilder::GetFeatureParameters(lua_State*, int, GameCore::Map::Terrain::Builder::FeatureParam&, GameCore::Map::Terrain::Builder::FeatureCheckOptions&)@plt>
    0x2d432a7: cmp    DWORD PTR [rsp+0x10],0xffffffff
    0x2d432ac: jne    2d4330e
    0x2d432ae: jmp    2d43357
    0x2d432b3: mov    esi,DWORD PTR [rsp+0xc]
    0x2d432b7: mov    rdi,rbx
    0x2d432ba: call   1e8d970 <GameCore::Lua::Utility::GetNumberOrHash(lua_State*, int)@plt>
    0x2d432bf: mov    DWORD PTR [rsp+0x10],eax
    0x2d432c3: add    DWORD PTR [rsp+0xc],0x1
    0x2d432c8: mov    rdi,rbx
    0x2d432cb: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2d432d0: mov    esi,DWORD PTR [rsp+0xc]
    0x2d432d4: cmp    eax,esi
    0x2d432d6: jl     2d43307
    0x2d432d8: lea    rdx,[rsp+0x10]
    0x2d432dd: lea    rcx,[rsp+0xa]
    0x2d432e2: mov    rdi,rbx
    0x2d432e5: call   1e7b940 <GameCore::Lua::IMapTerrainBuilder::GetFeatureParameters(lua_State*, int, GameCore::Map::Terrain::Builder::FeatureParam&, GameCore::Map::Terrain::Builder::FeatureCheckOptions&)@plt>
    0x2d432ea: test   al,al
    0x2d432ec: jne    2d43307
    0x2d432ee: mov    esi,DWORD PTR [rsp+0xc]
    0x2d432f2: mov    rdi,rbx
    0x2d432f5: call   1e16f30 <lua_toboolean(lua_State*, int)@plt>
    0x2d432fa: lea    rdi,[rsp+0xb]
    0x2d432ff: movzx  esi,al
    0x2d43302: call   1e29fa0 <GameCore::Map::Terrain::Builder::FeatureCheckOptions::IgnoreExistingFeature::operator=(bool)@plt>
    0x2d43307: cmp    DWORD PTR [rsp+0x10],0xffffffff
    0x2d4330c: je     2d43357
    0x2d4330e: call   1e6d480 <GameCore::Map::Edit()@plt>
    0x2d43313: mov    r14,rax
    0x2d43316: lea    rsi,[rsp+0x18]
    0x2d4331b: mov    rdi,r14
    0x2d4331e: call   1e95500 <GameCore::Map::IInstance::IsPlot(GameCore::PlotCoord const&) const@plt>
    0x2d43323: test   al,al
    0x2d43325: je     2d43357
    0x2d43327: mov    rdi,r14
    0x2d4332a: call   1f235f0 <GameCore::Map::Instance::GetTerrainBuilder()@plt>
    0x2d4332f: mov    r15,rax
    0x2d43332: mov    rax,QWORD PTR [r14]
    0x2d43335: lea    rsi,[rsp+0x18]
    0x2d4333a: mov    rdi,r14
    0x2d4333d: call   QWORD PTR [rax+0x78]
    0x2d43340: mov    rdx,QWORD PTR [rsp+0x10]
    0x2d43345: movzx  ecx,WORD PTR [rsp+0xa]
    0x2d4334a: mov    rdi,r15
    0x2d4334d: mov    rsi,rax
    0x2d43350: call   1f13500 <GameCore::Map::Terrain::Builder::CanHaveFeature(GameCore::Map::Plot::Instance const*, GameCore::Map::Terrain::Builder::FeatureParam, GameCore::Map::Terrain::Builder::FeatureCheckOptions) const@plt>
    0x2d43355: jmp    2d43359
    0x2d43357: xor    eax,eax
    0x2d43359: movzx  esi,al
    0x2d4335c: mov    rdi,rbx
    0x2d4335f: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2d43364: mov    eax,0x1
    0x2d43369: add    rsp,0x20
    0x2d4336d: pop    rbx
    0x2d4336e: pop    r14
    0x2d43370: pop    r15
    0x2d43372: ret
    */
    throw "TODO: reconstruct 0x2d43200";
}
// XP2 pending 0x2d43380
int32 GameCore::Lua::IWorldBuilderMapManager::lCanPlaceResource(lua_State * L) {
    /* XP2 assembly
    0x2d43380: push   rbp
    0x2d43381: push   r15
    0x2d43383: push   r14
    0x2d43385: push   r12
    0x2d43387: push   rbx
    0x2d43388: sub    rsp,0x10
    0x2d4338c: mov    rbx,rdi
    0x2d4338f: mov    esi,0x1
    0x2d43394: mov    edx,0x1
    0x2d43399: call   1e9df50 <GameCore::Lua::ScopedInstance<GameCore::Lua::IWorldBuilderMapManager, GameCore::WorldBuilder::Map::Manager>::GetInstance(lua_State*, int, bool)@plt>
    0x2d4339e: mov    rdi,rbx
    0x2d433a1: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2d433a6: cmp    eax,0x3
    0x2d433a9: jl     2d43417
    0x2d433ab: lea    rbp,[rsp+0x8]
    0x2d433b0: mov    rdi,rbp
    0x2d433b3: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x2d433b8: mov    rdi,rbx
    0x2d433bb: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2d433c0: xor    edx,edx
    0x2d433c2: cmp    eax,0x3
    0x2d433c5: sete   dl
    0x2d433c8: mov    ecx,0x2
    0x2d433cd: sub    ecx,edx
    0x2d433cf: lea    r8,[rsp+0x4]
    0x2d433d4: mov    edx,0x2
    0x2d433d9: mov    rdi,rbx
    0x2d433dc: mov    rsi,rbp
    0x2d433df: call   1f773c0 <GameCore::Cache::Lua::Utility::GetPlotLocation(lua_State*, GameCore::PlotCoord*, int, int, int*)@plt>
    0x2d433e4: test   al,al
    0x2d433e6: je     2d43417
    0x2d433e8: mov    esi,DWORD PTR [rsp+0x4]
    0x2d433ec: mov    rdi,rbx
    0x2d433ef: call   1e8d970 <GameCore::Lua::Utility::GetNumberOrHash(lua_State*, int)@plt>
    0x2d433f4: mov    r14d,eax
    0x2d433f7: mov    rdi,rbx
    0x2d433fa: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2d433ff: mov    esi,DWORD PTR [rsp+0x4]
    0x2d43403: cmp    eax,esi
    0x2d43405: jle    2d4341b
    0x2d43407: add    esi,0x1
    0x2d4340a: mov    rdi,rbx
    0x2d4340d: call   1e16f30 <lua_toboolean(lua_State*, int)@plt>
    0x2d43412: mov    r15d,eax
    0x2d43415: jmp    2d4341e
    0x2d43417: xor    eax,eax
    0x2d43419: jmp    2d43452
    0x2d4341b: xor    r15d,r15d
    0x2d4341e: call   1eef550 <GameCore::Map::GetInstance()@plt>
    0x2d43423: mov    rbp,rax
    0x2d43426: mov    rdi,rbp
    0x2d43429: call   1e60920 <GameCore::Map::Instance::GetResourceBuilder() const@plt>
    0x2d4342e: mov    r12,rax
    0x2d43431: mov    rax,QWORD PTR [rbp+0x0]
    0x2d43435: lea    rsi,[rsp+0x8]
    0x2d4343a: mov    rdi,rbp
    0x2d4343d: call   QWORD PTR [rax+0x78]
    0x2d43440: movzx  ecx,r15b
    0x2d43444: mov    rdi,r12
    0x2d43447: mov    rsi,rax
    0x2d4344a: mov    edx,r14d
    0x2d4344d: call   1f87900 <GameCore::Map::Resource::Builder::CanHaveResource(GameCore::Map::Plot::Instance const*, GameCore::ResourceTypes, bool) const@plt>
    0x2d43452: movzx  esi,al
    0x2d43455: mov    rdi,rbx
    0x2d43458: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2d4345d: mov    eax,0x1
    0x2d43462: add    rsp,0x10
    0x2d43466: pop    rbx
    0x2d43467: pop    r12
    0x2d43469: pop    r14
    0x2d4346b: pop    r15
    0x2d4346d: pop    rbp
    0x2d4346e: ret
    */
    throw "TODO: reconstruct 0x2d43380";
}
// XP2 pending 0x2d43470
int32 GameCore::Lua::IWorldBuilderMapManager::lCanPlaceImprovement(lua_State * L) {
    /* XP2 assembly
    0x2d43470: push   rbp
    0x2d43471: push   r15
    0x2d43473: push   r14
    0x2d43475: push   r13
    0x2d43477: push   r12
    0x2d43479: push   rbx
    0x2d4347a: sub    rsp,0x18
    0x2d4347e: mov    rbx,rdi
    0x2d43481: mov    esi,0x1
    0x2d43486: mov    edx,0x1
    0x2d4348b: call   1e9df50 <GameCore::Lua::ScopedInstance<GameCore::Lua::IWorldBuilderMapManager, GameCore::WorldBuilder::Map::Manager>::GetInstance(lua_State*, int, bool)@plt>
    0x2d43490: mov    rdi,rbx
    0x2d43493: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2d43498: cmp    eax,0x4
    0x2d4349b: jl     2d43513
    0x2d4349d: lea    rbp,[rsp+0x10]
    0x2d434a2: mov    rdi,rbp
    0x2d434a5: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x2d434aa: lea    r8,[rsp+0xc]
    0x2d434af: mov    edx,0x2
    0x2d434b4: mov    ecx,0x3
    0x2d434b9: mov    rdi,rbx
    0x2d434bc: mov    rsi,rbp
    0x2d434bf: call   1f773c0 <GameCore::Cache::Lua::Utility::GetPlotLocation(lua_State*, GameCore::PlotCoord*, int, int, int*)@plt>
    0x2d434c4: test   al,al
    0x2d434c6: je     2d43513
    0x2d434c8: mov    esi,DWORD PTR [rsp+0xc]
    0x2d434cc: mov    rdi,rbx
    0x2d434cf: call   1e8d970 <GameCore::Lua::Utility::GetNumberOrHash(lua_State*, int)@plt>
    0x2d434d4: mov    r14d,eax
    0x2d434d7: mov    rdi,rbx
    0x2d434da: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2d434df: mov    esi,DWORD PTR [rsp+0xc]
    0x2d434e3: mov    r15d,0xffffffff
    0x2d434e9: cmp    eax,esi
    0x2d434eb: jle    2d434fb
    0x2d434ed: add    esi,0x1
    0x2d434f0: mov    rdi,rbx
    0x2d434f3: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2d434f8: mov    r15d,eax
    0x2d434fb: mov    rdi,rbx
    0x2d434fe: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2d43503: mov    esi,DWORD PTR [rsp+0xc]
    0x2d43507: add    esi,0x2
    0x2d4350a: cmp    eax,esi
    0x2d4350c: jge    2d43517
    0x2d4350e: xor    r12d,r12d
    0x2d43511: jmp    2d43522
    0x2d43513: xor    eax,eax
    0x2d43515: jmp    2d4355e
    0x2d43517: mov    rdi,rbx
    0x2d4351a: call   1e16f30 <lua_toboolean(lua_State*, int)@plt>
    0x2d4351f: mov    r12d,eax
    0x2d43522: call   1eef550 <GameCore::Map::GetInstance()@plt>
    0x2d43527: mov    rbp,rax
    0x2d4352a: call   1faa8a0 <GameCore::Map::EditInstance()@plt>
    0x2d4352f: mov    rdi,rax
    0x2d43532: call   1e198b0 <GameCore::Map::Instance::GetImprovementBuilder()@plt>
    0x2d43537: mov    r13,rax
    0x2d4353a: mov    rax,QWORD PTR [rbp+0x0]
    0x2d4353e: lea    rsi,[rsp+0x10]
    0x2d43543: mov    rdi,rbp
    0x2d43546: call   QWORD PTR [rax+0x78]
    0x2d43549: movzx  r8d,r12b
    0x2d4354d: mov    rdi,r13
    0x2d43550: mov    rsi,rax
    0x2d43553: mov    edx,r14d
    0x2d43556: mov    ecx,r15d
    0x2d43559: call   1e3fb40 <GameCore::Map::Improvement::Builder::CanHaveImprovement(GameCore::Map::Plot::Instance const*, GameCore::ImprovementTypes, GameCore::PlayerTypes, bool) const@plt>
    0x2d4355e: movzx  esi,al
    0x2d43561: mov    rdi,rbx
    0x2d43564: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2d43569: mov    eax,0x1
    0x2d4356e: add    rsp,0x18
    0x2d43572: pop    rbx
    0x2d43573: pop    r12
    0x2d43575: pop    r13
    0x2d43577: pop    r14
    0x2d43579: pop    r15
    0x2d4357b: pop    rbp
    0x2d4357c: ret
    */
    throw "TODO: reconstruct 0x2d43470";
}
// XP2 pending 0x2d43580
int32 GameCore::Lua::IWorldBuilderMapManager::lGetFeaturePlacementPlotList(lua_State * L) {
    /* XP2 assembly
    0x2d43580: push   rbp
    0x2d43581: push   r15
    0x2d43583: push   r14
    0x2d43585: push   rbx
    0x2d43586: sub    rsp,0x38
    0x2d4358a: mov    r15,rdi
    0x2d4358d: lea    rbx,[rsp+0x10]
    0x2d43592: mov    rdi,rbx
    0x2d43595: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x2d4359a: mov    rdi,r15
    0x2d4359d: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2d435a2: lea    ecx,[rax-0x2]
    0x2d435a5: lea    r8,[rsp+0x4]
    0x2d435aa: mov    edx,0x2
    0x2d435af: mov    rdi,r15
    0x2d435b2: mov    rsi,rbx
    0x2d435b5: call   1f773c0 <GameCore::Cache::Lua::Utility::GetPlotLocation(lua_State*, GameCore::PlotCoord*, int, int, int*)@plt>
    0x2d435ba: xor    r14d,r14d
    0x2d435bd: test   al,al
    0x2d435bf: je     2d436f2
    0x2d435c5: lea    rbx,[rsp+0x8]
    0x2d435ca: mov    rdi,rbx
    0x2d435cd: call   1eaecf0 <GameCore::Map::Terrain::Builder::FeatureParam::FeatureParam()@plt>
    0x2d435d2: lea    rbp,[rsp+0x2]
    0x2d435d7: mov    rdi,rbp
    0x2d435da: call   1e1fe80 <GameCore::Map::Terrain::Builder::FeatureCheckOptions::FeatureCheckOptions()@plt>
    0x2d435df: mov    esi,DWORD PTR [rsp+0x4]
    0x2d435e3: mov    rdi,r15
    0x2d435e6: mov    rdx,rbx
    0x2d435e9: mov    rcx,rbp
    0x2d435ec: call   1e7b940 <GameCore::Lua::IMapTerrainBuilder::GetFeatureParameters(lua_State*, int, GameCore::Map::Terrain::Builder::FeatureParam&, GameCore::Map::Terrain::Builder::FeatureCheckOptions&)@plt>
    0x2d435f1: test   al,al
    0x2d435f3: jne    2d4361e
    0x2d435f5: mov    esi,DWORD PTR [rsp+0x4]
    0x2d435f9: mov    rdi,r15
    0x2d435fc: call   1ef7830 <luaL_checkinteger(lua_State*, int)@plt>
    0x2d43601: mov    DWORD PTR [rsp+0x8],eax
    0x2d43605: mov    esi,DWORD PTR [rsp+0x4]
    0x2d43609: add    esi,0x1
    0x2d4360c: lea    rdx,[rsp+0x8]
    0x2d43611: lea    rcx,[rsp+0x2]
    0x2d43616: mov    rdi,r15
    0x2d43619: call   1e7b940 <GameCore::Lua::IMapTerrainBuilder::GetFeatureParameters(lua_State*, int, GameCore::Map::Terrain::Builder::FeatureParam&, GameCore::Map::Terrain::Builder::FeatureCheckOptions&)@plt>
    0x2d4361e: call   1e99ca0 <GameCore::Map::Get()@plt>
    0x2d43623: mov    rcx,QWORD PTR [rax]
    0x2d43626: lea    rsi,[rsp+0x10]
    0x2d4362b: mov    rdi,rax
    0x2d4362e: call   QWORD PTR [rcx+0x78]
    0x2d43631: mov    rbx,rax
    0x2d43634: test   rbx,rbx
    0x2d43637: je     2d436f2
    0x2d4363d: lea    rdi,[rsp+0x18]
    0x2d43642: call   1f57a50 <eastl::vector<int, eastl::allocator>::vector()@plt>
    0x2d43647: call   1e99ca0 <GameCore::Map::Get()@plt>
    0x2d4364c: mov    rdi,rax
    0x2d4364f: call   1e716b0 <GameCore::Map::Instance::GetTerrainBuilder() const@plt>
    0x2d43654: mov    rdx,QWORD PTR [rsp+0x8]
    0x2d43659: movzx  ecx,WORD PTR [rsp+0x2]
    0x2d4365e: lea    r8,[rsp+0x18]
    0x2d43663: mov    rdi,rax
    0x2d43666: mov    rsi,rbx
    0x2d43669: call   1f2c500 <GameCore::Map::Terrain::Builder::GetFeaturePlacementPlotList(GameCore::Map::Plot::Instance const*, GameCore::Map::Terrain::Builder::FeatureParam, GameCore::Map::Terrain::Builder::FeatureCheckOptions, eastl::vector<int, eastl::allocator>&) const@plt>
    0x2d4366e: lea    rdi,[rsp+0x18]
    0x2d43673: call   1ed8bc0 <eastl::vector<int, eastl::allocator>::size() const@plt>
    0x2d43678: test   eax,eax
    0x2d4367a: jle    2d436e8
    0x2d4367c: xor    edx,edx
    0x2d4367e: mov    rdi,r15
    0x2d43681: mov    esi,eax
    0x2d43683: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2d43688: lea    rbx,[rsp+0x18]
    0x2d4368d: mov    rdi,rbx
    0x2d43690: call   1ed2ec0 <eastl::vector<int, eastl::allocator>::begin()@plt>
    0x2d43695: mov    rbp,rax
    0x2d43698: mov    rdi,rbx
    0x2d4369b: call   1f22de0 <eastl::vector<int, eastl::allocator>::end()@plt>
    0x2d436a0: mov    r14,rax
    0x2d436a3: cmp    rbp,r14
    0x2d436a6: je     2d436d6
    0x2d436a8: mov    ebx,0x1
    0x2d436ad: nop    DWORD PTR [rax]
    0x2d436b0: mov    esi,DWORD PTR [rbp+0x0]
    0x2d436b3: mov    rdi,r15
    0x2d436b6: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2d436bb: mov    esi,0xfffffffe
    0x2d436c0: mov    rdi,r15
    0x2d436c3: mov    edx,ebx
    0x2d436c5: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x2d436ca: add    ebx,0x1
    0x2d436cd: add    rbp,0x4
    0x2d436d1: cmp    r14,rbp
    0x2d436d4: jne    2d436b0
    0x2d436d6: lea    rdi,[rsp+0x18]
    0x2d436db: call   1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    0x2d436e0: mov    r14d,0x1
    0x2d436e6: jmp    2d436f2
    0x2d436e8: lea    rdi,[rsp+0x18]
    0x2d436ed: call   1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    0x2d436f2: mov    eax,r14d
    0x2d436f5: add    rsp,0x38
    0x2d436f9: pop    rbx
    0x2d436fa: pop    r14
    0x2d436fc: pop    r15
    0x2d436fe: pop    rbp
    0x2d436ff: ret
    0x2d43700: jmp    2d43704
    0x2d43702: jmp    2d43704
    0x2d43704: mov    rbx,rax
    0x2d43707: lea    rdi,[rsp+0x18]
    0x2d4370c: call   1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    0x2d43711: mov    rdi,rbx
    0x2d43714: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d43580";
}
// XP2 pending 0x2d43720
int32 GameCore::Lua::IWorldBuilderMapManager::lIsImprovementPlaceable(lua_State * L) {
    /* XP2 assembly
    0x2d43720: push   rbp
    0x2d43721: push   r15
    0x2d43723: push   r14
    0x2d43725: push   r13
    0x2d43727: push   r12
    0x2d43729: push   rbx
    0x2d4372a: push   rax
    0x2d4372b: mov    r12,rdi
    0x2d4372e: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2d43733: xor    r14d,r14d
    0x2d43736: cmp    eax,0x2
    0x2d43739: jl     2d437d5
    0x2d4373f: mov    esi,0x2
    0x2d43744: mov    rdi,r12
    0x2d43747: call   1e8d970 <GameCore::Lua::Utility::GetNumberOrHash(lua_State*, int)@plt>
    0x2d4374c: mov    ebx,eax
    0x2d4374e: call   1e4bf70 <GameCore::Definitions::GetResourceDefinitions()@plt>
    0x2d43753: mov    rdi,rax
    0x2d43756: mov    esi,ebx
    0x2d43758: call   1e52a10 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>::At(unsigned int) const@plt>
    0x2d4375d: mov    r13,rax
    0x2d43760: test   r13,r13
    0x2d43763: je     2d437d5
    0x2d43765: mov    rdi,r13
    0x2d43768: call   1e57180 <GameCore::Definition::Resource::GetValidTerrains() const@plt>
    0x2d4376d: mov    rdi,rax
    0x2d43770: call   1f05d90 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain>::GetCount() const@plt>
    0x2d43775: test   eax,eax
    0x2d43777: je     2d43781
    0x2d43779: mov    r14d,0x1
    0x2d4377f: jmp    2d437d5
    0x2d43781: call   1e8c110 <GameCore::Definitions::GetResource_ValidFeatureDefinitions()@plt>
    0x2d43786: mov    r15,rax
    0x2d43789: mov    rdi,r15
    0x2d4378c: call   1e0a840 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_ValidFeature>::begin() const@plt>
    0x2d43791: mov    rbx,rax
    0x2d43794: jmp    2d437a4
    0x2d43796: cs nop WORD PTR [rax+rax*1+0x0]
    0x2d437a0: add    rbx,0x8
    0x2d437a4: mov    rdi,r15
    0x2d437a7: call   1e3b6c0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_ValidFeature>::end() const@plt>
    0x2d437ac: cmp    rbx,rax
    0x2d437af: je     2d437d5
    0x2d437b1: mov    rdi,QWORD PTR [rbx]
    0x2d437b4: call   1fb44a0 <GameCore::Definition::Resource_ValidFeature::GetResourceType() const@plt>
    0x2d437b9: mov    rbp,rax
    0x2d437bc: mov    rdi,r13
    0x2d437bf: call   1f7d910 <GameCore::Definition::Resource::GetResourceType() const@plt>
    0x2d437c4: mov    rdi,rbp
    0x2d437c7: mov    rsi,rax
    0x2d437ca: call   1fb52f0 <strcmp@plt>
    0x2d437cf: test   eax,eax
    0x2d437d1: jne    2d437a0
    0x2d437d3: jmp    2d43779
    0x2d437d5: mov    rdi,r12
    0x2d437d8: mov    esi,r14d
    0x2d437db: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2d437e0: mov    eax,0x1
    0x2d437e5: add    rsp,0x8
    0x2d437e9: pop    rbx
    0x2d437ea: pop    r12
    0x2d437ec: pop    r13
    0x2d437ee: pop    r14
    0x2d437f0: pop    r15
    0x2d437f2: pop    rbp
    0x2d437f3: ret
    */
    throw "TODO: reconstruct 0x2d43720";
}
// XP2 pending 0x2d43800
int32 GameCore::Lua::IWorldBuilderMapManager::lIsWonderTooClose(lua_State * L) {
    /* XP2 assembly
    0x2d43800: push   rbp
    0x2d43801: push   r14
    0x2d43803: push   rbx
    0x2d43804: sub    rsp,0x10
    0x2d43808: mov    rbx,rdi
    0x2d4380b: mov    esi,0x1
    0x2d43810: mov    edx,0x1
    0x2d43815: call   1e9df50 <GameCore::Lua::ScopedInstance<GameCore::Lua::IWorldBuilderMapManager, GameCore::WorldBuilder::Map::Manager>::GetInstance(lua_State*, int, bool)@plt>
    0x2d4381a: mov    rdi,rbx
    0x2d4381d: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2d43822: cmp    eax,0x3
    0x2d43825: jl     2d4389b
    0x2d43827: lea    rbp,[rsp+0x8]
    0x2d4382c: mov    rdi,rbp
    0x2d4382f: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x2d43834: lea    r8,[rsp+0x4]
    0x2d43839: mov    edx,0x2
    0x2d4383e: mov    ecx,0x1
    0x2d43843: mov    rdi,rbx
    0x2d43846: mov    rsi,rbp
    0x2d43849: call   1f773c0 <GameCore::Cache::Lua::Utility::GetPlotLocation(lua_State*, GameCore::PlotCoord*, int, int, int*)@plt>
    0x2d4384e: test   al,al
    0x2d43850: je     2d4389b
    0x2d43852: mov    esi,DWORD PTR [rsp+0x4]
    0x2d43856: mov    rdi,rbx
    0x2d43859: call   1e8d970 <GameCore::Lua::Utility::GetNumberOrHash(lua_State*, int)@plt>
    0x2d4385e: mov    r14d,eax
    0x2d43861: call   1faa8a0 <GameCore::Map::EditInstance()@plt>
    0x2d43866: mov    rcx,QWORD PTR [rax]
    0x2d43869: lea    rsi,[rsp+0x8]
    0x2d4386e: mov    rdi,rax
    0x2d43871: call   QWORD PTR [rcx+0x70]
    0x2d43874: mov    rbp,rax
    0x2d43877: test   rbp,rbp
    0x2d4387a: je     2d4389b
    0x2d4387c: call   1faa8a0 <GameCore::Map::EditInstance()@plt>
    0x2d43881: mov    rdi,rax
    0x2d43884: call   1f235f0 <GameCore::Map::Instance::GetTerrainBuilder()@plt>
    0x2d43889: mov    rdi,rax
    0x2d4388c: mov    rsi,rbp
    0x2d4388f: mov    edx,r14d
    0x2d43892: call   1ef1df0 <GameCore::Map::Terrain::Builder::NaturalWonderDistanceCheck(GameCore::Map::Plot::Instance const*, GameCore::FeatureTypes) const@plt>
    0x2d43897: xor    al,0x1
    0x2d43899: jmp    2d4389d
    0x2d4389b: xor    eax,eax
    0x2d4389d: movzx  esi,al
    0x2d438a0: mov    rdi,rbx
    0x2d438a3: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2d438a8: mov    eax,0x1
    0x2d438ad: add    rsp,0x10
    0x2d438b1: pop    rbx
    0x2d438b2: pop    r14
    0x2d438b4: pop    rbp
    0x2d438b5: ret
    */
    throw "TODO: reconstruct 0x2d43800";
}
// XP2 pending 0x2d438c0
int32 GameCore::Lua::IWorldBuilderMapManager::lGetContinentPlots(lua_State * L) {
    /* XP2 assembly
    0x2d438c0: push   rbp
    0x2d438c1: push   r15
    0x2d438c3: push   r14
    0x2d438c5: push   r13
    0x2d438c7: push   r12
    0x2d438c9: push   rbx
    0x2d438ca: sub    rsp,0x18
    0x2d438ce: mov    r15,rdi
    0x2d438d1: mov    esi,0x1
    0x2d438d6: mov    edx,0x1
    0x2d438db: call   1e9df50 <GameCore::Lua::ScopedInstance<GameCore::Lua::IWorldBuilderMapManager, GameCore::WorldBuilder::Map::Manager>::GetInstance(lua_State*, int, bool)@plt>
    0x2d438e0: mov    rdi,r15
    0x2d438e3: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2d438e8: cmp    eax,0x2
    0x2d438eb: jne    2d439c9
    0x2d438f1: mov    esi,0x2
    0x2d438f6: mov    rdi,r15
    0x2d438f9: call   1eb9780 <lua_isnumber(lua_State*, int)@plt>
    0x2d438fe: test   eax,eax
    0x2d43900: je     2d439c9
    0x2d43906: mov    esi,0x2
    0x2d4390b: mov    rdi,r15
    0x2d4390e: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2d43913: mov    r12d,eax
    0x2d43916: call   1eef550 <GameCore::Map::GetInstance()@plt>
    0x2d4391b: mov    rbp,rax
    0x2d4391e: mov    rdi,rbp
    0x2d43921: call   1f5e000 <GameCore::Map::IInstance::GetPlotCount() const@plt>
    0x2d43926: mov    r13d,eax
    0x2d43929: sar    eax,0x1f
    0x2d4392c: shr    eax,0x1e
    0x2d4392f: lea    esi,[rax+r13*1]
    0x2d43933: sar    esi,0x2
    0x2d43936: xor    ebx,ebx
    0x2d43938: xor    edx,edx
    0x2d4393a: mov    QWORD PTR [rsp+0x10],r15
    0x2d4393f: mov    rdi,r15
    0x2d43942: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2d43947: test   r13d,r13d
    0x2d4394a: jle    2d439d1
    0x2d43950: mov    r15d,0x1
    0x2d43956: mov    QWORD PTR [rsp+0x8],rbp
    0x2d4395b: nop    DWORD PTR [rax+rax*1+0x0]
    0x2d43960: mov    rax,QWORD PTR [rbp+0x0]
    0x2d43964: mov    rdi,rbp
    0x2d43967: mov    esi,ebx
    0x2d43969: call   QWORD PTR [rax+0x48]
    0x2d4396c: mov    r14,rax
    0x2d4396f: mov    rdi,r14
    0x2d43972: call   1e22400 <GameCore::Map::Plot::Instance::GetContinentType() const@plt>
    0x2d43977: cmp    eax,r12d
    0x2d4397a: jne    2d439bf
    0x2d4397c: mov    rdi,r14
    0x2d4397f: call   1fb9660 <GameCore::Map::Plot::Instance::IsWater() const@plt>
    0x2d43984: test   al,al
    0x2d43986: je     2d43994
    0x2d43988: mov    rdi,r14
    0x2d4398b: call   1fb8870 <GameCore::Map::Plot::Instance::IsLake() const@plt>
    0x2d43990: test   al,al
    0x2d43992: je     2d439bf
    0x2d43994: mov    rbp,QWORD PTR [rsp+0x10]
    0x2d43999: mov    rdi,rbp
    0x2d4399c: mov    esi,ebx
    0x2d4399e: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2d439a3: lea    r14d,[r15+0x1]
    0x2d439a7: mov    esi,0xfffffffe
    0x2d439ac: mov    rdi,rbp
    0x2d439af: mov    rbp,QWORD PTR [rsp+0x8]
    0x2d439b4: mov    edx,r15d
    0x2d439b7: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x2d439bc: mov    r15d,r14d
    0x2d439bf: add    ebx,0x1
    0x2d439c2: cmp    r13d,ebx
    0x2d439c5: jne    2d43960
    0x2d439c7: jmp    2d439d1
    0x2d439c9: mov    rdi,r15
    0x2d439cc: call   1eea980 <lua_pushnil(lua_State*)@plt>
    0x2d439d1: mov    eax,0x1
    0x2d439d6: add    rsp,0x18
    0x2d439da: pop    rbx
    0x2d439db: pop    r12
    0x2d439dd: pop    r13
    0x2d439df: pop    r14
    0x2d439e1: pop    r15
    0x2d439e3: pop    rbp
    0x2d439e4: ret
    */
    throw "TODO: reconstruct 0x2d438c0";
}
// XP2 pending 0x2d439f0
int32 GameCore::Lua::IWorldBuilderMapManager::lGetDimensionsFromTiled(lua_State * L) {
    /* XP2 assembly
    0x2d439f0: push   r15
    0x2d439f2: push   r14
    0x2d439f4: push   rbx
    0x2d439f5: sub    rsp,0x5a0
    0x2d439fc: mov    r14,rdi
    0x2d439ff: mov    esi,0x1
    0x2d43a04: mov    edx,0x1
    0x2d43a09: call   1e9df50 <GameCore::Lua::ScopedInstance<GameCore::Lua::IWorldBuilderMapManager, GameCore::WorldBuilder::Map::Manager>::GetInstance(lua_State*, int, bool)@plt>
    0x2d43a0e: lea    rdi,[rsp+0x30]
    0x2d43a13: call   1f1a130 <XML::Document::Document()@plt>
    0x2d43a18: call   1ed27a0 <GameCore::Configuration::Map::GetInstance()@plt>
    0x2d43a1d: mov    r15,rax
    0x2d43a20: lea    rdi,[rsp+0x80]
    0x2d43a28: call   1e09720 <String::Buffer<1300u, (String::Encoding)0>::Buffer()@plt>
    0x2d43a2d: lea    rdi,[rsp+0x18]
    0x2d43a32: lea    rsi,[rsp+0x80]
    0x2d43a3a: call   1e02a80 <String::Buffer<1300u, (String::Encoding)0>::GetBufferWriter()@plt>
    0x2d43a3f: lea    rdi,[rsp+0x18]
    0x2d43a44: call   1f0f770 <String::Buffer<1300u, (String::Encoding)0>::Writer::operator char*()@plt>
    0x2d43a49: mov    rbx,rax
    0x2d43a4c: lea    rdi,[rsp+0x80]
    0x2d43a54: call   1f2fb20 <String::Buffer<1300u, (String::Encoding)0>::GetBufferSize() const@plt>
    0x2d43a59: mov    rdi,r15
    0x2d43a5c: mov    rsi,rbx
    0x2d43a5f: mov    edx,eax
    0x2d43a61: call   1ead690 <GameCore::Configuration::Map::Instance::GetMapImportFilename(char*, unsigned int) const@plt>
    0x2d43a66: lea    rdi,[rsp+0x18]
    0x2d43a6b: call   1e67610 <String::Buffer<1300u, (String::Encoding)0>::Writer::~Writer()@plt>
    0x2d43a70: lea    rdi,[rsp+0x80]
    0x2d43a78: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2d43a7d: mov    DWORD PTR [rsp+0x4],0x40
    0x2d43a85: mov    DWORD PTR [rsp],0x30
    0x2d43a8c: lea    rdi,[rsp+0x30]
    0x2d43a91: mov    rsi,rax
    0x2d43a94: call   1f67700 <XML::Document::Load(char const*)@plt>
    0x2d43a99: test   al,al
    0x2d43a9b: je     2d43b27
    0x2d43aa1: lea    rdi,[rsp+0x8]
    0x2d43aa6: call   1ef2120 <XML::Element::Element()@plt>
    0x2d43aab: lea    rdi,[rsp+0x30]
    0x2d43ab0: lea    rsi,[rsp+0x8]
    0x2d43ab5: call   1e36440 <XML::Document::GetRootElement(XML::Element&) const@plt>
    0x2d43aba: lea    rdi,[rsp+0x8]
    0x2d43abf: call   1f6d5a0 <XML::Element::Valid() const@plt>
    0x2d43ac4: test   al,al
    0x2d43ac6: je     2d43b1d
    0x2d43ac8: lea    rsi,[rip+0xed394]        # 2e30e63 <typeinfo name for GameCore::Message::Slot<GameCore::AI::Tactical, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::Tactical*, void (GameCore::AI::Tactical::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1}+0xc3>
    0x2d43acf: lea    rdi,[rsp+0x8]
    0x2d43ad4: call   1e63c40 <bool XML::NVPair::NameMatches<4ul>(char const (&) [4ul]) const@plt>
    0x2d43ad9: test   al,al
    0x2d43adb: je     2d43b09
    0x2d43add: lea    rdx,[rip+0x244356]        # 2f87e3a <GameSummaryRepository_CurrentVersion+0x7ca>
    0x2d43ae4: lea    rdi,[rsp+0x8]
    0x2d43ae9: lea    rsi,[rsp+0x4]
    0x2d43aee: call   1f47a60 <bool XML::Element::GetFirstAttributeVal<int, 6ul>(int&, char const (&) [6ul]) const@plt>
    0x2d43af3: lea    rdx,[rip+0x24434a]        # 2f87e44 <GameSummaryRepository_CurrentVersion+0x7d4>
    0x2d43afa: lea    rdi,[rsp+0x8]
    0x2d43aff: mov    rsi,rsp
    0x2d43b02: call   1e256e0 <bool XML::Element::GetFirstAttributeVal<int, 7ul>(int&, char const (&) [7ul]) const@plt>
    0x2d43b07: jmp    2d43b1d
    0x2d43b09: lea    rdi,[rsp+0x8]
    0x2d43b0e: lea    rsi,[rsp+0x28]
    0x2d43b13: lea    rdx,[rsp+0x20]
    0x2d43b18: call   1eaaad0 <XML::NVPair::GetName(char const*&, unsigned long&) const@plt>
    0x2d43b1d: lea    rdi,[rsp+0x8]
    0x2d43b22: call   1f69e80 <XML::Element::~Element()@plt>
    0x2d43b27: mov    esi,DWORD PTR [rsp+0x4]
    0x2d43b2b: mov    rdi,r14
    0x2d43b2e: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2d43b33: mov    esi,DWORD PTR [rsp]
    0x2d43b36: mov    rdi,r14
    0x2d43b39: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2d43b3e: lea    rdi,[rsp+0x80]
    0x2d43b46: call   1e2abb0 <String::Base<(String::Encoding)0>::~Base()@plt>
    0x2d43b4b: lea    rdi,[rsp+0x30]
    0x2d43b50: call   1f575d0 <XML::Document::~Document()@plt>
    0x2d43b55: mov    eax,0x2
    0x2d43b5a: add    rsp,0x5a0
    0x2d43b61: pop    rbx
    0x2d43b62: pop    r14
    0x2d43b64: pop    r15
    0x2d43b66: ret
    0x2d43b67: jmp    2d43b6b
    0x2d43b69: jmp    2d43b97
    0x2d43b6b: mov    rbx,rax
    0x2d43b6e: lea    rdi,[rsp+0x8]
    0x2d43b73: call   1f69e80 <XML::Element::~Element()@plt>
    0x2d43b78: jmp    2d43b9a
    0x2d43b7a: jmp    2d43b97
    0x2d43b7c: mov    rbx,rax
    0x2d43b7f: lea    rdi,[rsp+0x18]
    0x2d43b84: call   1e67610 <String::Buffer<1300u, (String::Encoding)0>::Writer::~Writer()@plt>
    0x2d43b89: jmp    2d43b9a
    0x2d43b8b: jmp    2d43b97
    0x2d43b8d: mov    rbx,rax
    0x2d43b90: jmp    2d43ba7
    0x2d43b92: mov    rbx,rax
    0x2d43b95: jmp    2d43ba7
    0x2d43b97: mov    rbx,rax
    0x2d43b9a: lea    rdi,[rsp+0x80]
    0x2d43ba2: call   1e2abb0 <String::Base<(String::Encoding)0>::~Base()@plt>
    0x2d43ba7: lea    rdi,[rsp+0x30]
    0x2d43bac: call   1f575d0 <XML::Document::~Document()@plt>
    0x2d43bb1: mov    rdi,rbx
    0x2d43bb4: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d439f0";
}
// XP2 pending 0x2d43bc0
int32 GameCore::Lua::IWorldBuilderMapManager::lLoadPlotsFromTiled(lua_State * L) {
    /* XP2 assembly
    0x2d43bc0: push   rbp
    0x2d43bc1: push   r15
    0x2d43bc3: push   r14
    0x2d43bc5: push   r13
    0x2d43bc7: push   r12
    0x2d43bc9: push   rbx
    0x2d43bca: sub    rsp,0x40918
    0x2d43bd1: mov    esi,0x1
    0x2d43bd6: mov    edx,0x1
    0x2d43bdb: call   1e9df50 <GameCore::Lua::ScopedInstance<GameCore::Lua::IWorldBuilderMapManager, GameCore::WorldBuilder::Map::Manager>::GetInstance(lua_State*, int, bool)@plt>
    0x2d43be0: lea    rdi,[rsp+0x290]
    0x2d43be8: call   1f1a130 <XML::Document::Document()@plt>
    0x2d43bed: call   1ed27a0 <GameCore::Configuration::Map::GetInstance()@plt>
    0x2d43bf2: mov    rbx,rax
    0x2d43bf5: lea    rdi,[rsp+0x3e8]
    0x2d43bfd: call   1e09720 <String::Buffer<1300u, (String::Encoding)0>::Buffer()@plt>
    0x2d43c02: lea    rdi,[rsp+0xc0]
    0x2d43c0a: lea    rsi,[rsp+0x3e8]
    0x2d43c12: call   1e02a80 <String::Buffer<1300u, (String::Encoding)0>::GetBufferWriter()@plt>
    0x2d43c17: lea    rdi,[rsp+0xc0]
    0x2d43c1f: call   1f0f770 <String::Buffer<1300u, (String::Encoding)0>::Writer::operator char*()@plt>
    0x2d43c24: mov    rbp,rax
    0x2d43c27: lea    rdi,[rsp+0x3e8]
    0x2d43c2f: call   1f2fb20 <String::Buffer<1300u, (String::Encoding)0>::GetBufferSize() const@plt>
    0x2d43c34: mov    rdi,rbx
    0x2d43c37: mov    rsi,rbp
    0x2d43c3a: mov    edx,eax
    0x2d43c3c: call   1ead690 <GameCore::Configuration::Map::Instance::GetMapImportFilename(char*, unsigned int) const@plt>
    0x2d43c41: lea    rdi,[rsp+0xc0]
    0x2d43c49: call   1e67610 <String::Buffer<1300u, (String::Encoding)0>::Writer::~Writer()@plt>
    0x2d43c4e: lea    rdi,[rsp+0x3e8]
    0x2d43c56: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2d43c5b: mov    rbx,rax
    0x2d43c5e: call   1ec1860 <GameCore::Context::Globals::EditMap()@plt>
    0x2d43c63: mov    r12,rax
    0x2d43c66: mov    rdi,r12
    0x2d43c69: call   1e381e0 <GameCore::Map::IInstance::GetGridHeight() const@plt>
    0x2d43c6e: mov    r14d,eax
    0x2d43c71: mov    rdi,r12
    0x2d43c74: call   1f26a80 <GameCore::Map::IInstance::GetGridWidth() const@plt>
    0x2d43c79: mov    ebp,eax
    0x2d43c7b: mov    DWORD PTR [rsp+0x7c],0x1
    0x2d43c83: xorps  xmm0,xmm0
    0x2d43c86: movaps XMMWORD PTR [rsp+0x140],xmm0
    0x2d43c8e: mov    DWORD PTR [rsp+0x78],0x2
    0x2d43c96: movaps XMMWORD PTR [rsp+0x130],xmm0
    0x2d43c9e: mov    DWORD PTR [rsp+0x150],0x0
    0x2d43ca9: mov    rdi,r12
    0x2d43cac: mov    esi,r14d
    0x2d43caf: mov    edx,ebp
    0x2d43cb1: call   2d450e0 <GameCore::Lua::FillScratchMap(GameCore::Map::Instance*, int, int)>
    0x2d43cb6: lea    rdi,[rsp+0x290]
    0x2d43cbe: mov    rsi,rbx
    0x2d43cc1: call   1f67700 <XML::Document::Load(char const*)@plt>
    0x2d43cc6: test   al,al
    0x2d43cc8: je     2d43db1
    0x2d43cce: lea    rdi,[rsp+0x50]
    0x2d43cd3: call   1ef2120 <XML::Element::Element()@plt>
    0x2d43cd8: lea    rdi,[rsp+0x290]
    0x2d43ce0: lea    rsi,[rsp+0x50]
    0x2d43ce5: call   1e36440 <XML::Document::GetRootElement(XML::Element&) const@plt>
    0x2d43cea: lea    rdi,[rsp+0x50]
    0x2d43cef: call   1f6d5a0 <XML::Element::Valid() const@plt>
    0x2d43cf4: test   al,al
    0x2d43cf6: je     2d43dc3
    0x2d43cfc: lea    rsi,[rip+0xed160]        # 2e30e63 <typeinfo name for GameCore::Message::Slot<GameCore::AI::Tactical, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::Tactical*, void (GameCore::AI::Tactical::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1}+0xc3>
    0x2d43d03: lea    rdi,[rsp+0x50]
    0x2d43d08: call   1e63c40 <bool XML::NVPair::NameMatches<4ul>(char const (&) [4ul]) const@plt>
    0x2d43d0d: test   al,al
    0x2d43d0f: je     2d43dd5
    0x2d43d15: lea    rdx,[rip+0x24411a]        # 2f87e36 <GameSummaryRepository_CurrentVersion+0x7c6>
    0x2d43d1c: lea    rdi,[rsp+0x50]
    0x2d43d21: lea    rsi,[rsp+0x7c]
    0x2d43d26: call   1e38e30 <bool XML::Element::GetFirstAttributeVal<int, 10ul>(int&, char const (&) [10ul]) const@plt>
    0x2d43d2b: lea    rdx,[rip+0x24410e]        # 2f87e40 <GameSummaryRepository_CurrentVersion+0x7d0>
    0x2d43d32: lea    rdi,[rsp+0x50]
    0x2d43d37: lea    rsi,[rsp+0x78]
    0x2d43d3c: call   1f4ddb0 <bool XML::Element::GetFirstAttributeVal<int, 11ul>(int&, char const (&) [11ul]) const@plt>
    0x2d43d41: lea    rdi,[rsp+0x160]
    0x2d43d49: call   1f21730 <String::Buffer<16u, (String::Encoding)0>::Buffer()@plt>
    0x2d43d4e: lea    rdx,[rip+0x2440f6]        # 2f87e4b <GameSummaryRepository_CurrentVersion+0x7db>
    0x2d43d55: lea    rdi,[rsp+0x50]
    0x2d43d5a: lea    rsi,[rsp+0x160]
    0x2d43d62: call   1f14870 <bool XML::Element::GetFirstAttributeVal<String::Buffer<16u, (String::Encoding)0>, 12ul>(String::Buffer<16u, (String::Encoding)0>&, char const (&) [12ul]) const@plt>
    0x2d43d67: lea    rdi,[rsp+0x160]
    0x2d43d6f: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2d43d74: lea    rsi,[rip+0x2440dc]        # 2f87e57 <GameSummaryRepository_CurrentVersion+0x7e7>
    0x2d43d7b: mov    rdi,rax
    0x2d43d7e: call   1e838c0 <Platform::strcmp(char const*, char const*)@plt>
    0x2d43d83: test   eax,eax
    0x2d43d85: je     2d43e01
    0x2d43d87: lea    rdi,[rsp+0x160]
    0x2d43d8f: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2d43d94: lea    rsi,[rip+0x2440c7]        # 2f87e62 <GameSummaryRepository_CurrentVersion+0x7f2>
    0x2d43d9b: mov    rdi,rax
    0x2d43d9e: call   1e838c0 <Platform::strcmp(char const*, char const*)@plt>
    0x2d43da3: test   eax,eax
    0x2d43da5: je     2d43e01
    0x2d43da7: mov    DWORD PTR [rsp+0x68],0x0
    0x2d43daf: jmp    2d43e07
    0x2d43db1: mov    rdi,r12
    0x2d43db4: mov    esi,r14d
    0x2d43db7: mov    edx,ebp
    0x2d43db9: call   2d450e0 <GameCore::Lua::FillScratchMap(GameCore::Map::Instance*, int, int)>
    0x2d43dbe: jmp    2d44d21
    0x2d43dc3: mov    rdi,r12
    0x2d43dc6: mov    esi,r14d
    0x2d43dc9: mov    edx,ebp
    0x2d43dcb: call   2d450e0 <GameCore::Lua::FillScratchMap(GameCore::Map::Instance*, int, int)>
    0x2d43dd0: jmp    2d44d17
    0x2d43dd5: lea    rdi,[rsp+0x50]
    0x2d43dda: lea    rsi,[rsp+0x908]
    0x2d43de2: lea    rdx,[rsp+0x180]
    0x2d43dea: call   1eaaad0 <XML::NVPair::GetName(char const*&, unsigned long&) const@plt>
    0x2d43def: mov    rdi,r12
    0x2d43df2: mov    esi,r14d
    0x2d43df5: mov    edx,ebp
    0x2d43df7: call   2d450e0 <GameCore::Lua::FillScratchMap(GameCore::Map::Instance*, int, int)>
    0x2d43dfc: jmp    2d44d17
    0x2d43e01: mov    al,0x1
    0x2d43e03: mov    DWORD PTR [rsp+0x68],eax
    0x2d43e07: lea    rdi,[rsp+0xd0]
    0x2d43e0f: call   1ef2120 <XML::Element::Element()@plt>
    0x2d43e14: mov    DWORD PTR [rsp+0x4c],ebp
    0x2d43e18: lea    rdx,[rip+0x24404d]        # 2f87e6c <GameSummaryRepository_CurrentVersion+0x7fc>
    0x2d43e1f: lea    rdi,[rsp+0x50]
    0x2d43e24: lea    rsi,[rsp+0xd0]
    0x2d43e2c: call   1e3f100 <bool XML::Element::GetFirstChild<8ul>(XML::Element&, char const (&) [8ul]) const@plt>
    0x2d43e31: mov    DWORD PTR [rsp+0x24],0x0
    0x2d43e39: test   al,al
    0x2d43e3b: je     2d43eb1
    0x2d43e3d: mov    DWORD PTR [rsp+0x24],0x0
    0x2d43e45: lea    r15,[rip+0x244028]        # 2f87e74 <GameSummaryRepository_CurrentVersion+0x804>
    0x2d43e4c: lea    rbx,[rsp+0xd0]
    0x2d43e54: lea    rbp,[rsp+0xcc]
    0x2d43e5c: lea    r13,[rip+0x244009]        # 2f87e6c <GameSummaryRepository_CurrentVersion+0x7fc>
    0x2d43e63: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2d43e70: mov    rdi,rbx
    0x2d43e73: mov    rsi,rbp
    0x2d43e76: mov    rdx,r15
    0x2d43e79: call   1eaac10 <bool XML::Element::GetFirstAttributeVal<int, 9ul>(int&, char const (&) [9ul]) const@plt>
    0x2d43e7e: mov    edx,DWORD PTR [rsp+0x24]
    0x2d43e82: cmp    edx,0x9
    0x2d43e85: jg     2d43e9f
    0x2d43e87: mov    eax,DWORD PTR [rsp+0xcc]
    0x2d43e8e: movsxd rcx,edx
    0x2d43e91: add    edx,0x1
    0x2d43e94: mov    DWORD PTR [rsp+0x24],edx
    0x2d43e98: mov    DWORD PTR [rsp+rcx*4+0x130],eax
    0x2d43e9f: mov    rdi,rbx
    0x2d43ea2: mov    rsi,rbx
    0x2d43ea5: mov    rdx,r13
    0x2d43ea8: call   1ef96a0 <bool XML::Element::GetNextSibling<8ul>(XML::Element&, char const (&) [8ul]) const@plt>
    0x2d43ead: test   al,al
    0x2d43eaf: jne    2d43e70
    0x2d43eb1: lea    rdi,[rsp+0xb0]
    0x2d43eb9: call   1ef2120 <XML::Element::Element()@plt>
    0x2d43ebe: mov    DWORD PTR [rsp+0xc],0x0
    0x2d43ec6: lea    rdi,[rsp+0x2e0]
    0x2d43ece: xor    esi,esi
    0x2d43ed0: mov    edx,0x104
    0x2d43ed5: call   1f59c70 <memset@plt>
    0x2d43eda: lea    rdx,[rip+0x1abd4b]        # 2eefc2c <typeinfo name for GameCore::Game::Economic::Manager+0x10c>
    0x2d43ee1: lea    rdi,[rsp+0x50]
    0x2d43ee6: lea    rsi,[rsp+0xb0]
    0x2d43eee: call   1f31f30 <bool XML::Element::GetFirstChild<6ul>(XML::Element&, char const (&) [6ul]) const@plt>
    0x2d43ef3: mov    ecx,DWORD PTR [rsp+0x4c]
    0x2d43ef7: test   al,al
    0x2d43ef9: je     2d44ce3
    0x2d43eff: lea    eax,[r14-0x1]
    0x2d43f03: mov    DWORD PTR [rsp+0x64],eax
    0x2d43f07: movsxd rax,DWORD PTR [rsp+0x24]
    0x2d43f0c: add    rax,0x1
    0x2d43f10: mov    QWORD PTR [rsp+0xa8],rax
    0x2d43f18: xor    eax,eax
    0x2d43f1a: mov    QWORD PTR [rsp+0x28],rax
    0x2d43f1f: lea    r15,[rsp+0x180]
    0x2d43f27: lea    rbx,[rsp+0x30]
    0x2d43f2c: lea    r13,[rsp+0x908]
    0x2d43f34: lea    rbp,[rip+0x243d01]        # 2f87c3c <GameSummaryRepository_CurrentVersion+0x5cc>
    0x2d43f3b: xor    eax,eax
    0x2d43f3d: mov    QWORD PTR [rsp+0x40],rax
    0x2d43f42: xor    eax,eax
    0x2d43f44: cmp    eax,0x8
    0x2d43f47: mov    DWORD PTR [rsp+0x10],eax
    0x2d43f4b: ja     2d44399
    0x2d43f51: mov    eax,eax
    0x2d43f53: movsxd rax,DWORD PTR [rbp+rax*4+0x0]
    0x2d43f58: add    rax,rbp
    0x2d43f5b: jmp    rax
    0x2d43f5d: call   1f96d00 <GameCore::Definitions::GetTerrainDefinitions()@plt>
    0x2d43f62: mov    rbx,rax
    0x2d43f65: mov    rdi,rbx
    0x2d43f68: call   1f11820 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>::begin() const@plt>
    0x2d43f6d: mov    r15,rax
    0x2d43f70: mov    rdi,rbx
    0x2d43f73: call   1f32bd0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>::end() const@plt>
    0x2d43f78: mov    rcx,rax
    0x2d43f7b: mov    eax,0x11
    0x2d43f80: mov    QWORD PTR [rsp+0x28],rax
    0x2d43f85: mov    QWORD PTR [rsp+0x18],rcx
    0x2d43f8a: cmp    r15,rcx
    0x2d43f8d: je     2d44343
    0x2d43f93: lea    rbx,[rip+0xdb2b86]        # 3af6b20 <GameCore::Lua::aTerrains>
    0x2d43f9a: xor    r13d,r13d
    0x2d43f9d: mov    rbp,QWORD PTR [rbx]
    0x2d43fa0: mov    rdi,QWORD PTR [r15]
    0x2d43fa3: call   1f241c0 <GameCore::Definition::Terrain::GetTypeName() const@plt>
    0x2d43fa8: mov    rdi,rbp
    0x2d43fab: mov    rsi,rax
    0x2d43fae: call   1e80620 <Platform::_stricmp(char const*, char const*)@plt>
    0x2d43fb3: test   eax,eax
    0x2d43fb5: je     2d43fc7
    0x2d43fb7: add    r13,0x1
    0x2d43fbb: add    rbx,0x8
    0x2d43fbf: cmp    r13,0x10
    0x2d43fc3: jbe    2d43f9d
    0x2d43fc5: jmp    2d43fd7
    0x2d43fc7: mov    rdi,QWORD PTR [r15]
    0x2d43fca: call   1f59940 <GameCore::Definition::Terrain::GetTypeHash() const@plt>
    0x2d43fcf: mov    DWORD PTR [rsp+r13*4+0x2e0],eax
    0x2d43fd7: add    r15,0x8
    0x2d43fdb: cmp    r15,QWORD PTR [rsp+0x18]
    0x2d43fe0: jne    2d43f93
    0x2d43fe2: jmp    2d44343
    0x2d43fe7: call   1e9cba0 <GameCore::Definitions::GetFeatureDefinitions()@plt>
    0x2d43fec: mov    rbx,rax
    0x2d43fef: mov    rdi,rbx
    0x2d43ff2: call   1ecbf10 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>::begin() const@plt>
    0x2d43ff7: mov    r15,rax
    0x2d43ffa: mov    rdi,rbx
    0x2d43ffd: call   1e48860 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>::end() const@plt>
    0x2d44002: mov    rcx,rax
    0x2d44005: mov    eax,0x12
    0x2d4400a: mov    QWORD PTR [rsp+0x28],rax
    0x2d4400f: mov    QWORD PTR [rsp+0x18],rcx
    0x2d44014: cmp    r15,rcx
    0x2d44017: je     2d44343
    0x2d4401d: lea    r13,[rip+0xdb2b8c]        # 3af6bb0 <GameCore::Lua::aFeatures>
    0x2d44024: xor    ebx,ebx
    0x2d44026: mov    rbp,QWORD PTR [r13+0x0]
    0x2d4402a: mov    rdi,QWORD PTR [r15]
    0x2d4402d: call   1e5c220 <GameCore::Definition::Feature::GetTypeName() const@plt>
    0x2d44032: mov    rdi,rbp
    0x2d44035: mov    rsi,rax
    0x2d44038: call   1e80620 <Platform::_stricmp(char const*, char const*)@plt>
    0x2d4403d: test   eax,eax
    0x2d4403f: je     2d44051
    0x2d44041: add    rbx,0x1
    0x2d44045: add    r13,0x8
    0x2d44049: cmp    rbx,0x11
    0x2d4404d: jbe    2d44026
    0x2d4404f: jmp    2d44060
    0x2d44051: mov    rdi,QWORD PTR [r15]
    0x2d44054: call   1e71f50 <GameCore::Definition::Feature::GetTypeHash() const@plt>
    0x2d44059: mov    DWORD PTR [rsp+rbx*4+0x2e0],eax
    0x2d44060: add    r15,0x8
    0x2d44064: cmp    r15,QWORD PTR [rsp+0x18]
    0x2d44069: jne    2d4401d
    0x2d4406b: jmp    2d44343
    0x2d44070: call   1e4bf70 <GameCore::Definitions::GetResourceDefinitions()@plt>
    0x2d44075: mov    rbx,rax
    0x2d44078: mov    rdi,rbx
    0x2d4407b: call   1e03ba0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>::begin() const@plt>
    0x2d44080: mov    r15,rax
    0x2d44083: mov    rdi,rbx
    0x2d44086: call   1e2dd70 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>::end() const@plt>
    0x2d4408b: mov    rcx,rax
    0x2d4408e: mov    eax,0x2b
    0x2d44093: mov    QWORD PTR [rsp+0x28],rax
    0x2d44098: mov    QWORD PTR [rsp+0x18],rcx
    0x2d4409d: cmp    r15,rcx
    0x2d440a0: je     2d44343
    0x2d440a6: lea    r13,[rip+0xdb2b93]        # 3af6c40 <GameCore::Lua::aResources>
    0x2d440ad: xor    ebx,ebx
    0x2d440af: mov    rbp,QWORD PTR [r13+0x0]
    0x2d440b3: mov    rdi,QWORD PTR [r15]
    0x2d440b6: call   1eb3140 <GameCore::Definition::Resource::GetTypeName() const@plt>
    0x2d440bb: mov    rdi,rbp
    0x2d440be: mov    rsi,rax
    0x2d440c1: call   1e80620 <Platform::_stricmp(char const*, char const*)@plt>
    0x2d440c6: test   eax,eax
    0x2d440c8: je     2d440da
    0x2d440ca: add    rbx,0x1
    0x2d440ce: add    r13,0x8
    0x2d440d2: cmp    rbx,0x2a
    0x2d440d6: jbe    2d440af
    0x2d440d8: jmp    2d440e9
    0x2d440da: mov    rdi,QWORD PTR [r15]
    0x2d440dd: call   1f90ed0 <GameCore::Definition::Resource::GetCollectionIndex() const@plt>
    0x2d440e2: mov    DWORD PTR [rsp+rbx*4+0x2e0],eax
    0x2d440e9: add    r15,0x8
    0x2d440ed: cmp    r15,QWORD PTR [rsp+0x18]
    0x2d440f2: jne    2d440a6
    0x2d440f4: jmp    2d44343
    0x2d440f9: call   1ef55e0 <GameCore::Definitions::GetImprovementDefinitions()@plt>
    0x2d440fe: mov    rbx,rax
    0x2d44101: mov    rdi,rbx
    0x2d44104: call   1e7a2e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>::begin() const@plt>
    0x2d44109: mov    r15,rax
    0x2d4410c: mov    rdi,rbx
    0x2d4410f: call   1e4bc70 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>::end() const@plt>
    0x2d44114: mov    rcx,rax
    0x2d44117: mov    eax,0x17
    0x2d4411c: mov    QWORD PTR [rsp+0x28],rax
    0x2d44121: mov    QWORD PTR [rsp+0x18],rcx
    0x2d44126: cmp    r15,rcx
    0x2d44129: je     2d44343
    0x2d4412f: lea    r13,[rip+0xdb2c6a]        # 3af6da0 <GameCore::Lua::aImprovements>
    0x2d44136: xor    ebx,ebx
    0x2d44138: mov    rbp,QWORD PTR [r13+0x0]
    0x2d4413c: mov    rdi,QWORD PTR [r15]
    0x2d4413f: call   1f95a00 <GameCore::Definition::Improvement::GetTypeName() const@plt>
    0x2d44144: mov    rdi,rbp
    0x2d44147: mov    rsi,rax
    0x2d4414a: call   1e80620 <Platform::_stricmp(char const*, char const*)@plt>
    0x2d4414f: test   eax,eax
    0x2d44151: je     2d44163
    0x2d44153: add    rbx,0x1
    0x2d44157: add    r13,0x8
    0x2d4415b: cmp    rbx,0x16
    0x2d4415f: jbe    2d44138
    0x2d44161: jmp    2d44172
    0x2d44163: mov    rdi,QWORD PTR [r15]
    0x2d44166: call   1f7faa0 <GameCore::Definition::Improvement::GetCollectionIndex() const@plt>
    0x2d4416b: mov    DWORD PTR [rsp+rbx*4+0x2e0],eax
    0x2d44172: add    r15,0x8
    0x2d44176: cmp    r15,QWORD PTR [rsp+0x18]
    0x2d4417b: jne    2d4412f
    0x2d4417d: jmp    2d44343
    0x2d44182: call   1f0ff20 <GameCore::Definitions::GetContinentDefinitions()@plt>
    0x2d44187: mov    rbx,rax
    0x2d4418a: mov    rdi,rbx
    0x2d4418d: call   1f65d60 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Continent>::begin() const@plt>
    0x2d44192: mov    r15,rax
    0x2d44195: mov    rdi,rbx
    0x2d44198: call   1e35bc0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Continent>::end() const@plt>
    0x2d4419d: mov    rcx,rax
    0x2d441a0: mov    eax,0x2b
    0x2d441a5: mov    QWORD PTR [rsp+0x28],rax
    0x2d441aa: mov    QWORD PTR [rsp+0x18],rcx
    0x2d441af: cmp    r15,rcx
    0x2d441b2: je     2d44343
    0x2d441b8: lea    r13,[rip+0xdb2ca1]        # 3af6e60 <GameCore::Lua::aContinents>
    0x2d441bf: xor    ebx,ebx
    0x2d441c1: mov    rbp,QWORD PTR [r13+0x0]
    0x2d441c5: mov    rdi,QWORD PTR [r15]
    0x2d441c8: call   1ed6470 <GameCore::Definition::Continent::GetTypeName() const@plt>
    0x2d441cd: mov    rdi,rbp
    0x2d441d0: mov    rsi,rax
    0x2d441d3: call   1e80620 <Platform::_stricmp(char const*, char const*)@plt>
    0x2d441d8: test   eax,eax
    0x2d441da: je     2d441ec
    0x2d441dc: add    rbx,0x1
    0x2d441e0: add    r13,0x8
    0x2d441e4: cmp    rbx,0x2a
    0x2d441e8: jbe    2d441c1
    0x2d441ea: jmp    2d441fb
    0x2d441ec: mov    rdi,QWORD PTR [r15]
    0x2d441ef: call   1e24e70 <GameCore::Definition::Continent::GetCollectionIndex() const@plt>
    0x2d441f4: mov    DWORD PTR [rsp+rbx*4+0x2e0],eax
    0x2d441fb: add    r15,0x8
    0x2d441ff: cmp    r15,QWORD PTR [rsp+0x18]
    0x2d44204: jne    2d441b8
    0x2d44206: jmp    2d44343
    0x2d4420b: xor    esi,esi
    0x2d4420d: mov    r15,rbp
    0x2d44210: mov    rbp,r13
    0x2d44213: mov    edx,0x104
    0x2d44218: lea    rdi,[rsp+0x2e0]
    0x2d44220: call   1f59c70 <memset@plt>
    0x2d44225: mov    rbp,r15
    0x2d44228: lea    r15,[rsp+0x180]
    0x2d44230: mov    eax,0x10
    0x2d44235: jmp    2d44394
    0x2d4423a: call   1f23800 <GameCore::Definitions::GetDistrictDefinitions()@plt>
    0x2d4423f: mov    rbx,rax
    0x2d44242: mov    rdi,rbx
    0x2d44245: call   1f93850 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::begin() const@plt>
    0x2d4424a: mov    r15,rax
    0x2d4424d: mov    rdi,rbx
    0x2d44250: call   1ea9e00 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::end() const@plt>
    0x2d44255: mov    rcx,rax
    0x2d44258: mov    eax,0xd
    0x2d4425d: mov    QWORD PTR [rsp+0x28],rax
    0x2d44262: mov    QWORD PTR [rsp+0x18],rcx
    0x2d44267: cmp    r15,rcx
    0x2d4426a: je     2d44343
    0x2d44270: lea    r13,[rip+0xdb2d49]        # 3af6fc0 <GameCore::Lua::aDistricts>
    0x2d44277: xor    ebx,ebx
    0x2d44279: mov    rbp,QWORD PTR [r13+0x0]
    0x2d4427d: mov    rdi,QWORD PTR [r15]
    0x2d44280: call   1efa1c0 <GameCore::Definition::District::GetTypeName() const@plt>
    0x2d44285: mov    rdi,rbp
    0x2d44288: mov    rsi,rax
    0x2d4428b: call   1e80620 <Platform::_stricmp(char const*, char const*)@plt>
    0x2d44290: test   eax,eax
    0x2d44292: je     2d442a4
    0x2d44294: add    rbx,0x1
    0x2d44298: add    r13,0x8
    0x2d4429c: cmp    rbx,0xc
    0x2d442a0: jbe    2d44279
    0x2d442a2: jmp    2d442b3
    0x2d442a4: mov    rdi,QWORD PTR [r15]
    0x2d442a7: call   1f3df00 <GameCore::Definition::District::GetCollectionIndex() const@plt>
    0x2d442ac: mov    DWORD PTR [rsp+rbx*4+0x2e0],eax
    0x2d442b3: add    r15,0x8
    0x2d442b7: cmp    r15,QWORD PTR [rsp+0x18]
    0x2d442bc: jne    2d44270
    0x2d442be: jmp    2d44343
    0x2d442c3: call   1e7c250 <GameCore::Definitions::GetBuildingDefinitions()@plt>
    0x2d442c8: mov    rbx,rax
    0x2d442cb: mov    rdi,rbx
    0x2d442ce: call   1eceb00 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::begin() const@plt>
    0x2d442d3: mov    r15,rax
    0x2d442d6: mov    rdi,rbx
    0x2d442d9: call   1e09660 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::end() const@plt>
    0x2d442de: mov    rcx,rax
    0x2d442e1: mov    eax,0x29
    0x2d442e6: mov    QWORD PTR [rsp+0x28],rax
    0x2d442eb: mov    QWORD PTR [rsp+0x18],rcx
    0x2d442f0: cmp    r15,rcx
    0x2d442f3: je     2d44343
    0x2d442f5: lea    r13,[rip+0xdb2d34]        # 3af7030 <GameCore::Lua::aBuildings>
    0x2d442fc: xor    ebx,ebx
    0x2d442fe: mov    rbp,QWORD PTR [r13+0x0]
    0x2d44302: mov    rdi,QWORD PTR [r15]
    0x2d44305: call   1ea7cd0 <GameCore::Definition::Building::GetTypeName() const@plt>
    0x2d4430a: mov    rdi,rbp
    0x2d4430d: mov    rsi,rax
    0x2d44310: call   1e80620 <Platform::_stricmp(char const*, char const*)@plt>
    0x2d44315: test   eax,eax
    0x2d44317: je     2d44329
    0x2d44319: add    rbx,0x1
    0x2d4431d: add    r13,0x8
    0x2d44321: cmp    rbx,0x28
    0x2d44325: jbe    2d442fe
    0x2d44327: jmp    2d44338
    0x2d44329: mov    rdi,QWORD PTR [r15]
    0x2d4432c: call   1e58e50 <GameCore::Definition::Building::GetCollectionIndex() const@plt>
    0x2d44331: mov    DWORD PTR [rsp+rbx*4+0x2e0],eax
    0x2d44338: add    r15,0x8
    0x2d4433c: cmp    r15,QWORD PTR [rsp+0x18]
    0x2d44341: jne    2d442f5
    0x2d44343: lea    r15,[rsp+0x180]
    0x2d4434b: lea    rbx,[rsp+0x30]
    0x2d44350: lea    r13,[rsp+0x908]
    0x2d44358: mov    rax,r13
    0x2d4435b: lea    r13,[rip+0x2438da]        # 2f87c3c <GameSummaryRepository_CurrentVersion+0x5cc>
    0x2d44362: mov    rbp,r13
    0x2d44365: mov    r13,rax
    0x2d44368: jmp    2d44399
    0x2d4436a: xor    esi,esi
    0x2d4436c: mov    r13,r15
    0x2d4436f: mov    r15,rbp
    0x2d44372: mov    edx,0x104
    0x2d44377: lea    rdi,[rsp+0x2e0]
    0x2d4437f: call   1f59c70 <memset@plt>
    0x2d44384: mov    r15,r13
    0x2d44387: lea    r13,[rsp+0x908]
    0x2d4438f: mov    eax,0x1
    0x2d44394: mov    QWORD PTR [rsp+0x28],rax
    0x2d44399: mov    rdi,r15
    0x2d4439c: call   1f22c30 <String::Buffer<256u, (String::Encoding)0>::Buffer()@plt>
    0x2d443a1: cmp    DWORD PTR [rsp+0x10],0x0
    0x2d443a6: je     2d443c0
    0x2d443a8: lea    rdi,[rsp+0xb0]
    0x2d443b0: mov    rsi,rdi
    0x2d443b3: call   1f17590 <XML::Element::GetNextSibling(XML::Element&) const@plt>
    0x2d443b8: test   al,al
    0x2d443ba: je     2d4491b
    0x2d443c0: lea    rdi,[rsp+0xb0]
    0x2d443c8: mov    rsi,r15
    0x2d443cb: call   1e65a60 <bool XML::NVPair::GetName<256u>(String::Buffer<256u, (String::Encoding)0>&) const@plt>
    0x2d443d0: mov    rdi,r15
    0x2d443d3: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2d443d8: lea    rdi,[rip+0x1ab84d]        # 2eefc2c <typeinfo name for GameCore::Game::Economic::Manager+0x10c>
    0x2d443df: mov    rsi,rax
    0x2d443e2: call   1e80620 <Platform::_stricmp(char const*, char const*)@plt>
    0x2d443e7: test   eax,eax
    0x2d443e9: je     2d4492a
    0x2d443ef: mov    rdi,r15
    0x2d443f2: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2d443f7: lea    rdi,[rip+0x243a96]        # 2f87e94 <GameSummaryRepository_CurrentVersion+0x824>
    0x2d443fe: mov    rsi,rax
    0x2d44401: call   1e80620 <Platform::_stricmp(char const*, char const*)@plt>
    0x2d44406: test   eax,eax
    0x2d44408: jne    2d44cbc
    0x2d4440e: mov    rdi,rbx
    0x2d44411: call   1ef2120 <XML::Element::Element()@plt>
    0x2d44416: lea    rdi,[rsp+0xb0]
    0x2d4441e: mov    rsi,rbx
    0x2d44421: lea    rdx,[rip+0x243a78]        # 2f87ea0 <GameSummaryRepository_CurrentVersion+0x830>
    0x2d44428: call   1ea5960 <bool XML::Element::GetFirstChild<7ul>(XML::Element&, char const (&) [7ul]) const@plt>
    0x2d4442d: test   al,al
    0x2d4442f: je     2d44907
    0x2d44435: mov    ebp,0xffffffff
    0x2d4443a: mov    DWORD PTR [rsp+0x74],0x0
    0x2d44442: mov    DWORD PTR [rsp+0x70],0x0
    0x2d4444a: mov    DWORD PTR [rsp+0x14],0x1
    0x2d44452: mov    DWORD PTR [rsp+0x6c],0x0
    0x2d4445a: mov    rdi,rbx
    0x2d4445d: lea    rsi,[rsp+0xc]
    0x2d44462: lea    rdx,[rip+0x243a10]        # 2f87e79 <GameSummaryRepository_CurrentVersion+0x809>
    0x2d44469: call   1f15720 <bool XML::Element::GetFirstAttributeVal<int, 4ul>(int&, char const (&) [4ul]) const@plt>
    0x2d4446e: test   al,al
    0x2d44470: je     2d44849
    0x2d44476: cmp    ebp,0xffffffff
    0x2d44479: mov    eax,DWORD PTR [rsp+0x24]
    0x2d4447d: jne    2d444a4
    0x2d4447f: test   eax,eax
    0x2d44481: jle    2d444a4
    0x2d44483: mov    eax,DWORD PTR [rsp+0xc]
    0x2d44487: mov    rcx,QWORD PTR [rsp+0xa8]
    0x2d4448f: mov    ebx,DWORD PTR [rsp+rcx*4+0x128]
    0x2d44496: cmp    eax,ebx
    0x2d44498: jge    2d444a6
    0x2d4449a: add    rcx,0xffffffffffffffff
    0x2d4449e: cmp    rcx,0x1
    0x2d444a2: jg     2d4448f
    0x2d444a4: mov    ebx,ebp
    0x2d444a6: mov    rax,QWORD PTR [rsp+0x28]
    0x2d444ab: lea    eax,[rbx+rax*1]
    0x2d444ae: cmp    DWORD PTR [rsp+0xc],eax
    0x2d444b2: jl     2d444b8
    0x2d444b4: mov    DWORD PTR [rsp+0xc],ebx
    0x2d444b8: movsxd rax,DWORD PTR [rsp+0xc]
    0x2d444bd: movsxd rcx,ebx
    0x2d444c0: sub    rax,rcx
    0x2d444c3: mov    eax,DWORD PTR [rsp+rax*4+0x2e0]
    0x2d444ca: mov    QWORD PTR [rsp+0x40],rax
    0x2d444cf: lea    rdi,[rsp+0x30]
    0x2d444d4: lea    rsi,[rsp+0x74]
    0x2d444d9: lea    rdx,[rip+0x2122ea]        # 2f567ca <Serialization::CurrentVersion+0x6a>
    0x2d444e0: call   1eb7100 <bool XML::Element::GetFirstAttributeVal<int, 2ul>(int&, char const (&) [2ul]) const@plt>
    0x2d444e5: lea    rdi,[rsp+0x30]
    0x2d444ea: lea    rsi,[rsp+0x70]
    0x2d444ef: lea    rdx,[rip+0x216516]        # 2f5aa0c <typeinfo name for GameCore::Player::Diplomacy::ExpelFromTerritory(GameCore::PlayerTypes, GameCore::Player::Diplomacy::ExpelReason, GameCore::PlotCoord*)::$_1+0xf7c>
    0x2d444f6: call   1eb7100 <bool XML::Element::GetFirstAttributeVal<int, 2ul>(int&, char const (&) [2ul]) const@plt>
    0x2d444fb: cmp    DWORD PTR [rsp+0x10],0x5
    0x2d44500: jne    2d4450a
    0x2d44502: mov    DWORD PTR [rsp+0x14],0x0
    0x2d4450a: lea    r13,[rsp+0x90]
    0x2d44512: mov    rdi,r13
    0x2d44515: call   1ef2120 <XML::Element::Element()@plt>
    0x2d4451a: lea    rdi,[rsp+0x30]
    0x2d4451f: mov    rsi,r13
    0x2d44522: lea    rdx,[rip+0x24397e]        # 2f87ea7 <GameSummaryRepository_CurrentVersion+0x837>
    0x2d44529: call   1e63ac0 <bool XML::Element::GetFirstChild<11ul>(XML::Element&, char const (&) [11ul]) const@plt>
    0x2d4452e: test   al,al
    0x2d44530: lea    rbp,[rsp+0x80]
    0x2d44538: lea    r13,[rsp+0x908]
    0x2d44540: je     2d44855
    0x2d44546: mov    rdi,rbp
    0x2d44549: call   1ef2120 <XML::Element::Element()@plt>
    0x2d4454e: lea    rdi,[rsp+0x90]
    0x2d44556: mov    rsi,rbp
    0x2d44559: lea    rdx,[rip+0x243952]        # 2f87eb2 <GameSummaryRepository_CurrentVersion+0x842>
    0x2d44560: call   1f047c0 <bool XML::Element::GetFirstChild<9ul>(XML::Element&, char const (&) [9ul]) const@plt>
    0x2d44565: test   al,al
    0x2d44567: je     2d4484d
    0x2d4456d: mov    rdi,r13
    0x2d44570: call   1f22c30 <String::Buffer<256u, (String::Encoding)0>::Buffer()@plt>
    0x2d44575: mov    rdi,rbp
    0x2d44578: mov    rsi,r13
    0x2d4457b: lea    rdx,[rip+0x1bf8e4]        # 2f03e66 <typeinfo name for GameCore::AI::BehaviorTree::BehaviorTreeControlCallbacks+0x116>
    0x2d44582: call   1f06f80 <bool XML::Element::GetFirstAttributeVal<String::Buffer<256u, (String::Encoding)0>, 5ul>(String::Buffer<256u, (String::Encoding)0>&, char const (&) [5ul]) const@plt>
    0x2d44587: mov    rdi,r13
    0x2d4458a: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2d4458f: mov    rdi,rax
    0x2d44592: lea    rsi,[rip+0x243922]        # 2f87ebb <GameSummaryRepository_CurrentVersion+0x84b>
    0x2d44599: call   1e80620 <Platform::_stricmp(char const*, char const*)@plt>
    0x2d4459e: test   eax,eax
    0x2d445a0: je     2d4464c
    0x2d445a6: mov    rdi,r13
    0x2d445a9: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2d445ae: mov    rdi,rax
    0x2d445b1: lea    rsi,[rip+0x24390a]        # 2f87ec2 <GameSummaryRepository_CurrentVersion+0x852>
    0x2d445b8: call   1e80620 <Platform::_stricmp(char const*, char const*)@plt>
    0x2d445bd: test   eax,eax
    0x2d445bf: je     2d44665
    0x2d445c5: mov    rdi,r13
    0x2d445c8: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2d445cd: mov    rdi,rax
    0x2d445d0: lea    rsi,[rip+0x2438fb]        # 2f87ed2 <GameSummaryRepository_CurrentVersion+0x862>
    0x2d445d7: call   1e80620 <Platform::_stricmp(char const*, char const*)@plt>
    0x2d445dc: test   eax,eax
    0x2d445de: jne    2d447d3
    0x2d445e4: lea    rbp,[rsp+0xe0]
    0x2d445ec: mov    rdi,rbp
    0x2d445ef: call   1f21730 <String::Buffer<16u, (String::Encoding)0>::Buffer()@plt>
    0x2d445f4: lea    rdi,[rsp+0x80]
    0x2d445fc: mov    rsi,rbp
    0x2d445ff: lea    rdx,[rip+0xbd371]        # 2e01977 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::Manager, GameCore::AI::BehaviorTree::Manager, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::BehaviorTree::Manager&, void (GameCore::AI::BehaviorTree::Manager::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1}+0x147>
    0x2d44606: call   1e28920 <bool XML::Element::GetFirstAttributeVal<String::Buffer<16u, (String::Encoding)0>, 6ul>(String::Buffer<16u, (String::Encoding)0>&, char const (&) [6ul]) const@plt>
    0x2d4460b: lea    rdi,[rsp+0xe0]
    0x2d44613: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2d44618: mov    rdi,rax
    0x2d4461b: lea    rsi,[rip+0x158918]        # 2e9cf3a <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x780a>
    0x2d44622: call   1e80620 <Platform::_stricmp(char const*, char const*)@plt>
    0x2d44627: xor    ecx,ecx
    0x2d44629: test   eax,eax
    0x2d4462b: sete   cl
    0x2d4462e: mov    DWORD PTR [rsp+0x14],ecx
    0x2d44632: lea    rdi,[rsp+0xe0]
    0x2d4463a: call   1e2abb0 <String::Base<(String::Encoding)0>::~Base()@plt>
    0x2d4463f: lea    rbp,[rsp+0x80]
    0x2d44647: jmp    2d447d3
    0x2d4464c: mov    rdi,rbp
    0x2d4464f: lea    rsi,[rsp+0x14]
    0x2d44654: lea    rdx,[rip+0xbd31c]        # 2e01977 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::Manager, GameCore::AI::BehaviorTree::Manager, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::BehaviorTree::Manager&, void (GameCore::AI::BehaviorTree::Manager::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1}+0x147>
    0x2d4465b: call   1f47a60 <bool XML::Element::GetFirstAttributeVal<int, 6ul>(int&, char const (&) [6ul]) const@plt>
    0x2d44660: jmp    2d447d3
    0x2d44665: lea    rbp,[rsp+0xe0]
    0x2d4466d: mov    rdi,rbp
    0x2d44670: call   1f4eed0 <String::Buffer<64u, (String::Encoding)0>::Buffer()@plt>
    0x2d44675: lea    rdi,[rsp+0x80]
    0x2d4467d: mov    rsi,rbp
    0x2d44680: lea    rdx,[rip+0xbd2f0]        # 2e01977 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::Manager, GameCore::AI::BehaviorTree::Manager, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::BehaviorTree::Manager&, void (GameCore::AI::BehaviorTree::Manager::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1}+0x147>
    0x2d44687: call   1e7cf00 <bool XML::Element::GetFirstAttributeVal<String::Buffer<64u, (String::Encoding)0>, 6ul>(String::Buffer<64u, (String::Encoding)0>&, char const (&) [6ul]) const@plt>
    0x2d4468c: mov    DWORD PTR [rsp+0x14],0x0
    0x2d44694: lea    rdi,[rsp+0xe0]
    0x2d4469c: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2d446a1: mov    rdi,rax
    0x2d446a4: lea    rsi,[rip+0x243a36]        # 2f880e1 <GameSummaryRepository_CurrentVersion+0xa71>
    0x2d446ab: call   1e80620 <Platform::_stricmp(char const*, char const*)@plt>
    0x2d446b0: test   eax,eax
    0x2d446b2: je     2d44795
    0x2d446b8: lea    rdi,[rsp+0xe0]
    0x2d446c0: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2d446c5: mov    rdi,rax
    0x2d446c8: lea    rsi,[rip+0x1e37c3]        # 2f27e92 <GameCore::Configuration::Game::CurrentVersion+0x25b6>
    0x2d446cf: call   1e80620 <Platform::_stricmp(char const*, char const*)@plt>
    0x2d446d4: test   eax,eax
    0x2d446d6: je     2d4479f
    0x2d446dc: lea    rdi,[rsp+0xe0]
    0x2d446e4: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2d446e9: mov    rdi,rax
    0x2d446ec: lea    rsi,[rip+0x23825e]        # 2f7c951 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x10e1>
    0x2d446f3: call   1e80620 <Platform::_stricmp(char const*, char const*)@plt>
    0x2d446f8: test   eax,eax
    0x2d446fa: je     2d447a9
    0x2d44700: lea    rdi,[rsp+0xe0]
    0x2d44708: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2d4470d: mov    rdi,rax
    0x2d44710: lea    rsi,[rip+0x2437b5]        # 2f87ecc <GameSummaryRepository_CurrentVersion+0x85c>
    0x2d44717: call   1e80620 <Platform::_stricmp(char const*, char const*)@plt>
    0x2d4471c: test   eax,eax
    0x2d4471e: je     2d447b3
    0x2d44724: lea    rdi,[rsp+0xe0]
    0x2d4472c: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2d44731: mov    rdi,rax
    0x2d44734: lea    rsi,[rip+0x1db75a]        # 2f1fe95 <typeinfo name for std::__1::__function::__base<void (GameCore::Player::Instance const&, GameCore::City::Instance*, GameCore::Map::Plot::Instance*)>+0x1b5>
    0x2d4473b: call   1e80620 <Platform::_stricmp(char const*, char const*)@plt>
    0x2d44740: test   eax,eax
    0x2d44742: je     2d44821
    0x2d44748: lea    rbp,[rsp+0xe0]
    0x2d44750: mov    rdi,rbp
    0x2d44753: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2d44758: lea    r15,[rsp+0x180]
    0x2d44760: lea    r13,[rsp+0x908]
    0x2d44768: lea    rbp,[rsp+0x80]
    0x2d44770: mov    rdi,rax
    0x2d44773: lea    rsi,[rip+0x243755]        # 2f87ecf <GameSummaryRepository_CurrentVersion+0x85f>
    0x2d4477a: call   1e80620 <Platform::_stricmp(char const*, char const*)@plt>
    0x2d4477f: test   eax,eax
    0x2d44781: lea    rcx,[rsp+0xe0]
    0x2d44789: jne    2d447cb
    0x2d4478b: mov    DWORD PTR [rsp+0x14],0x5
    0x2d44793: jmp    2d447cb
    0x2d44795: mov    DWORD PTR [rsp+0x14],0x0
    0x2d4479d: jmp    2d447bb
    0x2d4479f: mov    DWORD PTR [rsp+0x14],0x1
    0x2d447a7: jmp    2d447bb
    0x2d447a9: mov    DWORD PTR [rsp+0x14],0x2
    0x2d447b1: jmp    2d447bb
    0x2d447b3: mov    DWORD PTR [rsp+0x14],0x3
    0x2d447bb: lea    rcx,[rsp+0xe0]
    0x2d447c3: lea    rbp,[rsp+0x80]
    0x2d447cb: mov    rdi,rcx
    0x2d447ce: call   1e2abb0 <String::Base<(String::Encoding)0>::~Base()@plt>
    0x2d447d3: mov    rdi,r13
    0x2d447d6: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2d447db: mov    rdi,rax
    0x2d447de: lea    rsi,[rip+0x20d4b1]        # 2f51c96 <typeinfo name for CoreComponentContainer<GameCore::Game::Component::IInstance>+0x6d6>
    0x2d447e5: call   1e80620 <Platform::_stricmp(char const*, char const*)@plt>
    0x2d447ea: test   eax,eax
    0x2d447ec: jne    2d44802
    0x2d447ee: mov    rdi,rbp
    0x2d447f1: lea    rsi,[rsp+0x6c]
    0x2d447f6: lea    rdx,[rip+0xbd17a]        # 2e01977 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::Manager, GameCore::AI::BehaviorTree::Manager, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::BehaviorTree::Manager&, void (GameCore::AI::BehaviorTree::Manager::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1}+0x147>
    0x2d447fd: call   1f47a60 <bool XML::Element::GetFirstAttributeVal<int, 6ul>(int&, char const (&) [6ul]) const@plt>
    0x2d44802: mov    rdi,r13
    0x2d44805: call   1e2abb0 <String::Base<(String::Encoding)0>::~Base()@plt>
    0x2d4480a: mov    rdi,rbp
    0x2d4480d: mov    rsi,rbp
    0x2d44810: lea    rdx,[rip+0x24369b]        # 2f87eb2 <GameSummaryRepository_CurrentVersion+0x842>
    0x2d44817: call   1ef72f0 <bool XML::Element::GetNextSibling<9ul>(XML::Element&, char const (&) [9ul]) const@plt>
    0x2d4481c: jmp    2d44565
    0x2d44821: mov    DWORD PTR [rsp+0x14],0x4
    0x2d44829: lea    r15,[rsp+0x180]
    0x2d44831: lea    rbp,[rsp+0xe0]
    0x2d44839: mov    rcx,rbp
    0x2d4483c: lea    r13,[rsp+0x908]
    0x2d44844: jmp    2d447c3
    0x2d44849: mov    ebx,ebp
    0x2d4484b: jmp    2d44862
    0x2d4484d: mov    rdi,rbp
    0x2d44850: call   1f69e80 <XML::Element::~Element()@plt>
    0x2d44855: lea    rdi,[rsp+0x90]
    0x2d4485d: call   1f69e80 <XML::Element::~Element()@plt>
    0x2d44862: mov    rax,QWORD PTR [r12]
    0x2d44866: mov    rbp,QWORD PTR [rax+0x60]
    0x2d4486a: mov    eax,DWORD PTR [rsp+0x74]
    0x2d4486e: cdq
    0x2d4486f: idiv   DWORD PTR [rsp+0x7c]
    0x2d44873: mov    ecx,eax
    0x2d44875: mov    eax,DWORD PTR [rsp+0x70]
    0x2d44879: mov    edx,DWORD PTR [rsp+0x78]
    0x2d4487d: mov    esi,edx
    0x2d4487f: shr    esi,0x1f
    0x2d44882: add    esi,edx
    0x2d44884: sar    esi,1
    0x2d44886: cdq
    0x2d44887: idiv   esi
    0x2d44889: cmp    BYTE PTR [rsp+0x68],0x0
    0x2d4488e: je     2d4489b
    0x2d44890: mov    rdi,r12
    0x2d44893: mov    esi,ecx
    0x2d44895: mov    edx,eax
    0x2d44897: call   rbp
    0x2d44899: jmp    2d448a7
    0x2d4489b: mov    edx,r14d
    0x2d4489e: sub    edx,eax
    0x2d448a0: mov    rdi,r12
    0x2d448a3: mov    esi,ecx
    0x2d448a5: call   rbp
    0x2d448a7: mov    edx,DWORD PTR [rsp+0x10]
    0x2d448ab: mov    ecx,DWORD PTR [rsp+0xc]
    0x2d448af: sub    ecx,ebx
    0x2d448b1: cmp    edx,0x5
    0x2d448b4: mov    rdx,QWORD PTR [rsp+0x40]
    0x2d448b9: cmove  edx,ecx
    0x2d448bc: mov    QWORD PTR [rsp+0x40],rdx
    0x2d448c1: test   rax,rax
    0x2d448c4: je     2d448e4
    0x2d448c6: mov    r8d,DWORD PTR [rsp+0x14]
    0x2d448cb: mov    r9d,DWORD PTR [rsp+0x6c]
    0x2d448d0: mov    rdi,r12
    0x2d448d3: mov    rsi,rax
    0x2d448d6: mov    edx,DWORD PTR [rsp+0x10]
    0x2d448da: mov    rcx,QWORD PTR [rsp+0x40]
    0x2d448df: call   2d451d0 <GameCore::Lua::PlaceTileOnPlot(GameCore::Map::Instance*, GameCore::Map::Plot::Instance*, int, int, int, int, int)>
    0x2d448e4: lea    rdi,[rsp+0x30]
    0x2d448e9: mov    rsi,rdi
    0x2d448ec: lea    rdx,[rip+0x2435ad]        # 2f87ea0 <GameSummaryRepository_CurrentVersion+0x830>
    0x2d448f3: call   1e1c210 <bool XML::Element::GetNextSibling<7ul>(XML::Element&, char const (&) [7ul]) const@plt>
    0x2d448f8: mov    ebp,ebx
    0x2d448fa: test   al,al
    0x2d448fc: lea    rbx,[rsp+0x30]
    0x2d44901: jne    2d4443a
    0x2d44907: mov    rdi,rbx
    0x2d4490a: call   1f69e80 <XML::Element::~Element()@plt>
    0x2d4490f: lea    rbp,[rip+0x243326]        # 2f87c3c <GameSummaryRepository_CurrentVersion+0x5cc>
    0x2d44916: jmp    2d44cbc
    0x2d4491b: mov    DWORD PTR [rsp+0x10],0x8
    0x2d44923: xor    ebx,ebx
    0x2d44925: jmp    2d44cc3
    0x2d4492a: mov    rdi,rbx
    0x2d4492d: call   1ef2120 <XML::Element::Element()@plt>
    0x2d44932: lea    rdi,[rsp+0xb0]
    0x2d4493a: mov    rsi,rbx
    0x2d4493d: lea    rdx,[rip+0x243539]        # 2f87e7d <GameSummaryRepository_CurrentVersion+0x80d>
    0x2d44944: call   1e9fb80 <bool XML::Element::GetFirstChild<5ul>(XML::Element&, char const (&) [5ul]) const@plt>
    0x2d44949: test   al,al
    0x2d4494b: je     2d44cb4
    0x2d44951: lea    r13,[rsp+0xe0]
    0x2d44959: mov    rdi,r13
    0x2d4495c: call   1e025a0 <String::Buffer<32u, (String::Encoding)0>::Buffer()@plt>
    0x2d44961: mov    rdi,rbx
    0x2d44964: mov    rsi,r13
    0x2d44967: lea    rdx,[rip+0x243514]        # 2f87e82 <GameSummaryRepository_CurrentVersion+0x812>
    0x2d4496e: call   1e85430 <bool XML::Element::GetFirstAttributeVal<String::Buffer<32u, (String::Encoding)0>, 9ul>(String::Buffer<32u, (String::Encoding)0>&, char const (&) [9ul]) const@plt>
    0x2d44973: lea    rdi,[rsp+0xe0]
    0x2d4497b: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2d44980: mov    edx,0x3
    0x2d44985: mov    rdi,rax
    0x2d44988: lea    rsi,[rip+0x2434fc]        # 2f87e8b <GameSummaryRepository_CurrentVersion+0x81b>
    0x2d4498f: call   1ebe980 <Platform::strncmp(char const*, char const*, unsigned long)@plt>
    0x2d44994: test   eax,eax
    0x2d44996: je     2d44af2
    0x2d4499c: lea    rbp,[rsp+0x908]
    0x2d449a4: mov    rdi,rbp
    0x2d449a7: call   1ef2120 <XML::Element::Element()@plt>
    0x2d449ac: mov    rdi,rbx
    0x2d449af: mov    r13,rbp
    0x2d449b2: mov    rsi,rbp
    0x2d449b5: lea    rdx,[rip+0x2434d3]        # 2f87e8f <GameSummaryRepository_CurrentVersion+0x81f>
    0x2d449bc: call   1e9fb80 <bool XML::Element::GetFirstChild<5ul>(XML::Element&, char const (&) [5ul]) const@plt>
    0x2d449c1: test   al,al
    0x2d449c3: je     2d44ad1
    0x2d449c9: xor    r15d,r15d
    0x2d449cc: mov    ebp,0xffffffff
    0x2d449d1: mov    rdi,r13
    0x2d449d4: lea    rsi,[rsp+0xc]
    0x2d449d9: lea    rdx,[rip+0x243499]        # 2f87e79 <GameSummaryRepository_CurrentVersion+0x809>
    0x2d449e0: call   1f15720 <bool XML::Element::GetFirstAttributeVal<int, 4ul>(int&, char const (&) [4ul]) const@plt>
    0x2d449e5: test   al,al
    0x2d449e7: je     2d44a94
    0x2d449ed: cmp    ebp,0xffffffff
    0x2d449f0: mov    eax,DWORD PTR [rsp+0x24]
    0x2d449f4: jne    2d44a1b
    0x2d449f6: test   eax,eax
    0x2d449f8: jle    2d44a1b
    0x2d449fa: mov    eax,DWORD PTR [rsp+0xc]
    0x2d449fe: mov    rcx,QWORD PTR [rsp+0xa8]
    0x2d44a06: mov    ebx,DWORD PTR [rsp+rcx*4+0x128]
    0x2d44a0d: cmp    eax,ebx
    0x2d44a0f: jge    2d44a1d
    0x2d44a11: add    rcx,0xffffffffffffffff
    0x2d44a15: cmp    rcx,0x1
    0x2d44a19: jg     2d44a06
    0x2d44a1b: mov    ebx,ebp
    0x2d44a1d: mov    rax,QWORD PTR [rsp+0x28]
    0x2d44a22: lea    eax,[rbx+rax*1]
    0x2d44a25: cmp    DWORD PTR [rsp+0xc],eax
    0x2d44a29: jl     2d44a2f
    0x2d44a2b: mov    DWORD PTR [rsp+0xc],ebx
    0x2d44a2f: movsxd rax,DWORD PTR [rsp+0xc]
    0x2d44a34: movsxd rcx,ebx
    0x2d44a37: sub    rax,rcx
    0x2d44a3a: mov    eax,DWORD PTR [rsp+rax*4+0x2e0]
    0x2d44a41: mov    QWORD PTR [rsp+0x40],rax
    0x2d44a46: mov    eax,r15d
    0x2d44a49: cdq
    0x2d44a4a: mov    ecx,DWORD PTR [rsp+0x4c]
    0x2d44a4e: idiv   ecx
    0x2d44a50: mov    esi,DWORD PTR [rsp+0x64]
    0x2d44a54: sub    esi,eax
    0x2d44a56: imul   esi,ecx
    0x2d44a59: add    esi,edx
    0x2d44a5b: mov    rax,QWORD PTR [r12]
    0x2d44a5f: mov    rdi,r12
    0x2d44a62: call   QWORD PTR [rax+0x40]
    0x2d44a65: test   rax,rax
    0x2d44a68: je     2d44ab1
    0x2d44a6a: mov    edx,DWORD PTR [rsp+0x10]
    0x2d44a6e: cmp    edx,0x5
    0x2d44a71: jne    2d44a98
    0x2d44a73: mov    ecx,DWORD PTR [rsp+0xc]
    0x2d44a77: sub    ecx,ebx
    0x2d44a79: xor    r8d,r8d
    0x2d44a7c: xor    r9d,r9d
    0x2d44a7f: mov    rdi,r12
    0x2d44a82: mov    rsi,rax
    0x2d44a85: mov    rax,rcx
    0x2d44a88: mov    QWORD PTR [rsp+0x40],rax
    0x2d44a8d: call   2d451d0 <GameCore::Lua::PlaceTileOnPlot(GameCore::Map::Instance*, GameCore::Map::Plot::Instance*, int, int, int, int, int)>
    0x2d44a92: jmp    2d44ab1
    0x2d44a94: mov    ebx,ebp
    0x2d44a96: jmp    2d44ab1
    0x2d44a98: mov    r8d,0x64
    0x2d44a9e: xor    r9d,r9d
    0x2d44aa1: mov    rdi,r12
    0x2d44aa4: mov    rsi,rax
    0x2d44aa7: mov    rcx,QWORD PTR [rsp+0x40]
    0x2d44aac: call   2d451d0 <GameCore::Lua::PlaceTileOnPlot(GameCore::Map::Instance*, GameCore::Map::Plot::Instance*, int, int, int, int, int)>
    0x2d44ab1: mov    rdi,r13
    0x2d44ab4: mov    rsi,r13
    0x2d44ab7: lea    rdx,[rip+0x2433d1]        # 2f87e8f <GameSummaryRepository_CurrentVersion+0x81f>
    0x2d44abe: call   1ea8140 <bool XML::Element::GetNextSibling<5ul>(XML::Element&, char const (&) [5ul]) const@plt>
    0x2d44ac3: add    r15d,0x1
    0x2d44ac7: mov    ebp,ebx
    0x2d44ac9: test   al,al
    0x2d44acb: jne    2d449d1
    0x2d44ad1: mov    rdi,r13
    0x2d44ad4: call   1f69e80 <XML::Element::~Element()@plt>
    0x2d44ad9: lea    r15,[rsp+0x180]
    0x2d44ae1: lea    rbx,[rsp+0x30]
    0x2d44ae6: lea    rbp,[rip+0x24314f]        # 2f87c3c <GameSummaryRepository_CurrentVersion+0x5cc>
    0x2d44aed: jmp    2d44ca7
    0x2d44af2: lea    rbp,[rsp+0x908]
    0x2d44afa: mov    rdi,rbp
    0x2d44afd: call   1f86480 <String::Buffer<262144u, (String::Encoding)0>::Buffer()@plt>
    0x2d44b02: mov    rdi,rbx
    0x2d44b05: mov    rsi,rbp
    0x2d44b08: call   1e18c80 <bool XML::NVPair::GetVal<262144u>(String::Buffer<262144u, (String::Encoding)0>&) const@plt>
    0x2d44b0d: lea    r13,[rip+0x243128]        # 2f87c3c <GameSummaryRepository_CurrentVersion+0x5cc>
    0x2d44b14: mov    rbp,r13
    0x2d44b17: test   al,al
    0x2d44b19: je     2d44c97
    0x2d44b1f: lea    r13,[rsp+0x908]
    0x2d44b27: mov    rdi,r13
    0x2d44b2a: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2d44b2f: mov    r15,rax
    0x2d44b32: mov    rdi,r15
    0x2d44b35: call   1eb9150 <strlen@plt>
    0x2d44b3a: mov    QWORD PTR [rsp+0x18],rax
    0x2d44b3f: test   rax,rax
    0x2d44b42: je     2d44c88
    0x2d44b48: mov    esi,0xffffffff
    0x2d44b4d: xor    ebx,ebx
    0x2d44b4f: mov    DWORD PTR [rsp+0x60],0x0
    0x2d44b57: lea    rdi,[rsp+0x90]
    0x2d44b5f: add    rbx,0x1
    0x2d44b63: mov    rcx,rdi
    0x2d44b66: jmp    2d44b72
    0x2d44b68: mov    BYTE PTR [rcx],al
    0x2d44b6a: add    rbx,0x1
    0x2d44b6e: add    rcx,0x1
    0x2d44b72: movzx  eax,BYTE PTR [r15+rbx*1-0x1]
    0x2d44b78: test   al,al
    0x2d44b7a: je     2d44b80
    0x2d44b7c: cmp    al,0x2c
    0x2d44b7e: jne    2d44b68
    0x2d44b80: mov    BYTE PTR [rcx],0x0
    0x2d44b83: cmp    BYTE PTR [rsp+0x90],0x0
    0x2d44b8b: je     2d44c7d
    0x2d44b91: mov    ebp,esi
    0x2d44b93: xor    esi,esi
    0x2d44b95: mov    edx,0xa
    0x2d44b9a: call   1f3d7d0 <Platform::strtol(char const*, char**, int)@plt>
    0x2d44b9f: mov    DWORD PTR [rsp+0xc],eax
    0x2d44ba3: test   eax,eax
    0x2d44ba5: mov    edx,DWORD PTR [rsp+0x24]
    0x2d44ba9: mov    esi,ebp
    0x2d44bab: jle    2d44c65
    0x2d44bb1: cmp    esi,0xffffffff
    0x2d44bb4: jne    2d44bd7
    0x2d44bb6: mov    rcx,QWORD PTR [rsp+0xa8]
    0x2d44bbe: test   edx,edx
    0x2d44bc0: jle    2d44bd7
    0x2d44bc2: mov    ebp,DWORD PTR [rsp+rcx*4+0x128]
    0x2d44bc9: cmp    ebp,eax
    0x2d44bcb: jle    2d44bd9
    0x2d44bcd: add    rcx,0xffffffffffffffff
    0x2d44bd1: cmp    rcx,0x2
    0x2d44bd5: jge    2d44bc2
    0x2d44bd7: mov    ebp,esi
    0x2d44bd9: mov    rcx,QWORD PTR [rsp+0x28]
    0x2d44bde: lea    ecx,[rcx+rbp*1]
    0x2d44be1: cmp    ecx,eax
    0x2d44be3: jg     2d44be9
    0x2d44be5: mov    DWORD PTR [rsp+0xc],ebp
    0x2d44be9: movsxd rcx,DWORD PTR [rsp+0xc]
    0x2d44bee: movsxd rax,ebp
    0x2d44bf1: sub    rcx,rax
    0x2d44bf4: mov    QWORD PTR [rsp+0x40],rcx
    0x2d44bf9: mov    eax,DWORD PTR [rsp+0x60]
    0x2d44bfd: cdq
    0x2d44bfe: mov    ecx,DWORD PTR [rsp+0x4c]
    0x2d44c02: idiv   ecx
    0x2d44c04: mov    esi,DWORD PTR [rsp+0x64]
    0x2d44c08: sub    esi,eax
    0x2d44c0a: imul   esi,ecx
    0x2d44c0d: add    esi,edx
    0x2d44c0f: cmp    DWORD PTR [rsp+0x10],0x5
    0x2d44c14: je     2d44c27
    0x2d44c16: mov    rax,QWORD PTR [rsp+0x40]
    0x2d44c1b: mov    eax,DWORD PTR [rsp+rax*4+0x2e0]
    0x2d44c22: mov    QWORD PTR [rsp+0x40],rax
    0x2d44c27: mov    rax,QWORD PTR [r12]
    0x2d44c2b: mov    rdi,r12
    0x2d44c2e: call   QWORD PTR [rax+0x40]
    0x2d44c31: lea    rdi,[rsp+0x90]
    0x2d44c39: test   rax,rax
    0x2d44c3c: je     2d44c6f
    0x2d44c3e: mov    r8d,0x64
    0x2d44c44: xor    r9d,r9d
    0x2d44c47: mov    rdi,r12
    0x2d44c4a: mov    rsi,rax
    0x2d44c4d: mov    edx,DWORD PTR [rsp+0x10]
    0x2d44c51: mov    rcx,QWORD PTR [rsp+0x40]
    0x2d44c56: call   2d451d0 <GameCore::Lua::PlaceTileOnPlot(GameCore::Map::Instance*, GameCore::Map::Plot::Instance*, int, int, int, int, int)>
    0x2d44c5b: lea    rdi,[rsp+0x90]
    0x2d44c63: jmp    2d44c6f
    0x2d44c65: mov    ebp,esi
    0x2d44c67: lea    rdi,[rsp+0x90]
    0x2d44c6f: add    DWORD PTR [rsp+0x60],0x1
    0x2d44c74: mov    esi,ebp
    0x2d44c76: lea    rbp,[rip+0x242fbf]        # 2f87c3c <GameSummaryRepository_CurrentVersion+0x5cc>
    0x2d44c7d: cmp    rbx,QWORD PTR [rsp+0x18]
    0x2d44c82: jb     2d44b5f
    0x2d44c88: lea    r15,[rsp+0x180]
    0x2d44c90: lea    rbx,[rsp+0x30]
    0x2d44c95: jmp    2d44c9f
    0x2d44c97: lea    r13,[rsp+0x908]
    0x2d44c9f: mov    rdi,r13
    0x2d44ca2: call   1e2abb0 <String::Base<(String::Encoding)0>::~Base()@plt>
    0x2d44ca7: lea    rdi,[rsp+0xe0]
    0x2d44caf: call   1e2abb0 <String::Base<(String::Encoding)0>::~Base()@plt>
    0x2d44cb4: mov    rdi,rbx
    0x2d44cb7: call   1f69e80 <XML::Element::~Element()@plt>
    0x2d44cbc: add    DWORD PTR [rsp+0x10],0x1
    0x2d44cc1: mov    bl,0x1
    0x2d44cc3: mov    rdi,r15
    0x2d44cc6: call   1e2abb0 <String::Base<(String::Encoding)0>::~Base()@plt>
    0x2d44ccb: test   bl,bl
    0x2d44ccd: lea    rbx,[rsp+0x30]
    0x2d44cd2: mov    eax,DWORD PTR [rsp+0x10]
    0x2d44cd6: je     2d44cf0
    0x2d44cd8: cmp    eax,0x9
    0x2d44cdb: jl     2d43f44
    0x2d44ce1: jmp    2d44cf0
    0x2d44ce3: mov    rdi,r12
    0x2d44ce6: mov    esi,r14d
    0x2d44ce9: mov    edx,ecx
    0x2d44ceb: call   2d450e0 <GameCore::Lua::FillScratchMap(GameCore::Map::Instance*, int, int)>
    0x2d44cf0: lea    rdi,[rsp+0xb0]
    0x2d44cf8: call   1f69e80 <XML::Element::~Element()@plt>
    0x2d44cfd: lea    rdi,[rsp+0xd0]
    0x2d44d05: call   1f69e80 <XML::Element::~Element()@plt>
    0x2d44d0a: lea    rdi,[rsp+0x160]
    0x2d44d12: call   1e2abb0 <String::Base<(String::Encoding)0>::~Base()@plt>
    0x2d44d17: lea    rdi,[rsp+0x50]
    0x2d44d1c: call   1f69e80 <XML::Element::~Element()@plt>
    0x2d44d21: lea    rdi,[rsp+0x3e8]
    0x2d44d29: call   1e2abb0 <String::Base<(String::Encoding)0>::~Base()@plt>
    0x2d44d2e: lea    rdi,[rsp+0x290]
    0x2d44d36: call   1f575d0 <XML::Document::~Document()@plt>
    0x2d44d3b: xor    eax,eax
    0x2d44d3d: add    rsp,0x40918
    0x2d44d44: pop    rbx
    0x2d44d45: pop    r12
    0x2d44d47: pop    r13
    0x2d44d49: pop    r14
    0x2d44d4b: pop    r15
    0x2d44d4d: pop    rbp
    0x2d44d4e: ret
    0x2d44d4f: jmp    2d44ed5
    0x2d44d54: jmp    2d44ec3
    0x2d44d59: jmp    2d44ed5
    0x2d44d5e: mov    rbx,rax
    0x2d44d61: jmp    2d44ee5
    0x2d44d66: mov    rbx,rax
    0x2d44d69: jmp    2d44ee5
    0x2d44d6e: jmp    2d44da7
    0x2d44d70: jmp    2d44da7
    0x2d44d72: mov    rbx,rax
    0x2d44d75: jmp    2d44ee5
    0x2d44d7a: jmp    2d44daf
    0x2d44d7c: jmp    2d44daf
    0x2d44d7e: jmp    2d44daf
    0x2d44d80: mov    rbx,rax
    0x2d44d83: lea    rdi,[rsp+0xc0]
    0x2d44d8b: call   1e67610 <String::Buffer<1300u, (String::Encoding)0>::Writer::~Writer()@plt>
    0x2d44d90: jmp    2d44efc
    0x2d44d95: jmp    2d44daf
    0x2d44d97: mov    rbx,rax
    0x2d44d9a: jmp    2d44f09
    0x2d44d9f: mov    rbx,rax
    0x2d44da2: jmp    2d44f09
    0x2d44da7: mov    rbx,rax
    0x2d44daa: jmp    2d44ef2
    0x2d44daf: mov    rbx,rax
    0x2d44db2: jmp    2d44efc
    0x2d44db7: jmp    2d44e4e
    0x2d44dbc: jmp    2d44e4e
    0x2d44dc1: jmp    2d44df2
    0x2d44dc3: jmp    2d44dde
    0x2d44dc5: jmp    2d44df2
    0x2d44dc7: jmp    2d44e44
    0x2d44dc9: jmp    2d44dd6
    0x2d44dcb: jmp    2d44dd6
    0x2d44dcd: jmp    2d44e07
    0x2d44dcf: jmp    2d44e7a
    0x2d44dd4: jmp    2d44e44
    0x2d44dd6: mov    rbx,rax
    0x2d44dd9: jmp    2d44e5e
    0x2d44dde: mov    rbx,rax
    0x2d44de1: lea    rdi,[rsp+0xe0]
    0x2d44de9: call   1e2abb0 <String::Base<(String::Encoding)0>::~Base()@plt>
    0x2d44dee: jmp    2d44e51
    0x2d44df0: jmp    2d44df2
    0x2d44df2: mov    rbx,rax
    0x2d44df5: lea    rdi,[rsp+0x908]
    0x2d44dfd: call   1e2abb0 <String::Base<(String::Encoding)0>::~Base()@plt>
    0x2d44e02: jmp    2d44e8a
    0x2d44e07: mov    rbx,rax
    0x2d44e0a: jmp    2d44e6b
    0x2d44e0c: jmp    2d44e49
    0x2d44e0e: jmp    2d44e49
    0x2d44e10: jmp    2d44e49
    0x2d44e12: jmp    2d44ea5
    0x2d44e17: jmp    2d44e49
    0x2d44e19: jmp    2d44ec3
    0x2d44e1e: jmp    2d44ec3
    0x2d44e23: jmp    2d44ec3
    0x2d44e28: jmp    2d44ec3
    0x2d44e2d: jmp    2d44ec3
    0x2d44e32: jmp    2d44ec3
    0x2d44e37: jmp    2d44ec3
    0x2d44e3c: jmp    2d44e7a
    0x2d44e3e: jmp    2d44e49
    0x2d44e40: jmp    2d44ea5
    0x2d44e42: jmp    2d44e49
    0x2d44e44: mov    rbx,rax
    0x2d44e47: jmp    2d44e8a
    0x2d44e49: mov    rbx,rax
    0x2d44e4c: jmp    2d44e97
    0x2d44e4e: mov    rbx,rax
    0x2d44e51: lea    rdi,[rsp+0x908]
    0x2d44e59: call   1e2abb0 <String::Base<(String::Encoding)0>::~Base()@plt>
    0x2d44e5e: lea    rdi,[rsp+0x80]
    0x2d44e66: call   1f69e80 <XML::Element::~Element()@plt>
    0x2d44e6b: lea    rdi,[rsp+0x90]
    0x2d44e73: call   1f69e80 <XML::Element::~Element()@plt>
    0x2d44e78: jmp    2d44e97
    0x2d44e7a: mov    rbx,rax
    0x2d44e7d: lea    rdi,[rsp+0x908]
    0x2d44e85: call   1f69e80 <XML::Element::~Element()@plt>
    0x2d44e8a: lea    rdi,[rsp+0xe0]
    0x2d44e92: call   1e2abb0 <String::Base<(String::Encoding)0>::~Base()@plt>
    0x2d44e97: lea    rdi,[rsp+0x30]
    0x2d44e9c: call   1f69e80 <XML::Element::~Element()@plt>
    0x2d44ea1: jmp    2d44ea8
    0x2d44ea3: jmp    2d44ec3
    0x2d44ea5: mov    rbx,rax
    0x2d44ea8: lea    rdi,[rsp+0x180]
    0x2d44eb0: call   1e2abb0 <String::Base<(String::Encoding)0>::~Base()@plt>
    0x2d44eb5: jmp    2d44ec6
    0x2d44eb7: jmp    2d44ec3
    0x2d44eb9: jmp    2d44ec3
    0x2d44ebb: jmp    2d44ec3
    0x2d44ebd: jmp    2d44ec3
    0x2d44ebf: jmp    2d44ec3
    0x2d44ec1: jmp    2d44ec3
    0x2d44ec3: mov    rbx,rax
    0x2d44ec6: lea    rdi,[rsp+0xb0]
    0x2d44ece: call   1f69e80 <XML::Element::~Element()@plt>
    0x2d44ed3: jmp    2d44ed8
    0x2d44ed5: mov    rbx,rax
    0x2d44ed8: lea    rdi,[rsp+0xd0]
    0x2d44ee0: call   1f69e80 <XML::Element::~Element()@plt>
    0x2d44ee5: lea    rdi,[rsp+0x160]
    0x2d44eed: call   1e2abb0 <String::Base<(String::Encoding)0>::~Base()@plt>
    0x2d44ef2: lea    rdi,[rsp+0x50]
    0x2d44ef7: call   1f69e80 <XML::Element::~Element()@plt>
    0x2d44efc: lea    rdi,[rsp+0x3e8]
    0x2d44f04: call   1e2abb0 <String::Base<(String::Encoding)0>::~Base()@plt>
    0x2d44f09: lea    rdi,[rsp+0x290]
    0x2d44f11: call   1f575d0 <XML::Document::~Document()@plt>
    0x2d44f16: mov    rdi,rbx
    0x2d44f19: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d43bc0";
}
// XP2 pending 0x2d44f20
int32 GameCore::Lua::IWorldBuilderMapManager::lSetImprovementPillaged(lua_State * L) {
    /* XP2 assembly
    0x2d44f20: push   rbp
    0x2d44f21: push   r14
    0x2d44f23: push   rbx
    0x2d44f24: sub    rsp,0x10
    0x2d44f28: mov    rbx,rdi
    0x2d44f2b: mov    esi,0x1
    0x2d44f30: mov    edx,0x1
    0x2d44f35: call   1e9df50 <GameCore::Lua::ScopedInstance<GameCore::Lua::IWorldBuilderMapManager, GameCore::WorldBuilder::Map::Manager>::GetInstance(lua_State*, int, bool)@plt>
    0x2d44f3a: mov    rdi,rbx
    0x2d44f3d: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2d44f42: cmp    eax,0x2
    0x2d44f45: jl     2d44fdf
    0x2d44f4b: lea    rbp,[rsp+0x8]
    0x2d44f50: mov    rdi,rbp
    0x2d44f53: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x2d44f58: mov    rdi,rbx
    0x2d44f5b: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2d44f60: xor    edx,edx
    0x2d44f62: cmp    eax,0x3
    0x2d44f65: sete   dl
    0x2d44f68: mov    ecx,0x2
    0x2d44f6d: sub    ecx,edx
    0x2d44f6f: lea    r8,[rsp+0x4]
    0x2d44f74: mov    edx,0x2
    0x2d44f79: mov    rdi,rbx
    0x2d44f7c: mov    rsi,rbp
    0x2d44f7f: call   1f773c0 <GameCore::Cache::Lua::Utility::GetPlotLocation(lua_State*, GameCore::PlotCoord*, int, int, int*)@plt>
    0x2d44f84: test   al,al
    0x2d44f86: je     2d44fdf
    0x2d44f88: mov    rdi,rbx
    0x2d44f8b: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2d44f90: mov    esi,DWORD PTR [rsp+0x4]
    0x2d44f94: cmp    eax,esi
    0x2d44f96: jl     2d44fdf
    0x2d44f98: mov    rdi,rbx
    0x2d44f9b: call   1e16f30 <lua_toboolean(lua_State*, int)@plt>
    0x2d44fa0: mov    r14d,eax
    0x2d44fa3: call   1eef550 <GameCore::Map::GetInstance()@plt>
    0x2d44fa8: mov    rcx,QWORD PTR [rax]
    0x2d44fab: lea    rsi,[rsp+0x8]
    0x2d44fb0: mov    rdi,rax
    0x2d44fb3: call   QWORD PTR [rcx+0x78]
    0x2d44fb6: mov    rbp,rax
    0x2d44fb9: test   rbp,rbp
    0x2d44fbc: je     2d44fdf
    0x2d44fbe: call   1ec1860 <GameCore::Context::Globals::EditMap()@plt>
    0x2d44fc3: mov    rdi,rax
    0x2d44fc6: call   1e198b0 <GameCore::Map::Instance::GetImprovementBuilder()@plt>
    0x2d44fcb: movzx  edx,r14b
    0x2d44fcf: mov    ecx,0xffffffff
    0x2d44fd4: mov    rdi,rax
    0x2d44fd7: mov    rsi,rbp
    0x2d44fda: call   1e1c4e0 <GameCore::Map::Improvement::Builder::SetImprovementPillaged(GameCore::Map::Plot::Instance*, bool, GameCore::PlayerTypes)@plt>
    0x2d44fdf: xor    esi,esi
    0x2d44fe1: mov    rdi,rbx
    0x2d44fe4: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2d44fe9: mov    eax,0x1
    0x2d44fee: add    rsp,0x10
    0x2d44ff2: pop    rbx
    0x2d44ff3: pop    r14
    0x2d44ff5: pop    rbp
    0x2d44ff6: ret
    */
    throw "TODO: reconstruct 0x2d44f20";
}
// XP2 pending 0x2d45000
int32 GameCore::Lua::IWorldBuilderMapManager::lSetCoastalLowland(lua_State * L) {
    /* XP2 assembly
    0x2d45000: push   rbp
    0x2d45001: push   r14
    0x2d45003: push   rbx
    0x2d45004: sub    rsp,0x10
    0x2d45008: mov    rbx,rdi
    0x2d4500b: mov    esi,0x1
    0x2d45010: mov    edx,0x1
    0x2d45015: call   1e9df50 <GameCore::Lua::ScopedInstance<GameCore::Lua::IWorldBuilderMapManager, GameCore::WorldBuilder::Map::Manager>::GetInstance(lua_State*, int, bool)@plt>
    0x2d4501a: mov    rdi,rbx
    0x2d4501d: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2d45022: cmp    eax,0x2
    0x2d45025: jl     2d450b2
    0x2d4502b: lea    r14,[rsp+0x8]
    0x2d45030: mov    rdi,r14
    0x2d45033: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x2d45038: mov    rdi,rbx
    0x2d4503b: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2d45040: xor    edx,edx
    0x2d45042: cmp    eax,0x3
    0x2d45045: sete   dl
    0x2d45048: mov    ecx,0x2
    0x2d4504d: sub    ecx,edx
    0x2d4504f: lea    r8,[rsp+0x4]
    0x2d45054: mov    edx,0x2
    0x2d45059: mov    rdi,rbx
    0x2d4505c: mov    rsi,r14
    0x2d4505f: call   1f773c0 <GameCore::Cache::Lua::Utility::GetPlotLocation(lua_State*, GameCore::PlotCoord*, int, int, int*)@plt>
    0x2d45064: test   al,al
    0x2d45066: je     2d450b2
    0x2d45068: mov    rdi,rbx
    0x2d4506b: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2d45070: mov    esi,DWORD PTR [rsp+0x4]
    0x2d45074: cmp    eax,esi
    0x2d45076: jl     2d450b2
    0x2d45078: mov    rdi,rbx
    0x2d4507b: call   1e8d970 <GameCore::Lua::Utility::GetNumberOrHash(lua_State*, int)@plt>
    0x2d45080: mov    r14d,eax
    0x2d45083: call   1e9df10 <GameCore::Map::Terrain::Manager::Edit()@plt>
    0x2d45088: mov    rdi,rax
    0x2d4508b: call   1e50610 <GameCore::Map::Terrain::Manager::EditCoastalLowlands()@plt>
    0x2d45090: mov    rbp,rax
    0x2d45093: call   1eef550 <GameCore::Map::GetInstance()@plt>
    0x2d45098: lea    rsi,[rsp+0x8]
    0x2d4509d: mov    rdi,rax
    0x2d450a0: call   1ebe460 <GameCore::Map::IInstance::GetPlotIndex(GameCore::PlotCoord const&) const@plt>
    0x2d450a5: mov    rdi,rbp
    0x2d450a8: mov    esi,eax
    0x2d450aa: mov    edx,r14d
    0x2d450ad: call   1e14180 <GameCore::Map::Terrain::CoastalLowlandDataHandler::AddCoastalLowland(int, GameCore::CoastalLowlandTypes)@plt>
    0x2d450b2: xor    esi,esi
    0x2d450b4: mov    rdi,rbx
    0x2d450b7: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2d450bc: mov    eax,0x1
    0x2d450c1: add    rsp,0x10
    0x2d450c5: pop    rbx
    0x2d450c6: pop    r14
    0x2d450c8: pop    rbp
    0x2d450c9: ret
    */
    throw "TODO: reconstruct 0x2d45000";
}
#endif // XP2 scaffold
