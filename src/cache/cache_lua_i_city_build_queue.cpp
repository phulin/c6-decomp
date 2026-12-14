
#if 0 // XP2 scaffold
// GameCore::Cache::Lua::ICityBuildQueue
// XP2 pending 0x27753a0
GameCore::Cache::Lua::ICityBuildQueue::ICityBuildQueue() {
    /* XP2 assembly
    0x27753a0: mov    rax,QWORD PTR [rip+0x1392311]        # 3b076b8 <vtable for GameCore::Cache::Lua::ICityBuildQueue+0x515b8>
    0x27753a7: add    rax,0x10
    0x27753ab: mov    QWORD PTR [rdi],rax
    0x27753ae: ret
    */
    throw "TODO: reconstruct 0x27753a0";
}
// XP2 pending 0x2773eb0
void GameCore::Cache::Lua::ICityBuildQueue::Register(lua_State * L) {
    /* XP2 assembly
    0x2773eb0: push   r14
    0x2773eb2: push   rbx
    0x2773eb3: push   rax
    0x2773eb4: mov    r14,QWORD PTR [rip+0x13ab3ed]        # 3b1f2a8 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityBuildQueue, GameCore::Cache::City::BuildQueue>::ms_pkInitializer-0xe36d8>
    0x2773ebb: cmp    QWORD PTR [r14],0x0
    0x2773ebf: je     2773ec9
    0x2773ec1: add    rsp,0x8
    0x2773ec5: pop    rbx
    0x2773ec6: pop    r14
    0x2773ec8: ret
    0x2773ec9: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2773ece: lea    rdx,[rip+0x796262]        # 2f0a137 <typeinfo name for GameCore::Cache::Lua::ICityBuildQueue+0x27>
    0x2773ed5: mov    edi,0x8
    0x2773eda: mov    ecx,0x1b
    0x2773edf: mov    r8d,0x33
    0x2773ee5: xor    r9d,r9d
    0x2773ee8: mov    esi,eax
    0x2773eea: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2773eef: mov    rbx,rax
    0x2773ef2: mov    QWORD PTR [rbx],0x0
    0x2773ef9: mov    rdi,rbx
    0x2773efc: call   1f66750 <GameCore::Cache::Lua::ICityBuildQueue::ICityBuildQueue()@plt>
    0x2773f01: mov    rdi,QWORD PTR [r14]
    0x2773f04: mov    QWORD PTR [r14],rbx
    0x2773f07: test   rdi,rdi
    0x2773f0a: je     2773ec1
    0x2773f0c: add    rsp,0x8
    0x2773f10: pop    rbx
    0x2773f11: pop    r14
    0x2773f13: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2773eb0";
}
// XP2 pending 0x2773f30
void GameCore::Cache::Lua::ICityBuildQueue::PushMethods(lua_State * L, int t) {
    /* XP2 assembly
    0x2773f30: push   rbp
    0x2773f31: push   rbx
    0x2773f32: push   rax
    0x2773f33: mov    ebp,edx
    0x2773f35: mov    rbx,rsi
    0x2773f38: mov    rsi,QWORD PTR [rip+0x1393ca9]        # 3b07be8 <GameCore::Cache::Lua::ICityBuildQueue::lGetCity(lua_State*)+0x1393888>
    0x2773f3f: lea    rcx,[rip+0x79624d]        # 2f0a193 <typeinfo name for GameCore::Cache::Lua::ICityBuildQueue+0x83>
    0x2773f46: xor    edx,edx
    0x2773f48: xor    r8d,r8d
    0x2773f4b: mov    rdi,rbx
    0x2773f4e: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2773f53: lea    rdx,[rip+0x79623a]        # 2f0a194 <typeinfo name for GameCore::Cache::Lua::ICityBuildQueue+0x84>
    0x2773f5a: mov    rdi,rbx
    0x2773f5d: mov    esi,ebp
    0x2773f5f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2773f64: mov    rsi,QWORD PTR [rip+0x139c59d]        # 3b10508 <GameCore::Cache::Lua::ICityBuildQueue::lGetProductionYield(lua_State*)+0x139c178>
    0x2773f6b: lea    rcx,[rip+0x79622a]        # 2f0a19c <typeinfo name for GameCore::Cache::Lua::ICityBuildQueue+0x8c>
    0x2773f72: xor    edx,edx
    0x2773f74: xor    r8d,r8d
    0x2773f77: mov    rdi,rbx
    0x2773f7a: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2773f7f: lea    rdx,[rip+0x796217]        # 2f0a19d <typeinfo name for GameCore::Cache::Lua::ICityBuildQueue+0x8d>
    0x2773f86: mov    rdi,rbx
    0x2773f89: mov    esi,ebp
    0x2773f8b: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2773f90: mov    rsi,QWORD PTR [rip+0x13acb79]        # 3b20b10 <GameCore::Cache::Lua::ICityBuildQueue::lGetPreviousProductionTypeHash(lua_State*)+0x13ac750>
    0x2773f97: lea    rcx,[rip+0x796212]        # 2f0a1b0 <typeinfo name for GameCore::Cache::Lua::ICityBuildQueue+0xa0>
    0x2773f9e: xor    edx,edx
    0x2773fa0: xor    r8d,r8d
    0x2773fa3: mov    rdi,rbx
    0x2773fa6: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2773fab: lea    rdx,[rip+0x7961ff]        # 2f0a1b1 <typeinfo name for GameCore::Cache::Lua::ICityBuildQueue+0xa1>
    0x2773fb2: mov    rdi,rbx
    0x2773fb5: mov    esi,ebp
    0x2773fb7: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2773fbc: mov    rsi,QWORD PTR [rip+0x13953e5]        # 3b093a8 <GameCore::Cache::Lua::ICityBuildQueue::lGetCurrentProductionTypeHash(lua_State*)+0x1394fb8>
    0x2773fc3: lea    rcx,[rip+0x796205]        # 2f0a1cf <typeinfo name for GameCore::Cache::Lua::ICityBuildQueue+0xbf>
    0x2773fca: xor    edx,edx
    0x2773fcc: xor    r8d,r8d
    0x2773fcf: mov    rdi,rbx
    0x2773fd2: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2773fd7: lea    rdx,[rip+0x7961f2]        # 2f0a1d0 <typeinfo name for GameCore::Cache::Lua::ICityBuildQueue+0xc0>
    0x2773fde: mov    rdi,rbx
    0x2773fe1: mov    esi,ebp
    0x2773fe3: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2773fe8: mov    rsi,QWORD PTR [rip+0x1392591]        # 3b06580 <GameCore::Cache::Lua::ICityBuildQueue::lCanProduce(lua_State*)+0x1392160>
    0x2773fef: lea    rcx,[rip+0x7961f7]        # 2f0a1ed <typeinfo name for GameCore::Cache::Lua::ICityBuildQueue+0xdd>
    0x2773ff6: xor    edx,edx
    0x2773ff8: xor    r8d,r8d
    0x2773ffb: mov    rdi,rbx
    0x2773ffe: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2774003: lea    rdx,[rip+0x7961e4]        # 2f0a1ee <typeinfo name for GameCore::Cache::Lua::ICityBuildQueue+0xde>
    0x277400a: mov    rdi,rbx
    0x277400d: mov    esi,ebp
    0x277400f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2774014: mov    rsi,QWORD PTR [rip+0x139b625]        # 3b0f640 <GameCore::Cache::Lua::ICityBuildQueue::lGetTurnsLeft(lua_State*)+0x139ad70>
    0x277401b: lea    rcx,[rip+0x7961d7]        # 2f0a1f9 <typeinfo name for GameCore::Cache::Lua::ICityBuildQueue+0xe9>
    0x2774022: xor    edx,edx
    0x2774024: xor    r8d,r8d
    0x2774027: mov    rdi,rbx
    0x277402a: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x277402f: lea    rdx,[rip+0x7961c4]        # 2f0a1fa <typeinfo name for GameCore::Cache::Lua::ICityBuildQueue+0xea>
    0x2774036: mov    rdi,rbx
    0x2774039: mov    esi,ebp
    0x277403b: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2774040: mov    rsi,QWORD PTR [rip+0x13a8ff1]        # 3b1d038 <GameCore::Cache::Lua::ICityBuildQueue::lHasProductionProgress(lua_State*)+0x13a86a8>
    0x2774047: lea    rcx,[rip+0x7961b9]        # 2f0a207 <typeinfo name for GameCore::Cache::Lua::ICityBuildQueue+0xf7>
    0x277404e: xor    edx,edx
    0x2774050: xor    r8d,r8d
    0x2774053: mov    rdi,rbx
    0x2774056: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x277405b: lea    rdx,[rip+0x7961a6]        # 2f0a208 <typeinfo name for GameCore::Cache::Lua::ICityBuildQueue+0xf8>
    0x2774062: mov    rdi,rbx
    0x2774065: mov    esi,ebp
    0x2774067: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x277406c: mov    rsi,QWORD PTR [rip+0x13994fd]        # 3b0d570 <GameCore::Cache::Lua::ICityBuildQueue::lHasBeenPlaced(lua_State*)+0x1398b80>
    0x2774073: lea    rcx,[rip+0x7961a4]        # 2f0a21e <typeinfo name for GameCore::Cache::Lua::ICityBuildQueue+0x10e>
    0x277407a: xor    edx,edx
    0x277407c: xor    r8d,r8d
    0x277407f: mov    rdi,rbx
    0x2774082: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2774087: lea    rdx,[rip+0x796191]        # 2f0a21f <typeinfo name for GameCore::Cache::Lua::ICityBuildQueue+0x10f>
    0x277408e: mov    rdi,rbx
    0x2774091: mov    esi,ebp
    0x2774093: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2774098: mov    rsi,QWORD PTR [rip+0x139c261]        # 3b10300 <GameCore::Cache::Lua::ICityBuildQueue::lGetConstructionsAtLocation(lua_State*)+0x139b8b0>
    0x277409f: lea    rcx,[rip+0x796187]        # 2f0a22d <typeinfo name for GameCore::Cache::Lua::ICityBuildQueue+0x11d>
    0x27740a6: xor    edx,edx
    0x27740a8: xor    r8d,r8d
    0x27740ab: mov    rdi,rbx
    0x27740ae: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27740b3: lea    rdx,[rip+0x796174]        # 2f0a22e <typeinfo name for GameCore::Cache::Lua::ICityBuildQueue+0x11e>
    0x27740ba: mov    rdi,rbx
    0x27740bd: mov    esi,ebp
    0x27740bf: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27740c4: mov    rsi,QWORD PTR [rip+0x13a1d9d]        # 3b15e68 <GameCore::Cache::Lua::ICityBuildQueue::lGetConstructionPlot(lua_State*)+0x13a1328>
    0x27740cb: lea    rcx,[rip+0x796177]        # 2f0a249 <typeinfo name for GameCore::Cache::Lua::ICityBuildQueue+0x139>
    0x27740d2: xor    edx,edx
    0x27740d4: xor    r8d,r8d
    0x27740d7: mov    rdi,rbx
    0x27740da: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27740df: lea    rdx,[rip+0x796164]        # 2f0a24a <typeinfo name for GameCore::Cache::Lua::ICityBuildQueue+0x13a>
    0x27740e6: mov    rdi,rbx
    0x27740e9: mov    esi,ebp
    0x27740eb: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27740f0: mov    rsi,QWORD PTR [rip+0x139f4b1]        # 3b135a8 <GameCore::Cache::Lua::ICityBuildQueue::lGetNumEntriesOfProductionTypeHash(lua_State*)+0x139ea08>
    0x27740f7: lea    rcx,[rip+0x796160]        # 2f0a25e <typeinfo name for GameCore::Cache::Lua::ICityBuildQueue+0x14e>
    0x27740fe: xor    edx,edx
    0x2774100: xor    r8d,r8d
    0x2774103: mov    rdi,rbx
    0x2774106: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x277410b: lea    rdx,[rip+0x79614d]        # 2f0a25f <typeinfo name for GameCore::Cache::Lua::ICityBuildQueue+0x14f>
    0x2774112: mov    rdi,rbx
    0x2774115: mov    esi,ebp
    0x2774117: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x277411c: mov    rsi,QWORD PTR [rip+0x13abc95]        # 3b1fdb8 <GameCore::Cache::Lua::ICityBuildQueue::lGetUnitProgress(lua_State*)+0x13ab1b8>
    0x2774123: lea    rcx,[rip+0x796157]        # 2f0a281 <typeinfo name for GameCore::Cache::Lua::ICityBuildQueue+0x171>
    0x277412a: xor    edx,edx
    0x277412c: xor    r8d,r8d
    0x277412f: mov    rdi,rbx
    0x2774132: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2774137: lea    rdx,[rip+0x796144]        # 2f0a282 <typeinfo name for GameCore::Cache::Lua::ICityBuildQueue+0x172>
    0x277413e: mov    rdi,rbx
    0x2774141: mov    esi,ebp
    0x2774143: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2774148: mov    rsi,QWORD PTR [rip+0x1395c39]        # 3b09d88 <GameCore::Cache::Lua::ICityBuildQueue::lGetBuildingProgress(lua_State*)+0x1395138>
    0x277414f: lea    rcx,[rip+0x79613c]        # 2f0a292 <typeinfo name for GameCore::Cache::Lua::ICityBuildQueue+0x182>
    0x2774156: xor    edx,edx
    0x2774158: xor    r8d,r8d
    0x277415b: mov    rdi,rbx
    0x277415e: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2774163: lea    rdx,[rip+0x796129]        # 2f0a293 <typeinfo name for GameCore::Cache::Lua::ICityBuildQueue+0x183>
    0x277416a: mov    rdi,rbx
    0x277416d: mov    esi,ebp
    0x277416f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2774174: mov    rsi,QWORD PTR [rip+0x139fa0d]        # 3b13b88 <GameCore::Cache::Lua::ICityBuildQueue::lGetDistrictProgress(lua_State*)+0x139eee8>
    0x277417b: lea    rcx,[rip+0x796125]        # 2f0a2a7 <typeinfo name for GameCore::Cache::Lua::ICityBuildQueue+0x197>
    0x2774182: xor    edx,edx
    0x2774184: xor    r8d,r8d
    0x2774187: mov    rdi,rbx
    0x277418a: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x277418f: lea    rdx,[rip+0x796112]        # 2f0a2a8 <typeinfo name for GameCore::Cache::Lua::ICityBuildQueue+0x198>
    0x2774196: mov    rdi,rbx
    0x2774199: mov    esi,ebp
    0x277419b: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27741a0: mov    rsi,QWORD PTR [rip+0x13a6869]        # 3b1aa10 <GameCore::Cache::Lua::ICityBuildQueue::lGetProjectProgress(lua_State*)+0x13a5d20>
    0x27741a7: lea    rcx,[rip+0x79610e]        # 2f0a2bc <typeinfo name for GameCore::Cache::Lua::ICityBuildQueue+0x1ac>
    0x27741ae: xor    edx,edx
    0x27741b0: xor    r8d,r8d
    0x27741b3: mov    rdi,rbx
    0x27741b6: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27741bb: lea    rdx,[rip+0x7960fb]        # 2f0a2bd <typeinfo name for GameCore::Cache::Lua::ICityBuildQueue+0x1ad>
    0x27741c2: mov    rdi,rbx
    0x27741c5: mov    esi,ebp
    0x27741c7: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27741cc: mov    rsi,QWORD PTR [rip+0x13979dd]        # 3b0bbb0 <GameCore::Cache::Lua::ICityBuildQueue::lGetUnitCost(lua_State*)+0x1396e70>
    0x27741d3: lea    rcx,[rip+0x7960f6]        # 2f0a2d0 <typeinfo name for GameCore::Cache::Lua::ICityBuildQueue+0x1c0>
    0x27741da: xor    edx,edx
    0x27741dc: xor    r8d,r8d
    0x27741df: mov    rdi,rbx
    0x27741e2: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27741e7: lea    rdx,[rip+0x7960e3]        # 2f0a2d1 <typeinfo name for GameCore::Cache::Lua::ICityBuildQueue+0x1c1>
    0x27741ee: mov    rdi,rbx
    0x27741f1: mov    esi,ebp
    0x27741f3: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27741f8: mov    rsi,QWORD PTR [rip+0x13a1b69]        # 3b15d68 <GameCore::Cache::Lua::ICityBuildQueue::lGetUnitCorpsCost(lua_State*)+0x13a0fd8>
    0x27741ff: lea    rcx,[rip+0x7960d7]        # 2f0a2dd <typeinfo name for GameCore::Cache::Lua::ICityBuildQueue+0x1cd>
    0x2774206: xor    edx,edx
    0x2774208: xor    r8d,r8d
    0x277420b: mov    rdi,rbx
    0x277420e: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2774213: lea    rdx,[rip+0x7960c4]        # 2f0a2de <typeinfo name for GameCore::Cache::Lua::ICityBuildQueue+0x1ce>
    0x277421a: mov    rdi,rbx
    0x277421d: mov    esi,ebp
    0x277421f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2774224: mov    rsi,QWORD PTR [rip+0x13a62f5]        # 3b1a520 <GameCore::Cache::Lua::ICityBuildQueue::lGetUnitArmyCost(lua_State*)+0x13a5740>
    0x277422b: lea    rcx,[rip+0x7960bd]        # 2f0a2ef <typeinfo name for GameCore::Cache::Lua::ICityBuildQueue+0x1df>
    0x2774232: xor    edx,edx
    0x2774234: xor    r8d,r8d
    0x2774237: mov    rdi,rbx
    0x277423a: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x277423f: lea    rdx,[rip+0x7960aa]        # 2f0a2f0 <typeinfo name for GameCore::Cache::Lua::ICityBuildQueue+0x1e0>
    0x2774246: mov    rdi,rbx
    0x2774249: mov    esi,ebp
    0x277424b: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2774250: mov    rsi,QWORD PTR [rip+0x13a1491]        # 3b156e8 <GameCore::Cache::Lua::ICityBuildQueue::lGetBuildingCost(lua_State*)+0x13a08b8>
    0x2774257: lea    rcx,[rip+0x7960a2]        # 2f0a300 <typeinfo name for GameCore::Cache::Lua::ICityBuildQueue+0x1f0>
    0x277425e: xor    edx,edx
    0x2774260: xor    r8d,r8d
    0x2774263: mov    rdi,rbx
    0x2774266: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x277426b: lea    rdx,[rip+0x79608f]        # 2f0a301 <typeinfo name for GameCore::Cache::Lua::ICityBuildQueue+0x1f1>
    0x2774272: mov    rdi,rbx
    0x2774275: mov    esi,ebp
    0x2774277: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x277427c: mov    rsi,QWORD PTR [rip+0x13a8435]        # 3b1c6b8 <GameCore::Cache::Lua::ICityBuildQueue::lGetDistrictCost(lua_State*)+0x13a7838>
    0x2774283: lea    rcx,[rip+0x796087]        # 2f0a311 <typeinfo name for GameCore::Cache::Lua::ICityBuildQueue+0x201>
    0x277428a: xor    edx,edx
    0x277428c: xor    r8d,r8d
    0x277428f: mov    rdi,rbx
    0x2774292: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2774297: lea    rdx,[rip+0x796074]        # 2f0a312 <typeinfo name for GameCore::Cache::Lua::ICityBuildQueue+0x202>
    0x277429e: mov    rdi,rbx
    0x27742a1: mov    esi,ebp
    0x27742a3: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27742a8: mov    rsi,QWORD PTR [rip+0x13a8801]        # 3b1cab0 <GameCore::Cache::Lua::ICityBuildQueue::lGetProjectCost(lua_State*)+0x13a7be0>
    0x27742af: lea    rcx,[rip+0x79606c]        # 2f0a322 <typeinfo name for GameCore::Cache::Lua::ICityBuildQueue+0x212>
    0x27742b6: xor    edx,edx
    0x27742b8: xor    r8d,r8d
    0x27742bb: mov    rdi,rbx
    0x27742be: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27742c3: lea    rdx,[rip+0x796059]        # 2f0a323 <typeinfo name for GameCore::Cache::Lua::ICityBuildQueue+0x213>
    0x27742ca: mov    rdi,rbx
    0x27742cd: mov    esi,ebp
    0x27742cf: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27742d4: mov    rsi,QWORD PTR [rip+0x13a293d]        # 3b16c18 <GameCore::Cache::Lua::ICityBuildQueue::lGetCurrentProductionTypeModifier(lua_State*)+0x13a1cf8>
    0x27742db: lea    rcx,[rip+0x796050]        # 2f0a332 <typeinfo name for GameCore::Cache::Lua::ICityBuildQueue+0x222>
    0x27742e2: xor    edx,edx
    0x27742e4: xor    r8d,r8d
    0x27742e7: mov    rdi,rbx
    0x27742ea: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27742ef: lea    rdx,[rip+0x79603d]        # 2f0a333 <typeinfo name for GameCore::Cache::Lua::ICityBuildQueue+0x223>
    0x27742f6: mov    rdi,rbx
    0x27742f9: mov    esi,ebp
    0x27742fb: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2774300: mov    rsi,QWORD PTR [rip+0x13a80a9]        # 3b1c3b0 <GameCore::Cache::Lua::ICityBuildQueue::lGetSize(lua_State*)+0x13a7460>
    0x2774307: lea    rcx,[rip+0x796046]        # 2f0a354 <typeinfo name for GameCore::Cache::Lua::ICityBuildQueue+0x244>
    0x277430e: xor    edx,edx
    0x2774310: xor    r8d,r8d
    0x2774313: mov    rdi,rbx
    0x2774316: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x277431b: lea    rdx,[rip+0x796033]        # 2f0a355 <typeinfo name for GameCore::Cache::Lua::ICityBuildQueue+0x245>
    0x2774322: mov    rdi,rbx
    0x2774325: mov    esi,ebp
    0x2774327: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x277432c: mov    rsi,QWORD PTR [rip+0x139b0dd]        # 3b0f410 <GameCore::Cache::Lua::ICityBuildQueue::lGetAt(lua_State*)+0x139a490>
    0x2774333: lea    rcx,[rip+0x796023]        # 2f0a35d <typeinfo name for GameCore::Cache::Lua::ICityBuildQueue+0x24d>
    0x277433a: xor    edx,edx
    0x277433c: xor    r8d,r8d
    0x277433f: mov    rdi,rbx
    0x2774342: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2774347: lea    rdx,[rip+0x796010]        # 2f0a35e <typeinfo name for GameCore::Cache::Lua::ICityBuildQueue+0x24e>
    0x277434e: mov    rdi,rbx
    0x2774351: mov    esi,ebp
    0x2774353: add    rsp,0x8
    0x2774357: pop    rbx
    0x2774358: pop    rbp
    0x2774359: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    throw "TODO: reconstruct 0x2773f30";
}
// XP2 pending 0x2773f20
void GameCore::Cache::Lua::ICityBuildQueue::HandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x2773f20: jmp    1e8cf90 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityBuildQueue, GameCore::Cache::City::BuildQueue>::DefaultHandleMissingInstance(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x2773f20";
}
// XP2 pending 0x2773e30
const char * GameCore::Cache::Lua::ICityBuildQueue::GetTypeName() {
    /* XP2 assembly
    0x2773e30: lea    rax,[rip+0x79617a]        # 2f09fb1 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x2a1>
    0x2773e37: ret
    */
    throw "TODO: reconstruct 0x2773e30";
}
// XP2 pending 0x2774360
int32 GameCore::Cache::Lua::ICityBuildQueue::lGetCity(lua_State * L) {
    /* XP2 assembly
    0x2774360: push   rbx
    0x2774361: mov    rbx,rdi
    0x2774364: mov    esi,0x1
    0x2774369: mov    edx,0x1
    0x277436e: call   1e38120 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityBuildQueue, GameCore::Cache::City::BuildQueue>::GetInstance(lua_State*, int, bool)@plt>
    0x2774373: mov    rdi,rax
    0x2774376: call   1e1a7d0 <GameCore::Cache::City::BuildQueue::GetCity() const@plt>
    0x277437b: mov    rdi,rbx
    0x277437e: mov    rsi,rax
    0x2774381: call   1e6c1d0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICity, GameCore::Cache::City::Instance>::Push(lua_State*, GameCore::Cache::City::Instance*)@plt>
    0x2774386: mov    eax,0x1
    0x277438b: pop    rbx
    0x277438c: ret
    */
    throw "TODO: reconstruct 0x2774360";
}
// XP2 pending 0x2774390
int32 GameCore::Cache::Lua::ICityBuildQueue::lGetProductionYield(lua_State * L) {
    /* XP2 assembly
    0x2774390: push   rbx
    0x2774391: mov    rbx,rdi
    0x2774394: mov    esi,0x1
    0x2774399: mov    edx,0x1
    0x277439e: call   1e38120 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityBuildQueue, GameCore::Cache::City::BuildQueue>::GetInstance(lua_State*, int, bool)@plt>
    0x27743a3: mov    rdi,rax
    0x27743a6: call   1e65d90 <GameCore::Cache::City::BuildQueue::GetProductionYield() const@plt>
    0x27743ab: mov    rdi,rbx
    0x27743ae: mov    esi,eax
    0x27743b0: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27743b5: mov    eax,0x1
    0x27743ba: pop    rbx
    0x27743bb: ret
    */
    throw "TODO: reconstruct 0x2774390";
}
// XP2 pending 0x27743c0
int32 GameCore::Cache::Lua::ICityBuildQueue::lGetPreviousProductionTypeHash(lua_State * L) {
    /* XP2 assembly
    0x27743c0: push   rbx
    0x27743c1: mov    rbx,rdi
    0x27743c4: mov    esi,0x1
    0x27743c9: mov    edx,0x1
    0x27743ce: call   1e38120 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityBuildQueue, GameCore::Cache::City::BuildQueue>::GetInstance(lua_State*, int, bool)@plt>
    0x27743d3: mov    rdi,rax
    0x27743d6: call   1f4c140 <GameCore::Cache::City::BuildQueue::GetPreviousProductionTypeHash() const@plt>
    0x27743db: mov    rdi,rbx
    0x27743de: mov    esi,eax
    0x27743e0: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27743e5: mov    eax,0x1
    0x27743ea: pop    rbx
    0x27743eb: ret
    */
    throw "TODO: reconstruct 0x27743c0";
}
// XP2 pending 0x27743f0
int32 GameCore::Cache::Lua::ICityBuildQueue::lGetCurrentProductionTypeHash(lua_State * L) {
    /* XP2 assembly
    0x27743f0: push   rbx
    0x27743f1: mov    rbx,rdi
    0x27743f4: mov    esi,0x1
    0x27743f9: mov    edx,0x1
    0x27743fe: call   1e38120 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityBuildQueue, GameCore::Cache::City::BuildQueue>::GetInstance(lua_State*, int, bool)@plt>
    0x2774403: mov    rdi,rax
    0x2774406: call   1e84f20 <GameCore::Cache::City::BuildQueue::GetCurrentProductionTypeHash() const@plt>
    0x277440b: mov    rdi,rbx
    0x277440e: mov    esi,eax
    0x2774410: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2774415: mov    eax,0x1
    0x277441a: pop    rbx
    0x277441b: ret
    */
    throw "TODO: reconstruct 0x27743f0";
}
// XP2 pending 0x2774420
int32 GameCore::Cache::Lua::ICityBuildQueue::lCanProduce(lua_State * L) {
    /* XP2 assembly
    0x2774420: push   rbp
    0x2774421: push   r15
    0x2774423: push   r14
    0x2774425: push   r13
    0x2774427: push   r12
    0x2774429: push   rbx
    0x277442a: sub    rsp,0xc8
    0x2774431: mov    rbx,rdi
    0x2774434: mov    esi,0x1
    0x2774439: mov    edx,0x1
    0x277443e: call   1e38120 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityBuildQueue, GameCore::Cache::City::BuildQueue>::GetInstance(lua_State*, int, bool)@plt>
    0x2774443: mov    r14,rax
    0x2774446: lea    rdi,[rsp+0x18]
    0x277444b: call   1f9be20 <Data::TypedVariantMap::TypedVariantMap()@plt>
    0x2774450: mov    rdi,rbx
    0x2774453: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2774458: mov    ebp,eax
    0x277445a: cmp    ebp,0x2
    0x277445d: jl     27744c1
    0x277445f: mov    esi,0x2
    0x2774464: mov    rdi,rbx
    0x2774467: call   1f84f20 <lua_istable(lua_State*, int)@plt>
    0x277446c: test   eax,eax
    0x277446e: je     27744d5
    0x2774470: lea    rdx,[rsp+0x18]
    0x2774475: mov    esi,0x2
    0x277447a: mov    rdi,rbx
    0x277447d: call   1f2d2a0 <Lua::Details::TableToTypedVariantMap(lua_State*, int, Data::TypedVariantMap*)@plt>
    0x2774482: cmp    ebp,0x3
    0x2774485: jl     2774734
    0x277448b: mov    esi,0x3
    0x2774490: mov    rdi,rbx
    0x2774493: call   1f12f10 <lua_isboolean(lua_State*, int)@plt>
    0x2774498: test   eax,eax
    0x277449a: je     2774556
    0x27744a0: mov    esi,0x3
    0x27744a5: mov    rdi,rbx
    0x27744a8: call   1e16f30 <lua_toboolean(lua_State*, int)@plt>
    0x27744ad: mov    r12d,eax
    0x27744b0: mov    r15b,0x1
    0x27744b3: cmp    ebp,0x4
    0x27744b6: jge    2774561
    0x27744bc: jmp    27745d9
    0x27744c1: mov    ebp,0x1
    0x27744c6: xor    esi,esi
    0x27744c8: mov    rdi,rbx
    0x27744cb: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x27744d0: jmp    2774753
    0x27744d5: mov    esi,0x2
    0x27744da: mov    rdi,rbx
    0x27744dd: call   1e92080 <GameCore::Cache::Lua::Utility::GetTypeHash(lua_State*, int)@plt>
    0x27744e2: mov    r13d,eax
    0x27744e5: cmp    ebp,0x3
    0x27744e8: jl     2774552
    0x27744ea: mov    DWORD PTR [rsp+0xc],r13d
    0x27744ef: mov    esi,0x3
    0x27744f4: mov    rdi,rbx
    0x27744f7: call   1f12f10 <lua_isboolean(lua_State*, int)@plt>
    0x27744fc: test   eax,eax
    0x27744fe: je     277460a
    0x2774504: mov    esi,0x3
    0x2774509: mov    rdi,rbx
    0x277450c: call   1e16f30 <lua_toboolean(lua_State*, int)@plt>
    0x2774511: mov    DWORD PTR [rsp+0x8],eax
    0x2774515: mov    r13d,0x4
    0x277451b: mov    esi,0x4
    0x2774520: mov    rdi,rbx
    0x2774523: call   1f84f20 <lua_istable(lua_State*, int)@plt>
    0x2774528: test   eax,eax
    0x277452a: je     2774645
    0x2774530: lea    rdx,[rsp+0x18]
    0x2774535: mov    esi,0x4
    0x277453a: mov    rdi,rbx
    0x277453d: call   1f2d2a0 <Lua::Details::TableToTypedVariantMap(lua_State*, int, Data::TypedVariantMap*)@plt>
    0x2774542: mov    r13d,0x5
    0x2774548: mov    cl,0x1
    0x277454a: mov    r15b,0x1
    0x277454d: jmp    2774659
    0x2774552: xor    ebp,ebp
    0x2774554: jmp    27745a3
    0x2774556: xor    r12d,r12d
    0x2774559: xor    r15d,r15d
    0x277455c: cmp    ebp,0x4
    0x277455f: jl     27745d9
    0x2774561: mov    esi,0x4
    0x2774566: mov    rdi,rbx
    0x2774569: call   1f12f10 <lua_isboolean(lua_State*, int)@plt>
    0x277456e: test   eax,eax
    0x2774570: je     27745d9
    0x2774572: mov    esi,0x4
    0x2774577: mov    rdi,rbx
    0x277457a: call   1e16f30 <lua_toboolean(lua_State*, int)@plt>
    0x277457f: mov    DWORD PTR [rsp+0x8],r12d
    0x2774584: mov    r13d,0xffffffff
    0x277458a: mov    cl,0x1
    0x277458c: xor    r12d,r12d
    0x277458f: test   al,al
    0x2774591: jne    27746e1
    0x2774597: test   cl,cl
    0x2774599: jne    277466e
    0x277459f: mov    ebp,DWORD PTR [rsp+0x8]
    0x27745a3: lea    rdi,[rsp+0x70]
    0x27745a8: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x27745ad: movzx  edx,bpl
    0x27745b1: lea    rcx,[rsp+0x70]
    0x27745b6: xor    r8d,r8d
    0x27745b9: mov    rdi,r14
    0x27745bc: mov    esi,r13d
    0x27745bf: call   1eddee0 <GameCore::Cache::City::BuildQueue::CanProduce(unsigned int, bool, GameCore::PlotCoord const&, Data::TypedVariantMap*) const@plt>
    0x27745c4: movzx  esi,al
    0x27745c7: mov    rdi,rbx
    0x27745ca: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x27745cf: mov    ebp,0x1
    0x27745d4: jmp    2774753
    0x27745d9: test   r15b,r15b
    0x27745dc: je     2774734
    0x27745e2: movzx  edx,r12b
    0x27745e6: lea    rsi,[rsp+0x18]
    0x27745eb: xor    ecx,ecx
    0x27745ed: mov    rdi,r14
    0x27745f0: call   1e5c0c0 <GameCore::Cache::City::BuildQueue::CanProduce(Data::TypedVariantMap const&, bool, Data::TypedVariantMap*) const@plt>
    0x27745f5: movzx  esi,al
    0x27745f8: mov    ebp,0x1
    0x27745fd: mov    rdi,rbx
    0x2774600: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2774605: jmp    2774753
    0x277460a: mov    r13d,0x3
    0x2774610: mov    esi,0x3
    0x2774615: mov    rdi,rbx
    0x2774618: call   1f84f20 <lua_istable(lua_State*, int)@plt>
    0x277461d: test   eax,eax
    0x277461f: je     277464c
    0x2774621: lea    rdx,[rsp+0x18]
    0x2774626: mov    esi,0x3
    0x277462b: mov    rdi,rbx
    0x277462e: call   1f2d2a0 <Lua::Details::TableToTypedVariantMap(lua_State*, int, Data::TypedVariantMap*)@plt>
    0x2774633: mov    r13d,0x4
    0x2774639: mov    cl,0x1
    0x277463b: mov    DWORD PTR [rsp+0x8],0x0
    0x2774643: jmp    2774656
    0x2774645: mov    r15b,0x1
    0x2774648: xor    ecx,ecx
    0x277464a: jmp    2774659
    0x277464c: mov    DWORD PTR [rsp+0x8],0x0
    0x2774654: xor    ecx,ecx
    0x2774656: xor    r15d,r15d
    0x2774659: mov    r12b,0x1
    0x277465c: cmp    ebp,r13d
    0x277465f: jge    27746af
    0x2774661: mov    r13d,DWORD PTR [rsp+0xc]
    0x2774666: test   cl,cl
    0x2774668: je     277459f
    0x277466e: test   r12b,r12b
    0x2774671: je     2774726
    0x2774677: test   r15b,r15b
    0x277467a: mov    eax,DWORD PTR [rsp+0x8]
    0x277467e: je     27747bf
    0x2774684: movzx  ecx,al
    0x2774687: lea    rdx,[rsp+0x18]
    0x277468c: xor    r8d,r8d
    0x277468f: mov    rdi,r14
    0x2774692: mov    esi,r13d
    0x2774695: call   1eaf230 <GameCore::Cache::City::BuildQueue::CanProduce(unsigned int, Data::TypedVariantMap const&, bool, Data::TypedVariantMap*) const@plt>
    0x277469a: movzx  esi,al
    0x277469d: mov    ebp,0x1
    0x27746a2: mov    rdi,rbx
    0x27746a5: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x27746aa: jmp    2774753
    0x27746af: mov    ebp,ecx
    0x27746b1: mov    rdi,rbx
    0x27746b4: mov    esi,r13d
    0x27746b7: call   1f12f10 <lua_isboolean(lua_State*, int)@plt>
    0x27746bc: test   eax,eax
    0x27746be: je     27747ab
    0x27746c4: mov    rdi,rbx
    0x27746c7: mov    esi,r13d
    0x27746ca: call   1e16f30 <lua_toboolean(lua_State*, int)@plt>
    0x27746cf: mov    r12b,0x1
    0x27746d2: mov    r13d,DWORD PTR [rsp+0xc]
    0x27746d7: mov    ecx,ebp
    0x27746d9: test   al,al
    0x27746db: je     2774597
    0x27746e1: mov    ebp,ecx
    0x27746e3: lea    rdi,[rsp+0x70]
    0x27746e8: call   1f9be20 <Data::TypedVariantMap::TypedVariantMap()@plt>
    0x27746ed: test   bpl,bpl
    0x27746f0: jne    2774771
    0x27746f2: lea    rdi,[rsp+0x10]
    0x27746f7: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x27746fc: movzx  edx,BYTE PTR [rsp+0x8]
    0x2774701: lea    rcx,[rsp+0x10]
    0x2774706: lea    r8,[rsp+0x70]
    0x277470b: mov    rdi,r14
    0x277470e: mov    esi,r13d
    0x2774711: call   1eddee0 <GameCore::Cache::City::BuildQueue::CanProduce(unsigned int, bool, GameCore::PlotCoord const&, Data::TypedVariantMap*) const@plt>
    0x2774716: movzx  esi,al
    0x2774719: mov    rdi,rbx
    0x277471c: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2774721: jmp    2774850
    0x2774726: test   r15b,r15b
    0x2774729: mov    r12d,DWORD PTR [rsp+0x8]
    0x277472e: jne    27745e2
    0x2774734: lea    rsi,[rsp+0x18]
    0x2774739: xor    edx,edx
    0x277473b: mov    rdi,r14
    0x277473e: call   1fa78c0 <GameCore::Cache::City::BuildQueue::CanProduce(Data::TypedVariantMap const&, Data::TypedVariantMap*) const@plt>
    0x2774743: movzx  esi,al
    0x2774746: mov    ebp,0x1
    0x277474b: mov    rdi,rbx
    0x277474e: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2774753: lea    rdi,[rsp+0x18]
    0x2774758: call   1fb8bf0 <Data::TypedVariantMap::~TypedVariantMap()@plt>
    0x277475d: mov    eax,ebp
    0x277475f: add    rsp,0xc8
    0x2774766: pop    rbx
    0x2774767: pop    r12
    0x2774769: pop    r13
    0x277476b: pop    r14
    0x277476d: pop    r15
    0x277476f: pop    rbp
    0x2774770: ret
    0x2774771: test   r12b,r12b
    0x2774774: je     27747e6
    0x2774776: test   r15b,r15b
    0x2774779: mov    eax,DWORD PTR [rsp+0x8]
    0x277477d: je     2774811
    0x2774783: movzx  ecx,al
    0x2774786: lea    rdx,[rsp+0x18]
    0x277478b: lea    r8,[rsp+0x70]
    0x2774790: mov    rdi,r14
    0x2774793: mov    esi,r13d
    0x2774796: call   1eaf230 <GameCore::Cache::City::BuildQueue::CanProduce(unsigned int, Data::TypedVariantMap const&, bool, Data::TypedVariantMap*) const@plt>
    0x277479b: movzx  esi,al
    0x277479e: mov    rdi,rbx
    0x27747a1: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x27747a6: jmp    2774850
    0x27747ab: mov    r13d,DWORD PTR [rsp+0xc]
    0x27747b0: mov    ecx,ebp
    0x27747b2: test   cl,cl
    0x27747b4: je     277459f
    0x27747ba: jmp    277466e
    0x27747bf: lea    rdx,[rsp+0x18]
    0x27747c4: xor    ecx,ecx
    0x27747c6: mov    rdi,r14
    0x27747c9: mov    esi,r13d
    0x27747cc: call   1e21f00 <GameCore::Cache::City::BuildQueue::CanProduce(unsigned int, Data::TypedVariantMap const&, Data::TypedVariantMap*) const@plt>
    0x27747d1: movzx  esi,al
    0x27747d4: mov    ebp,0x1
    0x27747d9: mov    rdi,rbx
    0x27747dc: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x27747e1: jmp    2774753
    0x27747e6: test   r15b,r15b
    0x27747e9: mov    eax,DWORD PTR [rsp+0x8]
    0x27747ed: je     2774833
    0x27747ef: movzx  edx,al
    0x27747f2: lea    rsi,[rsp+0x18]
    0x27747f7: lea    rcx,[rsp+0x70]
    0x27747fc: mov    rdi,r14
    0x27747ff: call   1e5c0c0 <GameCore::Cache::City::BuildQueue::CanProduce(Data::TypedVariantMap const&, bool, Data::TypedVariantMap*) const@plt>
    0x2774804: movzx  esi,al
    0x2774807: mov    rdi,rbx
    0x277480a: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x277480f: jmp    2774850
    0x2774811: lea    rdx,[rsp+0x18]
    0x2774816: lea    rcx,[rsp+0x70]
    0x277481b: mov    rdi,r14
    0x277481e: mov    esi,r13d
    0x2774821: call   1e21f00 <GameCore::Cache::City::BuildQueue::CanProduce(unsigned int, Data::TypedVariantMap const&, Data::TypedVariantMap*) const@plt>
    0x2774826: movzx  esi,al
    0x2774829: mov    rdi,rbx
    0x277482c: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2774831: jmp    2774850
    0x2774833: lea    rsi,[rsp+0x18]
    0x2774838: lea    rdx,[rsp+0x70]
    0x277483d: mov    rdi,r14
    0x2774840: call   1fa78c0 <GameCore::Cache::City::BuildQueue::CanProduce(Data::TypedVariantMap const&, Data::TypedVariantMap*) const@plt>
    0x2774845: movzx  esi,al
    0x2774848: mov    rdi,rbx
    0x277484b: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2774850: lea    rdi,[rsp+0x70]
    0x2774855: call   1f5b4f0 <Data::TypedVariantMap::GetSize() const@plt>
    0x277485a: test   eax,eax
    0x277485c: je     277487b
    0x277485e: call   1f614b0 <GameCore::Context::Globals::GetScriptSystem()@plt>
    0x2774863: mov    rbp,QWORD PTR [rax]
    0x2774866: lea    rdx,[rsp+0x70]
    0x277486b: xor    ecx,ecx
    0x277486d: mov    rdi,rax
    0x2774870: mov    rsi,rbx
    0x2774873: call   QWORD PTR [rbp+0xa8]
    0x2774879: jmp    2774883
    0x277487b: mov    rdi,rbx
    0x277487e: call   1eea980 <lua_pushnil(lua_State*)@plt>
    0x2774883: lea    rdi,[rsp+0x70]
    0x2774888: call   1fb8bf0 <Data::TypedVariantMap::~TypedVariantMap()@plt>
    0x277488d: mov    ebp,0x2
    0x2774892: jmp    2774753
    0x2774897: jmp    27748ae
    0x2774899: jmp    277489b
    0x277489b: mov    rbx,rax
    0x277489e: lea    rdi,[rsp+0x70]
    0x27748a3: call   1fb8bf0 <Data::TypedVariantMap::~TypedVariantMap()@plt>
    0x27748a8: jmp    27748b1
    0x27748aa: jmp    27748ae
    0x27748ac: jmp    27748ae
    0x27748ae: mov    rbx,rax
    0x27748b1: lea    rdi,[rsp+0x18]
    0x27748b6: call   1fb8bf0 <Data::TypedVariantMap::~TypedVariantMap()@plt>
    0x27748bb: mov    rdi,rbx
    0x27748be: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2774420";
}
// XP2 pending 0x27748d0
int32 GameCore::Cache::Lua::ICityBuildQueue::lGetTurnsLeft(lua_State * L) {
    /* XP2 assembly
    0x27748d0: push   rbp
    0x27748d1: push   r14
    0x27748d3: push   rbx
    0x27748d4: sub    rsp,0x10
    0x27748d8: mov    rbx,rdi
    0x27748db: mov    esi,0x1
    0x27748e0: mov    edx,0x1
    0x27748e5: call   1e38120 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityBuildQueue, GameCore::Cache::City::BuildQueue>::GetInstance(lua_State*, int, bool)@plt>
    0x27748ea: mov    r14,rax
    0x27748ed: mov    rdi,rbx
    0x27748f0: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x27748f5: cmp    eax,0x2
    0x27748f8: jl     2774950
    0x27748fa: mov    esi,0x2
    0x27748ff: mov    rdi,rbx
    0x2774902: call   1e92080 <GameCore::Cache::Lua::Utility::GetTypeHash(lua_State*, int)@plt>
    0x2774907: mov    ebp,eax
    0x2774909: mov    esi,0x3
    0x277490e: mov    rdi,rbx
    0x2774911: call   1eb9780 <lua_isnumber(lua_State*, int)@plt>
    0x2774916: test   eax,eax
    0x2774918: je     277495a
    0x277491a: mov    esi,0x3
    0x277491f: mov    rdi,rbx
    0x2774922: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2774927: lea    rdi,[rsp+0x8]
    0x277492c: mov    esi,ebp
    0x277492e: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x2774933: mov    esi,0x3
    0x2774938: mov    rdi,rbx
    0x277493b: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2774940: mov    esi,DWORD PTR [rsp+0x8]
    0x2774944: mov    rdi,r14
    0x2774947: mov    edx,eax
    0x2774949: call   1f689d0 <GameCore::Cache::City::BuildQueue::GetTurnsLeft(GameCore::HashID, unsigned int) const@plt>
    0x277494e: jmp    277496f
    0x2774950: mov    rdi,r14
    0x2774953: call   1ed2880 <GameCore::Cache::City::BuildQueue::GetTurnsLeft() const@plt>
    0x2774958: jmp    277496f
    0x277495a: mov    rdi,rsp
    0x277495d: mov    esi,ebp
    0x277495f: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x2774964: mov    esi,DWORD PTR [rsp]
    0x2774967: mov    rdi,r14
    0x277496a: call   1e1e320 <GameCore::Cache::City::BuildQueue::GetTurnsLeft(GameCore::HashID) const@plt>
    0x277496f: mov    rdi,rbx
    0x2774972: mov    esi,eax
    0x2774974: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2774979: mov    eax,0x1
    0x277497e: add    rsp,0x10
    0x2774982: pop    rbx
    0x2774983: pop    r14
    0x2774985: pop    rbp
    0x2774986: ret
    */
    throw "TODO: reconstruct 0x27748d0";
}
// XP2 pending 0x2774990
int32 GameCore::Cache::Lua::ICityBuildQueue::lHasProductionProgress(lua_State * L) {
    /* XP2 assembly
    0x2774990: push   r14
    0x2774992: push   rbx
    0x2774993: push   rax
    0x2774994: mov    rbx,rdi
    0x2774997: mov    esi,0x1
    0x277499c: mov    edx,0x1
    0x27749a1: call   1e38120 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityBuildQueue, GameCore::Cache::City::BuildQueue>::GetInstance(lua_State*, int, bool)@plt>
    0x27749a6: mov    r14,rax
    0x27749a9: mov    esi,0x2
    0x27749ae: mov    rdi,rbx
    0x27749b1: call   1e92080 <GameCore::Cache::Lua::Utility::GetTypeHash(lua_State*, int)@plt>
    0x27749b6: mov    rdi,rsp
    0x27749b9: mov    esi,eax
    0x27749bb: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x27749c0: mov    esi,DWORD PTR [rsp]
    0x27749c3: mov    rdi,r14
    0x27749c6: call   1e0d9c0 <GameCore::Cache::City::BuildQueue::HasProductionProgress(GameCore::HashID) const@plt>
    0x27749cb: movzx  esi,al
    0x27749ce: mov    rdi,rbx
    0x27749d1: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x27749d6: mov    eax,0x1
    0x27749db: add    rsp,0x8
    0x27749df: pop    rbx
    0x27749e0: pop    r14
    0x27749e2: ret
    */
    throw "TODO: reconstruct 0x2774990";
}
// XP2 pending 0x27749f0
int32 GameCore::Cache::Lua::ICityBuildQueue::lHasBeenPlaced(lua_State * L) {
    /* XP2 assembly
    0x27749f0: push   r14
    0x27749f2: push   rbx
    0x27749f3: push   rax
    0x27749f4: mov    rbx,rdi
    0x27749f7: mov    esi,0x1
    0x27749fc: mov    edx,0x1
    0x2774a01: call   1e38120 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityBuildQueue, GameCore::Cache::City::BuildQueue>::GetInstance(lua_State*, int, bool)@plt>
    0x2774a06: mov    r14,rax
    0x2774a09: mov    esi,0x2
    0x2774a0e: mov    rdi,rbx
    0x2774a11: call   1e92080 <GameCore::Cache::Lua::Utility::GetTypeHash(lua_State*, int)@plt>
    0x2774a16: mov    rdi,rsp
    0x2774a19: mov    esi,eax
    0x2774a1b: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x2774a20: mov    esi,DWORD PTR [rsp]
    0x2774a23: mov    rdi,r14
    0x2774a26: call   1ec9090 <GameCore::Cache::City::BuildQueue::HasBeenPlaced(GameCore::HashID) const@plt>
    0x2774a2b: movzx  esi,al
    0x2774a2e: mov    rdi,rbx
    0x2774a31: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2774a36: mov    eax,0x1
    0x2774a3b: add    rsp,0x8
    0x2774a3f: pop    rbx
    0x2774a40: pop    r14
    0x2774a42: ret
    */
    throw "TODO: reconstruct 0x27749f0";
}
// XP2 pending 0x2774a50
int32 GameCore::Cache::Lua::ICityBuildQueue::lGetConstructionsAtLocation(lua_State * L) {
    /* XP2 assembly
    0x2774a50: push   rbp
    0x2774a51: push   r15
    0x2774a53: push   r14
    0x2774a55: push   rbx
    0x2774a56: sub    rsp,0x28
    0x2774a5a: mov    r14,rdi
    0x2774a5d: mov    esi,0x1
    0x2774a62: mov    edx,0x1
    0x2774a67: call   1e38120 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityBuildQueue, GameCore::Cache::City::BuildQueue>::GetInstance(lua_State*, int, bool)@plt>
    0x2774a6c: mov    rbx,rax
    0x2774a6f: lea    rdi,[rsp+0x10]
    0x2774a74: call   1e32900 <Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x2774a79: lea    rsi,[rsp+0xc]
    0x2774a7e: mov    edx,0x2
    0x2774a83: xor    ecx,ecx
    0x2774a85: xor    r8d,r8d
    0x2774a88: mov    rdi,r14
    0x2774a8b: call   1e10730 <GameCore::Cache::Lua::Utility::GetPlotIndex(lua_State*, int*, int, int, int*)@plt>
    0x2774a90: test   al,al
    0x2774a92: je     2774b05
    0x2774a94: mov    esi,DWORD PTR [rsp+0xc]
    0x2774a98: lea    rdx,[rsp+0x10]
    0x2774a9d: mov    rdi,rbx
    0x2774aa0: call   1f6d860 <GameCore::Cache::City::BuildQueue::GetConstructionsAtLocation(int, Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x2774aa5: lea    rdi,[rsp+0x10]
    0x2774aaa: call   1f6ec90 <Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2774aaf: xor    edx,edx
    0x2774ab1: mov    rdi,r14
    0x2774ab4: mov    esi,eax
    0x2774ab6: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2774abb: lea    rbp,[rsp+0x10]
    0x2774ac0: mov    rdi,rbp
    0x2774ac3: call   1ea5e00 <Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2774ac8: mov    rbx,rax
    0x2774acb: mov    rdi,rbp
    0x2774ace: call   1ee0740 <Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2774ad3: mov    r15,rax
    0x2774ad6: cmp    rbx,r15
    0x2774ad9: je     2774b05
    0x2774adb: mov    ebp,0x1
    0x2774ae0: mov    esi,DWORD PTR [rbx]
    0x2774ae2: mov    rdi,r14
    0x2774ae5: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2774aea: mov    esi,0xfffffffe
    0x2774aef: mov    rdi,r14
    0x2774af2: mov    edx,ebp
    0x2774af4: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x2774af9: add    ebp,0x1
    0x2774afc: add    rbx,0x4
    0x2774b00: cmp    r15,rbx
    0x2774b03: jne    2774ae0
    0x2774b05: lea    rdi,[rsp+0x10]
    0x2774b0a: call   1fb9150 <Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2774b0f: mov    eax,0x1
    0x2774b14: add    rsp,0x28
    0x2774b18: pop    rbx
    0x2774b19: pop    r14
    0x2774b1b: pop    r15
    0x2774b1d: pop    rbp
    0x2774b1e: ret
    0x2774b1f: jmp    2774b21
    0x2774b21: mov    rbx,rax
    0x2774b24: lea    rdi,[rsp+0x10]
    0x2774b29: call   1fb9150 <Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2774b2e: mov    rdi,rbx
    0x2774b31: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2774a50";
}
// XP2 pending 0x2774b40
int32 GameCore::Cache::Lua::ICityBuildQueue::lGetConstructionPlot(lua_State * L) {
    /* XP2 assembly
    0x2774b40: push   r14
    0x2774b42: push   rbx
    0x2774b43: push   rax
    0x2774b44: mov    rbx,rdi
    0x2774b47: mov    esi,0x1
    0x2774b4c: mov    edx,0x1
    0x2774b51: call   1e38120 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityBuildQueue, GameCore::Cache::City::BuildQueue>::GetInstance(lua_State*, int, bool)@plt>
    0x2774b56: mov    r14,rax
    0x2774b59: mov    esi,0x2
    0x2774b5e: mov    rdi,rbx
    0x2774b61: call   1e92080 <GameCore::Cache::Lua::Utility::GetTypeHash(lua_State*, int)@plt>
    0x2774b66: mov    rdi,rsp
    0x2774b69: mov    esi,eax
    0x2774b6b: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x2774b70: mov    esi,DWORD PTR [rsp]
    0x2774b73: mov    rdi,r14
    0x2774b76: call   1ef29f0 <GameCore::Cache::City::BuildQueue::GetConstructionPlot(GameCore::HashID) const@plt>
    0x2774b7b: mov    rdi,rbx
    0x2774b7e: mov    esi,eax
    0x2774b80: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2774b85: mov    eax,0x1
    0x2774b8a: add    rsp,0x8
    0x2774b8e: pop    rbx
    0x2774b8f: pop    r14
    0x2774b91: ret
    */
    throw "TODO: reconstruct 0x2774b40";
}
// XP2 pending 0x2774ba0
int32 GameCore::Cache::Lua::ICityBuildQueue::lGetNumEntriesOfProductionTypeHash(lua_State * L) {
    /* XP2 assembly
    0x2774ba0: push   r14
    0x2774ba2: push   rbx
    0x2774ba3: push   rax
    0x2774ba4: mov    rbx,rdi
    0x2774ba7: mov    esi,0x1
    0x2774bac: mov    edx,0x1
    0x2774bb1: call   1e38120 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityBuildQueue, GameCore::Cache::City::BuildQueue>::GetInstance(lua_State*, int, bool)@plt>
    0x2774bb6: mov    r14,rax
    0x2774bb9: mov    esi,0x2
    0x2774bbe: mov    rdi,rbx
    0x2774bc1: call   1e92080 <GameCore::Cache::Lua::Utility::GetTypeHash(lua_State*, int)@plt>
    0x2774bc6: mov    rdi,rsp
    0x2774bc9: mov    esi,eax
    0x2774bcb: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x2774bd0: mov    esi,DWORD PTR [rsp]
    0x2774bd3: mov    rdi,r14
    0x2774bd6: call   1f97e60 <GameCore::Cache::City::BuildQueue::NumEntries(GameCore::HashID) const@plt>
    0x2774bdb: mov    rdi,rbx
    0x2774bde: mov    esi,eax
    0x2774be0: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2774be5: mov    eax,0x1
    0x2774bea: add    rsp,0x8
    0x2774bee: pop    rbx
    0x2774bef: pop    r14
    0x2774bf1: ret
    */
    throw "TODO: reconstruct 0x2774ba0";
}
// XP2 pending 0x2774c00
int32 GameCore::Cache::Lua::ICityBuildQueue::lGetUnitProgress(lua_State * L) {
    /* XP2 assembly
    0x2774c00: push   r14
    0x2774c02: push   rbx
    0x2774c03: push   rax
    0x2774c04: mov    rbx,rdi
    0x2774c07: mov    esi,0x1
    0x2774c0c: mov    edx,0x1
    0x2774c11: call   1e38120 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityBuildQueue, GameCore::Cache::City::BuildQueue>::GetInstance(lua_State*, int, bool)@plt>
    0x2774c16: mov    r14,rax
    0x2774c19: mov    esi,0x2
    0x2774c1e: mov    rdi,rbx
    0x2774c21: call   1e92080 <GameCore::Cache::Lua::Utility::GetTypeHash(lua_State*, int)@plt>
    0x2774c26: mov    rdi,r14
    0x2774c29: mov    esi,eax
    0x2774c2b: call   1ec0d00 <GameCore::Cache::City::BuildQueue::GetUnitProgress(GameCore::UnitTypes) const@plt>
    0x2774c30: mov    rdi,rbx
    0x2774c33: mov    esi,eax
    0x2774c35: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2774c3a: mov    eax,0x1
    0x2774c3f: add    rsp,0x8
    0x2774c43: pop    rbx
    0x2774c44: pop    r14
    0x2774c46: ret
    */
    throw "TODO: reconstruct 0x2774c00";
}
// XP2 pending 0x2774c50
int32 GameCore::Cache::Lua::ICityBuildQueue::lGetBuildingProgress(lua_State * L) {
    /* XP2 assembly
    0x2774c50: push   r14
    0x2774c52: push   rbx
    0x2774c53: push   rax
    0x2774c54: mov    rbx,rdi
    0x2774c57: mov    esi,0x1
    0x2774c5c: mov    edx,0x1
    0x2774c61: call   1e38120 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityBuildQueue, GameCore::Cache::City::BuildQueue>::GetInstance(lua_State*, int, bool)@plt>
    0x2774c66: mov    r14,rax
    0x2774c69: mov    esi,0x2
    0x2774c6e: mov    rdi,rbx
    0x2774c71: call   1e92080 <GameCore::Cache::Lua::Utility::GetTypeHash(lua_State*, int)@plt>
    0x2774c76: mov    rdi,r14
    0x2774c79: mov    esi,eax
    0x2774c7b: call   1ef0560 <GameCore::Cache::City::BuildQueue::GetBuildingProgress(GameCore::BuildingTypes) const@plt>
    0x2774c80: mov    rdi,rbx
    0x2774c83: mov    esi,eax
    0x2774c85: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2774c8a: mov    eax,0x1
    0x2774c8f: add    rsp,0x8
    0x2774c93: pop    rbx
    0x2774c94: pop    r14
    0x2774c96: ret
    */
    throw "TODO: reconstruct 0x2774c50";
}
// XP2 pending 0x2774ca0
int32 GameCore::Cache::Lua::ICityBuildQueue::lGetDistrictProgress(lua_State * L) {
    /* XP2 assembly
    0x2774ca0: push   r14
    0x2774ca2: push   rbx
    0x2774ca3: push   rax
    0x2774ca4: mov    rbx,rdi
    0x2774ca7: mov    esi,0x1
    0x2774cac: mov    edx,0x1
    0x2774cb1: call   1e38120 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityBuildQueue, GameCore::Cache::City::BuildQueue>::GetInstance(lua_State*, int, bool)@plt>
    0x2774cb6: mov    r14,rax
    0x2774cb9: mov    esi,0x2
    0x2774cbe: mov    rdi,rbx
    0x2774cc1: call   1e92080 <GameCore::Cache::Lua::Utility::GetTypeHash(lua_State*, int)@plt>
    0x2774cc6: mov    rdi,r14
    0x2774cc9: mov    esi,eax
    0x2774ccb: call   1f62100 <GameCore::Cache::City::BuildQueue::GetDistrictProgress(GameCore::DistrictTypes) const@plt>
    0x2774cd0: mov    rdi,rbx
    0x2774cd3: mov    esi,eax
    0x2774cd5: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2774cda: mov    eax,0x1
    0x2774cdf: add    rsp,0x8
    0x2774ce3: pop    rbx
    0x2774ce4: pop    r14
    0x2774ce6: ret
    */
    throw "TODO: reconstruct 0x2774ca0";
}
// XP2 pending 0x2774cf0
int32 GameCore::Cache::Lua::ICityBuildQueue::lGetProjectProgress(lua_State * L) {
    /* XP2 assembly
    0x2774cf0: push   r14
    0x2774cf2: push   rbx
    0x2774cf3: push   rax
    0x2774cf4: mov    rbx,rdi
    0x2774cf7: mov    esi,0x1
    0x2774cfc: mov    edx,0x1
    0x2774d01: call   1e38120 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityBuildQueue, GameCore::Cache::City::BuildQueue>::GetInstance(lua_State*, int, bool)@plt>
    0x2774d06: mov    r14,rax
    0x2774d09: mov    esi,0x2
    0x2774d0e: mov    rdi,rbx
    0x2774d11: call   1e92080 <GameCore::Cache::Lua::Utility::GetTypeHash(lua_State*, int)@plt>
    0x2774d16: mov    rdi,r14
    0x2774d19: mov    esi,eax
    0x2774d1b: call   1e6c5a0 <GameCore::Cache::City::BuildQueue::GetProjectProgress(GameCore::ProjectTypes) const@plt>
    0x2774d20: mov    rdi,rbx
    0x2774d23: mov    esi,eax
    0x2774d25: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2774d2a: mov    eax,0x1
    0x2774d2f: add    rsp,0x8
    0x2774d33: pop    rbx
    0x2774d34: pop    r14
    0x2774d36: ret
    */
    throw "TODO: reconstruct 0x2774cf0";
}
// XP2 pending 0x2774d40
int32 GameCore::Cache::Lua::ICityBuildQueue::lGetUnitCost(lua_State * L) {
    /* XP2 assembly
    0x2774d40: push   r14
    0x2774d42: push   rbx
    0x2774d43: push   rax
    0x2774d44: mov    rbx,rdi
    0x2774d47: mov    esi,0x1
    0x2774d4c: mov    edx,0x1
    0x2774d51: call   1e38120 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityBuildQueue, GameCore::Cache::City::BuildQueue>::GetInstance(lua_State*, int, bool)@plt>
    0x2774d56: mov    r14,rax
    0x2774d59: mov    esi,0x2
    0x2774d5e: mov    rdi,rbx
    0x2774d61: call   1e92080 <GameCore::Cache::Lua::Utility::GetTypeHash(lua_State*, int)@plt>
    0x2774d66: mov    rdi,r14
    0x2774d69: mov    esi,eax
    0x2774d6b: call   1f821b0 <GameCore::Cache::City::BuildQueue::GetUnitCost(GameCore::UnitTypes) const@plt>
    0x2774d70: mov    rdi,rbx
    0x2774d73: mov    esi,eax
    0x2774d75: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2774d7a: mov    eax,0x1
    0x2774d7f: add    rsp,0x8
    0x2774d83: pop    rbx
    0x2774d84: pop    r14
    0x2774d86: ret
    */
    throw "TODO: reconstruct 0x2774d40";
}
// XP2 pending 0x2774d90
int32 GameCore::Cache::Lua::ICityBuildQueue::lGetUnitCorpsCost(lua_State * L) {
    /* XP2 assembly
    0x2774d90: push   r14
    0x2774d92: push   rbx
    0x2774d93: push   rax
    0x2774d94: mov    rbx,rdi
    0x2774d97: mov    esi,0x1
    0x2774d9c: mov    edx,0x1
    0x2774da1: call   1e38120 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityBuildQueue, GameCore::Cache::City::BuildQueue>::GetInstance(lua_State*, int, bool)@plt>
    0x2774da6: mov    r14,rax
    0x2774da9: mov    esi,0x2
    0x2774dae: mov    rdi,rbx
    0x2774db1: call   1e92080 <GameCore::Cache::Lua::Utility::GetTypeHash(lua_State*, int)@plt>
    0x2774db6: mov    rdi,r14
    0x2774db9: mov    esi,eax
    0x2774dbb: call   1fa2ec0 <GameCore::Cache::City::BuildQueue::GetUnitCorpsCost(GameCore::UnitTypes) const@plt>
    0x2774dc0: mov    rdi,rbx
    0x2774dc3: mov    esi,eax
    0x2774dc5: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2774dca: mov    eax,0x1
    0x2774dcf: add    rsp,0x8
    0x2774dd3: pop    rbx
    0x2774dd4: pop    r14
    0x2774dd6: ret
    */
    throw "TODO: reconstruct 0x2774d90";
}
// XP2 pending 0x2774de0
int32 GameCore::Cache::Lua::ICityBuildQueue::lGetUnitArmyCost(lua_State * L) {
    /* XP2 assembly
    0x2774de0: push   r14
    0x2774de2: push   rbx
    0x2774de3: push   rax
    0x2774de4: mov    rbx,rdi
    0x2774de7: mov    esi,0x1
    0x2774dec: mov    edx,0x1
    0x2774df1: call   1e38120 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityBuildQueue, GameCore::Cache::City::BuildQueue>::GetInstance(lua_State*, int, bool)@plt>
    0x2774df6: mov    r14,rax
    0x2774df9: mov    esi,0x2
    0x2774dfe: mov    rdi,rbx
    0x2774e01: call   1e92080 <GameCore::Cache::Lua::Utility::GetTypeHash(lua_State*, int)@plt>
    0x2774e06: mov    rdi,r14
    0x2774e09: mov    esi,eax
    0x2774e0b: call   1f58f00 <GameCore::Cache::City::BuildQueue::GetUnitArmyCost(GameCore::UnitTypes) const@plt>
    0x2774e10: mov    rdi,rbx
    0x2774e13: mov    esi,eax
    0x2774e15: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2774e1a: mov    eax,0x1
    0x2774e1f: add    rsp,0x8
    0x2774e23: pop    rbx
    0x2774e24: pop    r14
    0x2774e26: ret
    */
    throw "TODO: reconstruct 0x2774de0";
}
// XP2 pending 0x2774e30
int32 GameCore::Cache::Lua::ICityBuildQueue::lGetBuildingCost(lua_State * L) {
    /* XP2 assembly
    0x2774e30: push   r14
    0x2774e32: push   rbx
    0x2774e33: push   rax
    0x2774e34: mov    rbx,rdi
    0x2774e37: mov    esi,0x1
    0x2774e3c: mov    edx,0x1
    0x2774e41: call   1e38120 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityBuildQueue, GameCore::Cache::City::BuildQueue>::GetInstance(lua_State*, int, bool)@plt>
    0x2774e46: mov    r14,rax
    0x2774e49: mov    esi,0x2
    0x2774e4e: mov    rdi,rbx
    0x2774e51: call   1e92080 <GameCore::Cache::Lua::Utility::GetTypeHash(lua_State*, int)@plt>
    0x2774e56: mov    rdi,r14
    0x2774e59: mov    esi,eax
    0x2774e5b: call   1f2b100 <GameCore::Cache::City::BuildQueue::GetBuildingCost(GameCore::BuildingTypes) const@plt>
    0x2774e60: mov    rdi,rbx
    0x2774e63: mov    esi,eax
    0x2774e65: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2774e6a: mov    eax,0x1
    0x2774e6f: add    rsp,0x8
    0x2774e73: pop    rbx
    0x2774e74: pop    r14
    0x2774e76: ret
    */
    throw "TODO: reconstruct 0x2774e30";
}
// XP2 pending 0x2774e80
int32 GameCore::Cache::Lua::ICityBuildQueue::lGetDistrictCost(lua_State * L) {
    /* XP2 assembly
    0x2774e80: push   r14
    0x2774e82: push   rbx
    0x2774e83: push   rax
    0x2774e84: mov    rbx,rdi
    0x2774e87: mov    esi,0x1
    0x2774e8c: mov    edx,0x1
    0x2774e91: call   1e38120 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityBuildQueue, GameCore::Cache::City::BuildQueue>::GetInstance(lua_State*, int, bool)@plt>
    0x2774e96: mov    r14,rax
    0x2774e99: mov    esi,0x2
    0x2774e9e: mov    rdi,rbx
    0x2774ea1: call   1e92080 <GameCore::Cache::Lua::Utility::GetTypeHash(lua_State*, int)@plt>
    0x2774ea6: mov    rdi,r14
    0x2774ea9: mov    esi,eax
    0x2774eab: call   1edac00 <GameCore::Cache::City::BuildQueue::GetDistrictCost(GameCore::DistrictTypes) const@plt>
    0x2774eb0: mov    rdi,rbx
    0x2774eb3: mov    esi,eax
    0x2774eb5: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2774eba: mov    eax,0x1
    0x2774ebf: add    rsp,0x8
    0x2774ec3: pop    rbx
    0x2774ec4: pop    r14
    0x2774ec6: ret
    */
    throw "TODO: reconstruct 0x2774e80";
}
// XP2 pending 0x2774ed0
int32 GameCore::Cache::Lua::ICityBuildQueue::lGetProjectCost(lua_State * L) {
    /* XP2 assembly
    0x2774ed0: push   r14
    0x2774ed2: push   rbx
    0x2774ed3: push   rax
    0x2774ed4: mov    rbx,rdi
    0x2774ed7: mov    esi,0x1
    0x2774edc: mov    edx,0x1
    0x2774ee1: call   1e38120 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityBuildQueue, GameCore::Cache::City::BuildQueue>::GetInstance(lua_State*, int, bool)@plt>
    0x2774ee6: mov    r14,rax
    0x2774ee9: mov    esi,0x2
    0x2774eee: mov    rdi,rbx
    0x2774ef1: call   1e92080 <GameCore::Cache::Lua::Utility::GetTypeHash(lua_State*, int)@plt>
    0x2774ef6: mov    rdi,r14
    0x2774ef9: mov    esi,eax
    0x2774efb: call   1f09f40 <GameCore::Cache::City::BuildQueue::GetProjectCost(GameCore::ProjectTypes) const@plt>
    0x2774f00: mov    rdi,rbx
    0x2774f03: mov    esi,eax
    0x2774f05: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2774f0a: mov    eax,0x1
    0x2774f0f: add    rsp,0x8
    0x2774f13: pop    rbx
    0x2774f14: pop    r14
    0x2774f16: ret
    */
    throw "TODO: reconstruct 0x2774ed0";
}
// XP2 pending 0x2774f20
int32 GameCore::Cache::Lua::ICityBuildQueue::lGetCurrentProductionTypeModifier(lua_State * L) {
    /* XP2 assembly
    0x2774f20: push   rbx
    0x2774f21: mov    rbx,rdi
    0x2774f24: mov    esi,0x1
    0x2774f29: mov    edx,0x1
    0x2774f2e: call   1e38120 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityBuildQueue, GameCore::Cache::City::BuildQueue>::GetInstance(lua_State*, int, bool)@plt>
    0x2774f33: mov    rdi,rax
    0x2774f36: call   1e16050 <GameCore::Cache::City::BuildQueue::GetCurrentProductionTypeModifier() const@plt>
    0x2774f3b: mov    rdi,rbx
    0x2774f3e: mov    esi,eax
    0x2774f40: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2774f45: mov    eax,0x1
    0x2774f4a: pop    rbx
    0x2774f4b: ret
    */
    throw "TODO: reconstruct 0x2774f20";
}
// XP2 pending 0x2774f50
int32 GameCore::Cache::Lua::ICityBuildQueue::lGetSize(lua_State * L) {
    /* XP2 assembly
    0x2774f50: push   rbx
    0x2774f51: mov    rbx,rdi
    0x2774f54: mov    esi,0x1
    0x2774f59: mov    edx,0x1
    0x2774f5e: call   1e38120 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityBuildQueue, GameCore::Cache::City::BuildQueue>::GetInstance(lua_State*, int, bool)@plt>
    0x2774f63: mov    rdi,rax
    0x2774f66: call   1ea3a10 <GameCore::Cache::City::BuildQueue::GetSize() const@plt>
    0x2774f6b: mov    rdi,rbx
    0x2774f6e: mov    esi,eax
    0x2774f70: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2774f75: mov    eax,0x1
    0x2774f7a: pop    rbx
    0x2774f7b: ret
    */
    throw "TODO: reconstruct 0x2774f50";
}
// XP2 pending 0x2774f80
int32 GameCore::Cache::Lua::ICityBuildQueue::lGetAt(lua_State * L) {
    /* XP2 assembly
    0x2774f80: push   rbp
    0x2774f81: push   r15
    0x2774f83: push   r14
    0x2774f85: push   r12
    0x2774f87: push   rbx
    0x2774f88: sub    rsp,0x120
    0x2774f8f: mov    r15,rdi
    0x2774f92: mov    esi,0x1
    0x2774f97: mov    edx,0x1
    0x2774f9c: call   1e38120 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityBuildQueue, GameCore::Cache::City::BuildQueue>::GetInstance(lua_State*, int, bool)@plt>
    0x2774fa1: mov    rbx,rax
    0x2774fa4: mov    esi,0x2
    0x2774fa9: mov    rdi,r15
    0x2774fac: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2774fb1: mov    ebp,eax
    0x2774fb3: mov    rdi,rbx
    0x2774fb6: call   1ea3a10 <GameCore::Cache::City::BuildQueue::GetSize() const@plt>
    0x2774fbb: xor    r12d,r12d
    0x2774fbe: cmp    ebp,eax
    0x2774fc0: jae    2775286
    0x2774fc6: mov    rdi,rbx
    0x2774fc9: mov    esi,ebp
    0x2774fcb: call   1f1a280 <GameCore::Cache::City::BuildQueue::GetAt(unsigned int) const@plt>
    0x2774fd0: mov    r14,rax
    0x2774fd3: test   r14,r14
    0x2774fd6: je     2775286
    0x2774fdc: mov    rbp,rsp
    0x2774fdf: xor    edx,edx
    0x2774fe1: mov    ecx,0x6
    0x2774fe6: mov    rdi,rbp
    0x2774fe9: mov    rsi,r15
    0x2774fec: call   1e1b2a0 <Lua::Table::Create(lua_State*, unsigned int, unsigned int)@plt>
    0x2774ff1: mov    ebx,DWORD PTR [r14+0x2c]
    0x2774ff5: lea    rdx,[rip+0x795368]        # 2f0a364 <typeinfo name for GameCore::Cache::Lua::ICityBuildQueue+0x254>
    0x2774ffc: lea    rdi,[rsp+0x108]
    0x2775004: mov    rsi,rbp
    0x2775007: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x277500c: lea    rdi,[rsp+0x108]
    0x2775014: mov    esi,ebx
    0x2775016: call   1e64c80 <Lua::Table::Field const& Lua::Table::Field::operator=<int>(int)@plt>
    0x277501b: lea    rdi,[rsp+0x108]
    0x2775023: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2775028: mov    eax,DWORD PTR [r14+0x2c]
    0x277502c: cmp    rax,0x3
    0x2775030: ja     2775171
    0x2775036: lea    rcx,[rip+0x7950c3]        # 2f0a100 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICity, GameCore::Cache::City::Instance>+0x50>
    0x277503d: movsxd rax,DWORD PTR [rcx+rax*4]
    0x2775041: add    rax,rcx
    0x2775044: jmp    rax
    0x2775046: mov    rdi,r14
    0x2775049: call   1eaca10 <GameCore::City::Operations::Build::ClassParameters::GetUnitType() const@plt>
    0x277504e: mov    ebx,eax
    0x2775050: lea    rdx,[rip+0x794a23]        # 2f09a7a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x21a>
    0x2775057: lea    rdi,[rsp+0xd8]
    0x277505f: mov    rsi,rsp
    0x2775062: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x2775067: lea    rdi,[rsp+0xd8]
    0x277506f: mov    esi,ebx
    0x2775071: call   1e64c80 <Lua::Table::Field const& Lua::Table::Field::operator=<int>(int)@plt>
    0x2775076: lea    rdi,[rsp+0xd8]
    0x277507e: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2775083: mov    rdi,r14
    0x2775086: call   1f4cac0 <GameCore::City::Operations::Build::ClassParameters::GetMilitaryFormationType() const@plt>
    0x277508b: mov    ebx,eax
    0x277508d: lea    rdx,[rip+0x8128bf]        # 2f87953 <GameSummaryRepository_CurrentVersion+0x2e3>
    0x2775094: lea    rdi,[rsp+0xc0]
    0x277509c: mov    rsi,rsp
    0x277509f: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x27750a4: lea    rdi,[rsp+0xc0]
    0x27750ac: mov    esi,ebx
    0x27750ae: call   1e64c80 <Lua::Table::Field const& Lua::Table::Field::operator=<int>(int)@plt>
    0x27750b3: lea    rdi,[rsp+0xc0]
    0x27750bb: jmp    277516c
    0x27750c0: mov    rdi,r14
    0x27750c3: call   1e4a420 <GameCore::City::Operations::Build::ClassParameters::GetBuildingType() const@plt>
    0x27750c8: mov    ebx,eax
    0x27750ca: lea    rdx,[rip+0x799757]        # 2f0e828 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameGreatPeople, GameCore::Cache::Game::GreatPeople>+0x118>
    0x27750d1: lea    rdi,[rsp+0xf0]
    0x27750d9: mov    rsi,rsp
    0x27750dc: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x27750e1: lea    rdi,[rsp+0xf0]
    0x27750e9: mov    esi,ebx
    0x27750eb: call   1e64c80 <Lua::Table::Field const& Lua::Table::Field::operator=<int>(int)@plt>
    0x27750f0: lea    rdi,[rsp+0xf0]
    0x27750f8: jmp    277516c
    0x27750fa: mov    rdi,r14
    0x27750fd: call   1e4b800 <GameCore::City::Operations::Build::ClassParameters::GetDistrictType() const@plt>
    0x2775102: mov    ebx,eax
    0x2775104: lea    rdx,[rip+0x7bba7d]        # 2f30b88 <Serialization::CurrentVersion+0x80>
    0x277510b: lea    rdi,[rsp+0xa8]
    0x2775113: mov    rsi,rsp
    0x2775116: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x277511b: lea    rdi,[rsp+0xa8]
    0x2775123: mov    esi,ebx
    0x2775125: call   1e64c80 <Lua::Table::Field const& Lua::Table::Field::operator=<int>(int)@plt>
    0x277512a: lea    rdi,[rsp+0xa8]
    0x2775132: jmp    277516c
    0x2775134: mov    rdi,r14
    0x2775137: call   1e77460 <GameCore::City::Operations::Build::ClassParameters::GetProjectType() const@plt>
    0x277513c: mov    ebx,eax
    0x277513e: lea    rdx,[rip+0x695d3f]        # 2e0ae84 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0xe4>
    0x2775145: lea    rdi,[rsp+0x90]
    0x277514d: mov    rsi,rsp
    0x2775150: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x2775155: lea    rdi,[rsp+0x90]
    0x277515d: mov    esi,ebx
    0x277515f: call   1e64c80 <Lua::Table::Field const& Lua::Table::Field::operator=<int>(int)@plt>
    0x2775164: lea    rdi,[rsp+0x90]
    0x277516c: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2775171: mov    ebx,DWORD PTR [r14+0x20]
    0x2775175: lea    rdx,[rip+0x7943b5]        # 2f09531 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiCityBuild, GameCore::Cache::AI::CityBuild>+0x121>
    0x277517c: lea    rdi,[rsp+0x78]
    0x2775181: mov    rsi,rsp
    0x2775184: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x2775189: lea    rdi,[rsp+0x78]
    0x277518e: mov    esi,ebx
    0x2775190: call   1e64c80 <Lua::Table::Field const& Lua::Table::Field::operator=<int>(int)@plt>
    0x2775195: lea    rdi,[rsp+0x78]
    0x277519a: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x277519f: lea    rdi,[rsp+0x10]
    0x27751a4: xor    edx,edx
    0x27751a6: mov    ecx,0x2
    0x27751ab: mov    rsi,r15
    0x27751ae: call   1e1b2a0 <Lua::Table::Create(lua_State*, unsigned int, unsigned int)@plt>
    0x27751b3: mov    rdi,r14
    0x27751b6: call   1dff870 <GameCore::City::Operations::Build::ClassParameters::GetLocation() const@plt>
    0x27751bb: mov    ebx,DWORD PTR [rax]
    0x27751bd: lea    rdx,[rip+0x7e1606]        # 2f567ca <Serialization::CurrentVersion+0x6a>
    0x27751c4: lea    rdi,[rsp+0x60]
    0x27751c9: lea    rsi,[rsp+0x10]
    0x27751ce: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x27751d3: lea    rdi,[rsp+0x60]
    0x27751d8: mov    esi,ebx
    0x27751da: call   1e64c80 <Lua::Table::Field const& Lua::Table::Field::operator=<int>(int)@plt>
    0x27751df: lea    rdi,[rsp+0x60]
    0x27751e4: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27751e9: mov    rdi,r14
    0x27751ec: call   1dff870 <GameCore::City::Operations::Build::ClassParameters::GetLocation() const@plt>
    0x27751f1: mov    ebx,DWORD PTR [rax+0x4]
    0x27751f4: lea    rdx,[rip+0x7e5811]        # 2f5aa0c <typeinfo name for GameCore::Player::Diplomacy::ExpelFromTerritory(GameCore::PlayerTypes, GameCore::Player::Diplomacy::ExpelReason, GameCore::PlotCoord*)::$_1+0xf7c>
    0x27751fb: lea    rdi,[rsp+0x48]
    0x2775200: lea    rsi,[rsp+0x10]
    0x2775205: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x277520a: lea    rdi,[rsp+0x48]
    0x277520f: mov    esi,ebx
    0x2775211: call   1e64c80 <Lua::Table::Field const& Lua::Table::Field::operator=<int>(int)@plt>
    0x2775216: lea    rdi,[rsp+0x48]
    0x277521b: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2775220: lea    rdi,[rsp+0x20]
    0x2775225: lea    rsi,[rsp+0x10]
    0x277522a: call   1fb2780 <Lua::Table::Table(Lua::Table const&)@plt>
    0x277522f: lea    rdx,[rip+0x813b1f]        # 2f88d55 <GameSummaryRepository_CurrentVersion+0x16e5>
    0x2775236: lea    rdi,[rsp+0x30]
    0x277523b: mov    rsi,rsp
    0x277523e: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x2775243: lea    rdi,[rsp+0x30]
    0x2775248: lea    rsi,[rsp+0x20]
    0x277524d: call   1eda4e0 <Lua::Table::Field const& Lua::Table::Field::operator=<Lua::Table>(Lua::Table)@plt>
    0x2775252: lea    rdi,[rsp+0x30]
    0x2775257: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x277525c: lea    rdi,[rsp+0x20]
    0x2775261: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2775266: lea    rdi,[rsp+0x10]
    0x277526b: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2775270: mov    rdi,rsp
    0x2775273: call   1e6ce00 <Lua::Table::Push() const@plt>
    0x2775278: mov    rdi,rsp
    0x277527b: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2775280: mov    r12d,0x1
    0x2775286: mov    eax,r12d
    0x2775289: add    rsp,0x120
    0x2775290: pop    rbx
    0x2775291: pop    r12
    0x2775293: pop    r14
    0x2775295: pop    r15
    0x2775297: pop    rbp
    0x2775298: ret
    0x2775299: mov    rbx,rax
    0x277529c: lea    rdi,[rsp+0x90]
    0x27752a4: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27752a9: jmp    2775370
    0x27752ae: mov    rbx,rax
    0x27752b1: lea    rdi,[rsp+0xa8]
    0x27752b9: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27752be: jmp    2775370
    0x27752c3: mov    rbx,rax
    0x27752c6: lea    rdi,[rsp+0xf0]
    0x27752ce: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27752d3: jmp    2775370
    0x27752d8: mov    rbx,rax
    0x27752db: lea    rdi,[rsp+0xc0]
    0x27752e3: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27752e8: jmp    2775370
    0x27752ed: mov    rbx,rax
    0x27752f0: lea    rdi,[rsp+0xd8]
    0x27752f8: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27752fd: jmp    2775370
    0x27752ff: mov    rbx,rax
    0x2775302: lea    rdi,[rsp+0x30]
    0x2775307: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x277530c: jmp    2775311
    0x277530e: mov    rbx,rax
    0x2775311: lea    rdi,[rsp+0x20]
    0x2775316: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x277531b: jmp    2775361
    0x277531d: mov    rbx,rax
    0x2775320: lea    rdi,[rsp+0x48]
    0x2775325: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x277532a: jmp    2775361
    0x277532c: mov    rbx,rax
    0x277532f: lea    rdi,[rsp+0x60]
    0x2775334: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2775339: jmp    2775361
    0x277533b: jmp    277536d
    0x277533d: mov    rbx,rax
    0x2775340: lea    rdi,[rsp+0x78]
    0x2775345: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x277534a: jmp    2775370
    0x277534c: mov    rbx,rax
    0x277534f: lea    rdi,[rsp+0x108]
    0x2775357: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x277535c: jmp    2775370
    0x277535e: mov    rbx,rax
    0x2775361: lea    rdi,[rsp+0x10]
    0x2775366: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x277536b: jmp    2775370
    0x277536d: mov    rbx,rax
    0x2775370: mov    rdi,rsp
    0x2775373: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2775378: mov    rdi,rbx
    0x277537b: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2774f80";
}
#endif // XP2 scaffold
